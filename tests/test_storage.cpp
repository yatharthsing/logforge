#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

#include "check.hpp"
#include "logforge/crc32.hpp"
#include "logforge/storage.hpp"

using logforge::deserialize;
using logforge::Index;
using logforge::serialize;

static bool rejected(std::string_view bytes) {
    try {
        deserialize(bytes);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

// Recompute the footer, so that damage gets past the checksum.
static std::string reseal(std::string bytes) {
    bytes.resize(bytes.size() - 4);
    const std::uint32_t crc = logforge::crc32(bytes);
    for (int i = 0; i < 4; ++i)
        bytes.push_back(static_cast<char>((crc >> (8 * i)) & 0xFF));
    return bytes;
}

int main() {
    Index index;
    logforge::add_text(index, "error timeout error ok");
    const std::string good = serialize(index);

    CHECK(deserialize(good) == index);
    CHECK(deserialize(serialize(Index{})).empty());

    // Same contents inserted in another order give the same bytes.
    Index other;
    logforge::add_text(other, "ok error timeout error");
    CHECK(serialize(other) == good);

    // Truncated at any length.
    for (std::size_t n = 0; n < good.size(); ++n)
        CHECK(rejected(std::string_view(good).substr(0, n)));

    // Any single flipped bit.
    for (std::size_t i = 0; i < good.size(); ++i) {
        for (int bit = 0; bit < 8; ++bit) {
            std::string bad = good;
            bad[i] = static_cast<char>(bad[i] ^ (1 << bit));
            CHECK(rejected(bad));
        }
    }

    // Valid checksum but lying fields: the bounds checks must catch these.
    std::string huge_length = good;
    huge_length.replace(16, 4, 4, '\xFF');  // first word_len
    CHECK(rejected(reseal(huge_length)));

    std::string huge_count = good;
    huge_count.replace(8, 8, 8, '\xFF');  // entry_count
    CHECK(rejected(reseal(huge_count)));

    std::string zero_count = good;
    zero_count.replace(8, 8, 8, '\0');  // entries become extra data
    CHECK(rejected(reseal(zero_count)));

    std::cout << "storage tests passed\n";
}
