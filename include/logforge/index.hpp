#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

#include "logforge/tokenizer.hpp"

namespace logforge {

// Lets the map be searched with a string_view, without building a string.
struct StringHash {
    using is_transparent = void;
    std::size_t operator()(std::string_view s) const noexcept {
        return std::hash<std::string_view>{}(s);
    }
};

using Index = std::unordered_map<std::string, std::uint64_t, StringHash,
                                 std::equal_to<>>;

inline void add_word(Index& index, std::string_view word) {
    if (auto it = index.find(word); it != index.end())
        ++it->second;
    else
        index.emplace(std::string(word), 1);
}

// text must not start or end in the middle of a word.
inline void add_text(Index& index, std::string_view text) {
    for_each_word(text, [&](std::string_view w) { add_word(index, w); });
}

}  // namespace logforge
