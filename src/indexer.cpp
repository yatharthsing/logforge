#include "logforge/indexer.hpp"

#include <exception>
#include <stdexcept>
#include <thread>
#include <utility>
#include <vector>

#include "logforge/queue.hpp"
#include "logforge/reader.hpp"

namespace logforge {
namespace {

// Thrown to stop the reader once a worker has closed the queue.
struct Stopped {};

// Adds every count in from to into. from is used up.
void merge_into(Index& into, Index& from) {
    into.merge(from);  // moves over the words that into does not have
    // What is left in from are words that both maps have.
    for (const auto& [word, count] : from) into.find(word)->second += count;
}

}  // namespace

Index build_index_parallel(const std::string& path, std::size_t threads,
                           std::size_t chunk_size, const ChunkCounter& count) {
    if (threads == 0) throw std::invalid_argument("thread count is zero");

    BoundedQueue<std::string> queue(2 * threads);
    std::vector<Index> results(threads);             // one slot per worker
    std::vector<std::exception_ptr> errors(threads);  // one slot per worker
    std::exception_ptr reader_error;
    std::vector<std::thread> workers;
    workers.reserve(threads);

    try {
        for (std::size_t i = 0; i < threads; ++i) {
            workers.emplace_back([&, i] {
                try {
                    Index local;  // only this thread touches it, so no lock
                    while (auto chunk = queue.pop()) count(local, *chunk);
                    results[i] = std::move(local);
                } catch (...) {
                    errors[i] = std::current_exception();
                    queue.close();  // wakes the reader if the queue is full
                }
            });
        }

        // The calling thread is the producer.
        read_chunks(path, chunk_size, [&](std::string&& chunk) {
            if (!queue.push(std::move(chunk))) throw Stopped{};
        });
    } catch (const Stopped&) {
        // A worker failed; its exception is in errors.
    } catch (...) {
        reader_error = std::current_exception();
    }

    // Success or failure, always shut down the same way.
    queue.close();
    for (std::thread& worker : workers) worker.join();

    for (const std::exception_ptr& error : errors)
        if (error) std::rethrow_exception(error);
    if (reader_error) std::rethrow_exception(reader_error);

    Index total = std::move(results[0]);
    for (std::size_t i = 1; i < threads; ++i) merge_into(total, results[i]);
    return total;
}

}  // namespace logforge
