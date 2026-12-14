#include "logforge/storage.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "logforge/crc32.hpp"

// Layout, all numbers little-endian:
//   "LFIX" | version u32 | entry_count u64
//   entry_count times: word_len u32 | word | count u64
//   CRC32 u32 of everything above
namespace logforge {
namespace {

constexpr std::string_view kMagic = "LFIX";
constexpr std::uint32_t kVersion = 1;
constexpr std::size_t kHeaderSize = 4 + 4 + 8;
constexpr std::size_t kFooterSize = 4;

// Appends value, lowest byte first.
template <class T>
void put(std::string& out, T value) {
    for (std::size_t i = 0; i < sizeof(T); ++i)
        out.push_back(static_cast<char>((value >> (8 * i)) & 0xFF));
}

// Walks through the bytes and never reads past the end.
class Cursor {
public:
    explicit Cursor(std::string_view data) : data_(data) {}

    std::string_view take(std::size_t n) {
        if (n > data_.size())
            throw std::runtime_error("bad index: unexpected end of data");
        const std::string_view piece = data_.substr(0, n);
        data_.remove_prefix(n);
        return piece;
    }

    template <class T>
    T get() {
        const std::string_view piece = take(sizeof(T));
        T value = 0;
        for (std::size_t i = 0; i < sizeof(T); ++i)
            value |= static_cast<T>(static_cast<unsigned char>(piece[i]))
                     << (8 * i);
        return value;
    }

    bool empty() const { return data_.empty(); }

private:
    std::string_view data_;
};

}  // namespace

std::string serialize(const Index& index) {
    // Sort, so that equal indexes always give identical files.
    std::vector<const Index::value_type*> entries;
    entries.reserve(index.size());
    for (const auto& entry : index) entries.push_back(&entry);
    std::sort(entries.begin(), entries.end(),
              [](const auto* a, const auto* b) { return a->first < b->first; });

    std::string out(kMagic);
    put<std::uint32_t>(out, kVersion);
    put<std::uint64_t>(out, entries.size());
    for (const auto* entry : entries) {
        const std::string& word = entry->first;
        if (word.size() > UINT32_MAX)
            throw std::runtime_error("word too long to save");
        put<std::uint32_t>(out, static_cast<std::uint32_t>(word.size()));
        out += word;
        put<std::uint64_t>(out, entry->second);
    }
    put<std::uint32_t>(out, crc32(out));
    return out;
}

Index deserialize(std::string_view bytes) {
    if (bytes.size() < kHeaderSize + kFooterSize)
        throw std::runtime_error("bad index: file too short");

    const std::string_view body = bytes.substr(0, bytes.size() - kFooterSize);
    Cursor in(body);
    if (in.take(kMagic.size()) != kMagic)
        throw std::runtime_error("bad index: not a LogForge file");
    if (in.get<std::uint32_t>() != kVersion)
        throw std::runtime_error("bad index: unsupported version");

    Cursor footer(bytes.substr(body.size()));
    if (footer.get<std::uint32_t>() != crc32(body))
        throw std::runtime_error("bad index: checksum mismatch");

    const auto entry_count = in.get<std::uint64_t>();
    Index index;  // no reserve(): entry_count is not trusted yet
    for (std::uint64_t i = 0; i < entry_count; ++i) {
        const auto length = in.get<std::uint32_t>();
        if (length == 0) throw std::runtime_error("bad index: empty word");
        std::string word(in.take(length));  // checked before allocating
        const auto count = in.get<std::uint64_t>();
        if (!index.emplace(std::move(word), count).second)
            throw std::runtime_error("bad index: repeated word");
    }
    if (!in.empty()) throw std::runtime_error("bad index: extra data");
    return index;
}

}  // namespace logforge
