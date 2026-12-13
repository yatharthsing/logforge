# LogForge

A parallel, crash-safe log indexer in C++20.

## Build and test
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j
    ctest --test-dir build --output-on-failure
