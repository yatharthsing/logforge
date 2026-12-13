#include <exception>
#include <iostream>
#include <stdexcept>

#include "logforge/cli.hpp"

namespace {
constexpr const char* kUsage =
    "usage:\n"
    "  logforge index <log> -o <idx> [--threads N] [--io read|mmap]\n"
    "  logforge freq <idx> <word>\n"
    "  logforge topk <idx> <K>\n"
    "  logforge diff <old.idx> <new.idx> [--top N]\n"
    "  logforge verify <idx>\n";
}

int main(int argc, char* argv[]) {
    try {
        const logforge::Options opt = logforge::parse_args(argc, argv);
        std::cout << "parsed OK: input=" << opt.input
                  << " threads=" << opt.threads << " k=" << opt.k << '\n';
        return 0;
    } catch (const std::invalid_argument& e) {
        std::cerr << "error: " << e.what() << '\n' << kUsage;
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
