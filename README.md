# LogForge

A log indexer in C++20 for Linux: count words once, save the index crash-safely,
then query it. Parallel indexing and the mmap backend are not built yet.

## Build and test
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j
    ctest --test-dir build --output-on-failure

## Usage
    build/logforge index app.log -o v1.idx
    build/logforge verify v1.idx
    build/logforge freq v1.idx error
    build/logforge topk v1.idx 20
    build/logforge diff v1.idx v2.idx --top 20

A word is a run of ASCII letters, digits or underscore, lowercased.

## Limitations
- ASCII only.
- Each query loads the whole index into memory.
- Crash and power-loss behaviour has not been tested by fault injection yet.
