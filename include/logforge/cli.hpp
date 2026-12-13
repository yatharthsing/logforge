#pragma once
#include <cstddef>
#include <string>

namespace logforge {

enum class Command { Index, Freq, TopK, Diff, Verify };
enum class IoMode { Read, Mmap };

struct Options {
    Command command{};
    std::string input;    // log file, or the (first) index file
    std::string second;   // diff: the newer index file
    std::string output;   // index: -o
    std::string word;     // freq
    std::size_t k = 20;   // topk K, or diff --top
    std::size_t threads = 1;
    IoMode io = IoMode::Read;
};

// Throws std::invalid_argument if the command line is wrong.
Options parse_args(int argc, const char* const argv[]);

}  // namespace logforge
