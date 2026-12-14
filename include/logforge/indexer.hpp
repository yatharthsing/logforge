#pragma once
#include <cstddef>
#include <functional>
#include <string>
#include <string_view>

#include "logforge/index.hpp"

namespace logforge {

// What a worker does with one chunk. Several threads call it at once.
using ChunkCounter = std::function<void(Index&, std::string_view)>;

// Counts the words of a file using one reader and `threads` workers.
// If the reader or a worker throws, every thread is joined first and the
// exception is then thrown to the caller.
Index build_index_parallel(const std::string& path, std::size_t threads,
                           std::size_t chunk_size,
                           const ChunkCounter& count = add_text);

}  // namespace logforge
