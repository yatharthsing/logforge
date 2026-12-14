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
