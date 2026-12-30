# LogForge

A log indexer in C++20 for Linux: count words once with several threads, save the
index crash-safely, then query it. The mmap backend is not built yet.

## Build and test
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j
    ctest --test-dir build --output-on-failure

## Usage
    build/logforge index app.log -o v1.idx --threads 8
    build/logforge verify v1.idx
    build/logforge freq v1.idx error
    build/logforge topk v1.idx 20
    build/logforge diff v1.idx v2.idx --top 20

A word is a run of ASCII letters, digits or underscore, lowercased.

## How indexing works
One thread reads the file in 1 MiB blocks cut at word boundaries and puts them in
a bounded queue. Worker threads take blocks and count words in their own maps, with
no locks. After all workers finish, the maps are merged. Every thread count gives a
byte-identical index file, which `bench/check.sh` verifies. CI runs the tests under
ASan, UBSan and ThreadSanitizer.

## Limitations
- ASCII only.
- Each query loads the whole index into memory.
- Merging the worker maps is serial.
- No speedup measurements yet.
- Crash and power-loss behaviour has not been tested by fault injection yet.
