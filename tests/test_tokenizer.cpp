#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "logforge/tokenizer.hpp"

#define CHECK(cond)                                        \
    do {                                                   \
        if (!(cond)) {                                     \
            std::cerr << "FAILED: " #cond " at line "      \
                      << __LINE__ << '\n';                 \
            std::exit(1);                                  \
        }                                                  \
    } while (0)

using Words = std::vector<std::string>;

static Words split(std::string_view text) {
    Words out;
    logforge::for_each_word(text, [&](std::string_view w) { out.emplace_back(w); });
    return out;
}

int main() {
    CHECK(split("").empty());
    CHECK(split(" .,;\n\t ").empty());
    CHECK((split("Error ERROR error") == Words{"error", "error", "error"}));
    CHECK((split("user_id=42") == Words{"user_id", "42"}));
    CHECK((split("caf\xc3\xa9 ok") == Words{"caf", "ok"}));
    CHECK((split("no newline") == Words{"no", "newline"}));
    std::cout << "tokenizer tests passed\n";
}
