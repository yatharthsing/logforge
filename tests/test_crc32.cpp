#include <string>

#include "check.hpp"
#include "logforge/crc32.hpp"

using logforge::crc32;

int main() {
    CHECK(crc32("") == 0u);
    CHECK(crc32("123456789") == 0xCBF43926u);  // published check value

    // Two pieces give the same result as one.
    CHECK(crc32("6789", crc32("12345")) == 0xCBF43926u);

    // Flipping any single bit must change the checksum.
    std::string data = "timeout error 42";
    const auto original = crc32(data);
    for (char& c : data) {
        for (int bit = 0; bit < 8; ++bit) {
            c = static_cast<char>(c ^ (1 << bit));
            CHECK(crc32(data) != original);
            c = static_cast<char>(c ^ (1 << bit));
        }
    }
    std::cout << "crc32 tests passed\n";
}
