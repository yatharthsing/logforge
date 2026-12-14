#pragma once
#include <cstddef>
#include <string>

#include "logforge/index.hpp"

namespace logforge {

// Counts the words of a file using one reader and `threads` workers.
Index build_index_parallel(const std::string& path, std::size_t threads,
                           std::size_t chunk_size);

}  // namespace logforge
