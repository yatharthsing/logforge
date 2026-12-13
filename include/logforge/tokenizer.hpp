#pragma once
#include <string>
#include <string_view>

namespace logforge {

constexpr bool is_word(char c) noexcept {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_';
}

constexpr char to_lower(char c) noexcept {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

// Calls fn(word) once per word, lowercased.
// The view passed to fn is valid only during that call.
template <class Fn>
void for_each_word(std::string_view text, Fn&& fn) {
    std::string word;  // reused, so its memory is not reallocated per word
    for (const char c : text) {
        if (is_word(c)) {
            word.push_back(to_lower(c));
        } else if (!word.empty()) {
            fn(std::string_view(word));
            word.clear();
        }
    }
    if (!word.empty()) fn(std::string_view(word));  // no final separator
}

}  // namespace logforge
