#pragma once
#include <cstddef>
#include <functional>
#include <string>

namespace logforge {

using ChunkSink = std::function<void(std::string&&)>;

// Reads the file with read() and hands sink chunks that never split a word.
void read_chunks(const std::string& path, std::size_t chunk_size,
                 const ChunkSink& sink);

}  // namespace logforge
