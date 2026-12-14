#pragma once
#include <string>
#include <string_view>

#include "logforge/index.hpp"

namespace logforge {

// Turns an index into the bytes of an index file.
std::string serialize(const Index& index);

// The reverse. Throws std::runtime_error if the bytes are not a valid index.
Index deserialize(std::string_view bytes);

}  // namespace logforge
