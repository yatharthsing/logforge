#include "logforge/cli.hpp"

#include <charconv>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace logforge {
namespace {

std::size_t parse_count(std::string_view text) {
    std::size_t value = 0;
    const char* end = text.data() + text.size();
    auto [ptr, ec] = std::from_chars(text.data(), end, value);
    if (ec != std::errc{} || ptr != end || value == 0)
        throw std::invalid_argument("not a positive whole number: " +
                                    std::string(text));
    return value;
}

Command parse_command(std::string_view name) {
    if (name == "index") return Command::Index;
    if (name == "freq") return Command::Freq;
    if (name == "topk") return Command::TopK;
    if (name == "diff") return Command::Diff;
    if (name == "verify") return Command::Verify;
    throw std::invalid_argument("unknown command: " + std::string(name));
}

}  // namespace

Options parse_args(int argc, const char* const argv[]) {
    if (argc < 2) throw std::invalid_argument("missing command");

    Options opt;
    opt.command = parse_command(argv[1]);

    std::vector<std::string_view> pos;  // arguments that are not flags
    for (int i = 2; i < argc; ++i) {
        const std::string_view arg = argv[i];
        auto next = [&]() -> std::string_view {
            if (i + 1 >= argc)
                throw std::invalid_argument(std::string(arg) + " needs a value");
            return argv[++i];
        };

        if (opt.command == Command::Index && arg == "-o") {
            opt.output = next();
        } else if (opt.command == Command::Index && arg == "--threads") {
            opt.threads = parse_count(next());
        } else if (opt.command == Command::Index && arg == "--io") {
            const std::string_view mode = next();
            if (mode == "read") opt.io = IoMode::Read;
            else if (mode == "mmap") opt.io = IoMode::Mmap;
            else throw std::invalid_argument("--io must be read or mmap");
        } else if (opt.command == Command::Diff && arg == "--top") {
            opt.k = parse_count(next());
        } else if (arg.starts_with("-")) {
            throw std::invalid_argument("unknown option: " + std::string(arg));
        } else {
            pos.push_back(arg);
        }
    }

    const bool two = opt.command == Command::Freq ||
                     opt.command == Command::TopK ||
                     opt.command == Command::Diff;
    if (pos.size() != (two ? 2u : 1u))
        throw std::invalid_argument("wrong number of arguments");

    opt.input = pos[0];
    if (opt.command == Command::Freq) opt.word = pos[1];
    if (opt.command == Command::TopK) opt.k = parse_count(pos[1]);
    if (opt.command == Command::Diff) opt.second = pos[1];
    if (opt.command == Command::Index && opt.output.empty())
        throw std::invalid_argument("index needs -o <file>");
    return opt;
}

}  // namespace logforge
