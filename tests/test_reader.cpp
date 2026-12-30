#include <unistd.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

#include "check.hpp"
#include "logforge/index.hpp"
#include "logforge/reader.hpp"
#include "logforge/slicer.hpp"

using logforge::Index;

static Index count_file(const std::string& path, std::size_t chunk_size) {
    Index index;
    logforge::read_chunks(path, chunk_size, [&](std::string&& chunk) {
        logforge::add_text(index, chunk);
    });
    return index;
}

// Slices text in memory and checks that the slices join back to it.
static Index count_slices(const std::string& text, std::size_t chunk_size) {
    Index index;
    std::string joined;
    logforge::slice_chunks(text, chunk_size, [&](std::string_view slice) {
        CHECK(!slice.empty());
        joined += slice;
        logforge::add_text(index, slice);
    });
    CHECK(joined == text);
    return index;
}

int main() {
    const std::string path =
        (std::filesystem::temp_directory_path() /
         ("logforge_reader_" + std::to_string(::getpid())))
            .string();

    const std::string long_word(100, 'x');
    const std::string text =
        "timeout error, TIMEOUT\n" + long_word + " ok timeout";
    std::ofstream(path) << text;

    Index expected;
    logforge::add_text(expected, text);
    CHECK(expected.at("timeout") == 3);
    CHECK(expected.at(long_word) == 1);

    // Tiny blocks force words to be split across read() calls.
    for (const std::size_t size : {1, 2, 7, 4096}) {
        CHECK(count_file(path, size) == expected);
        CHECK(count_slices(text, size) == expected);
    }
    CHECK(count_slices("", 7).empty());

    std::ofstream(path, std::ios::trunc).close();
    CHECK(count_file(path, 7).empty());
    std::filesystem::remove(path);

    bool threw = false;
    try {
        count_file(path, 7);  // the file no longer exists
    } catch (const std::system_error&) {
        threw = true;
    }
    CHECK(threw);
    std::cout << "reader tests passed\n";
}
