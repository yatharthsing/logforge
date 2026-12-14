#pragma once
#include <string>

#include "logforge/index.hpp"

namespace logforge {

// Replaces path with the new index. A reader sees the old file or the new
// one, never a mixture. Throws if any step fails.
void save_index(const Index& index, const std::string& path);

// Reads and validates an index file.
Index load_index(const std::string& path);

}  // namespace logforge
