#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "logforge/cli.hpp"
#include "logforge/index.hpp"
#include "logforge/query.hpp"
#include "logforge/reader.hpp"

namespace {

constexpr const char* kUsage =
    "usage:\n"
    "  logforge index <log> -o <idx> [--threads N] [--io read|mmap]\n"
    "  logforge freq <idx> <word>\n"
    "  logforge topk <idx> <K>\n"
    "  logforge diff <old.idx> <new.idx> [--top N]\n"
    "  logforge verify <idx>\n"
    "until index files exist, freq and topk take the log file itself\n";

constexpr std::size_t kChunkSize = 1 << 20;  // 1 MiB

logforge::Index build_index(const std::string& path) {
    logforge::Index index;
    logforge::read_chunks(path, kChunkSize, [&](std::string&& chunk) {
        logforge::add_text(index, chunk);
    });
    return index;
}

void run(const logforge::Options& opt) {
    using logforge::Command;
    switch (opt.command) {
        case Command::Freq:
            std::cout << logforge::freq(build_index(opt.input), opt.word)
                      << '\n';
            break;
        case Command::TopK: {
            const logforge::Index index = build_index(opt.input);
            for (const auto& [word, count] : logforge::top_k(index, opt.k))
                std::cout << word << ' ' << count << '\n';
            break;
        }
        case Command::Index: {
            // Refuse options we would otherwise silently ignore.
            if (opt.threads != 1 || opt.io != logforge::IoMode::Read)
                throw std::runtime_error("threads and mmap are not built yet");
            const logforge::Index index = build_index(opt.input);
            std::uint64_t total = 0;
            for (const auto& entry : index) total += entry.second;
            std::cout << "total words: " << total << '\n'
                      << "unique words: " << index.size() << '\n';
            std::cerr << "note: " << opt.output
                      << " not written; saving is not built yet\n";
            break;
        }
        case Command::Diff:
        case Command::Verify:
            throw std::runtime_error("this command is not built yet");
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        run(logforge::parse_args(argc, argv));
        return 0;
    } catch (const std::invalid_argument& e) {
        std::cerr << "error: " << e.what() << '\n' << kUsage;
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
