#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace logforge {
namespace detail {

// table[b] = effect of pushing the byte b through 8 rounds of division.
constexpr std::array<std::uint32_t, 256> make_crc_table() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t b = 0; b < 256; ++b) {
        std::uint32_t r = b;
        for (int bit = 0; bit < 8; ++bit)
            r = (r & 1) ? (r >> 1) ^ 0xEDB88320u : r >> 1;
        table[b] = r;
    }
    return table;
}

inline constexpr auto kCrcTable = make_crc_table();

}  // namespace detail

// CRC-32 as used by zlib. Pass an earlier result as prev to continue it.
constexpr std::uint32_t crc32(std::string_view data,
                              std::uint32_t prev = 0) noexcept {
    std::uint32_t crc = ~prev;
    for (const char c : data) {
        const auto byte = static_cast<unsigned char>(c);
        crc = (crc >> 8) ^ detail::kCrcTable[(crc ^ byte) & 0xFF];
    }
    return ~crc;
}

}  // namespace logforge
