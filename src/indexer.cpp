#include "logforge/indexer.hpp"

#include <stdexcept>
#include <thread>
#include <utility>
#include <vector>

#include "logforge/queue.hpp"
#include "logforge/reader.hpp"

namespace logforge {
namespace {

// Adds every count in from to into. from is used up.
void merge_into(Index& into, Index& from) {
    into.merge(from);  // moves over the words that into does not have
    // What is left in from are words that both maps have.
    for (const auto& [word, count] : from) into.find(word)->second += count;
}

}  // namespace

Index build_index_parallel(const std::string& path, std::size_t threads,
                           std::size_t chunk_size) {
    if (threads == 0) throw std::invalid_argument("thread count is zero");

    BoundedQueue<std::string> queue(2 * threads);
    std::vector<Index> results(threads);  // one slot per worker
    std::vector<std::thread> workers;
    workers.reserve(threads);

    for (std::size_t i = 0; i < threads; ++i) {
        workers.emplace_back([&queue, &results, i] {
            Index local;  // only this thread touches it, so no lock
            while (auto chunk = queue.pop()) add_text(local, *chunk);
            results[i] = std::move(local);
        });
    }

    // The calling thread is the producer.
    read_chunks(path, chunk_size, [&](std::string&& chunk) {
        queue.push(std::move(chunk));
    });
    queue.close();
    for (std::thread& worker : workers) worker.join();

    Index total = std::move(results[0]);
    for (std::size_t i = 1; i < threads; ++i) merge_into(total, results[i]);
    return total;
}

}  // namespace logforge
