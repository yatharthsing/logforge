#include "logforge/reader.hpp"

#include <unistd.h>

#include <cerrno>
#include <stdexcept>
#include <system_error>
#include <utility>
#include <vector>

#include "logforge/fd.hpp"
#include "logforge/tokenizer.hpp"

namespace logforge {

void read_chunks(const std::string& path, std::size_t chunk_size,
                 const ChunkSink& sink) {
    if (chunk_size == 0) throw std::invalid_argument("chunk size is zero");

    const Fd fd = Fd::open(path, O_RDONLY);
    std::vector<char> buf(chunk_size);
    std::string carry;  // unfinished word left over from earlier blocks

    for (;;) {
        const ssize_t n = ::read(fd.get(), buf.data(), buf.size());
        if (n < 0) {
            if (errno == EINTR) continue;
            throw std::system_error(errno, std::generic_category(),
                                    "read " + path);
        }
        if (n == 0) break;  // end of file

        const std::size_t old_size = carry.size();
        carry.append(buf.data(), static_cast<std::size_t>(n));

        // carry held only word bytes, so search just the new bytes.
        std::size_t cut = carry.size();
        while (cut > old_size && is_word(carry[cut - 1])) --cut;
        if (cut == old_size) continue;  // no separator yet

        std::string tail = carry.substr(cut);
        carry.resize(cut);
        sink(std::move(carry));
        carry = std::move(tail);
    }
    if (!carry.empty()) sink(std::move(carry));
}

}  // namespace logforge
