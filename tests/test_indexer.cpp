#include <stdlib.h>
#include <unistd.h>

#include <atomic>
#include <stdexcept>
#include <string>
#include <system_error>

#include "check.hpp"
#include "logforge/indexer.hpp"

using logforge::Index;

static std::string write_temp(const std::string& text) {
    char path[] = "/tmp/logforge_indexer_XXXXXX";
    const int fd = ::mkstemp(path);
    CHECK(fd >= 0);
    CHECK(::write(fd, text.data(), text.size()) ==
          static_cast<ssize_t>(text.size()));
    ::close(fd);
    return path;
}

int main() {
    // Shared words, rare words, one very long word, no final newline.
    std::string text;
    for (int i = 0; i < 2000; ++i)
        text += "Error timeout id" + std::to_string(i % 97) + ", ok\n";
    text += std::string(500, 'x') + " last";

    Index expected;
    logforge::add_text(expected, text);

    const std::string path = write_temp(text);
    for (std::size_t threads : {1u, 2u, 4u, 8u})
        for (std::size_t chunk : {1u, 7u, 64u, 1u << 20})
            CHECK(logforge::build_index_parallel(path, threads, chunk) ==
                  expected);

    // A worker that fails must not leave the reader stuck on a full queue.
    for (std::size_t threads : {1u, 4u}) {
        std::atomic<int> calls{0};
        bool caught = false;
        try {
            logforge::build_index_parallel(
                path, threads, 1, [&](Index&, std::string_view) {
                    if (++calls >= 10) throw std::runtime_error("boom");
                });
        } catch (const std::runtime_error& e) {
            caught = std::string(e.what()) == "boom";
        }
        CHECK(caught);
    }
    ::unlink(path.c_str());

    // A reader failure (the file is now gone) must reach the caller.
    bool caught = false;
    try {
        logforge::build_index_parallel(path, 4, 64);
    } catch (const std::system_error&) {
        caught = true;
    }
    CHECK(caught);

    const std::string empty = write_temp("");
    CHECK(logforge::build_index_parallel(empty, 4, 64).empty());
    ::unlink(empty.c_str());
    std::cout << "indexer tests passed\n";
}
