#include <stdlib.h>
#include <unistd.h>

#include <string>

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
    ::unlink(path.c_str());

    const std::string empty = write_temp("");
    CHECK(logforge::build_index_parallel(empty, 4, 64).empty());
    ::unlink(empty.c_str());
    std::cout << "indexer tests passed\n";
}
