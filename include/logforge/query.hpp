#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "logforge/index.hpp"

namespace logforge {

struct WordCount {
    std::string word;
    std::uint64_t count;
};

// How many times word occurs; the query is case-insensitive.
std::uint64_t freq(const Index& index, std::string_view word);

// The k most frequent words, best first; ties go alphabetically.
std::vector<WordCount> top_k(const Index& index, std::size_t k);

}  // namespace logforge
