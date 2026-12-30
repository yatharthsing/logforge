#pragma once
#include <cstddef>
#include <stdexcept>
#include <string_view>

#include "logforge/tokenizer.hpp"

namespace logforge {

// Cuts text into slices of about chunk_size bytes that never split a word.
// The slices point into text: nothing is copied.
template <class Sink>
void slice_chunks(std::string_view text, std::size_t chunk_size, Sink&& sink) {
    if (chunk_size == 0) throw std::invalid_argument("chunk size is zero");

    std::size_t begin = 0;
    while (begin < text.size()) {
        const std::size_t left = text.size() - begin;
        std::size_t end = chunk_size < left ? begin + chunk_size : text.size();
        while (end < text.size() && is_word(text[end])) ++end;  // finish word
        sink(text.substr(begin, end - begin));
        begin = end;
    }
}

}  // namespace logforge
