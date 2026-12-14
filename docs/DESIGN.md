# Design notes

## Week 1: Foundations
- CMake: one build recipe for laptop and CI. Rejected: typing g++ commands by hand.
- Hand-written CLI parser: small and dependency-free. Rejected: a parsing library.
- Move-only Fd class: one owner, closed automatically. Rejected: manual close().
- CTest with a CHECK macro, plus ASan/UBSan in CI. Rejected: assert, which Release disables.
- Seeded Zipf data generator: repeatable, skewed input. Rejected: random uniform words.

## Week 2: Single-threaded indexer
- ASCII tokeniser, no locale. Rejected: std::isalnum.
- Blocks are cut at separators, carrying the tail. Rejected: counting raw blocks.
- Hash map with string_view lookup. Rejected: a new string for every lookup.
- Size-K min-heap with alphabetical ties. Rejected: sorting every word.
- Checked against an independent Python count. Rejected: hand-made tests only.

## Week 3: Persistence
- Own little-endian binary format, sorted by word. Rejected: dumping structs.
- CRC32 plus bounds checks on load. Rejected: trusting a matching checksum.
- Temp file, fsync, rename, fsync dir. Rejected: overwriting in place.
- Whole index loaded per query. Rejected for now: a searchable on-disk format.
- diff keeps only the K largest changes in a heap. Rejected: sorting all changes.

## Week 4: Threads
- One reader, N workers, a queue of 2N chunks. Rejected: an unbounded queue.
- Each worker owns a map, merged after join. Rejected for now: one shared locked map.
- wait() with a predicate. Rejected: a bare wait, which breaks on spurious wakeups.
- A failing worker stores its exception and closes the queue. Rejected: letting it
  escape the thread, which terminates the program.
- Thread counts 1, 2, 4, 8 must give byte-identical files. Rejected: comparing
  only unique-word totals.

## Bug log
- CMake "target already exists": an append was run twice. ctest still passed on
  stale build files. Fix: removed the copy; chain build and commit with &&.
- TSan "unexpected memory mapping": address randomisation clashed with TSan's
  memory layout. Fix: setarch -R locally; lower vm.mmap_rnd_bits in CI.
