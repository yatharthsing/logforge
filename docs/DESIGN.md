# Design notes

## Week 1: Foundations
- CMake: one build recipe for laptop and CI. Rejected: typing g++ commands by hand.
- Hand-written CLI parser: small and dependency-free. Rejected: a parsing library.
- Move-only Fd class: one owner, closed automatically. Rejected: manual close().
- CTest with a CHECK macro, plus ASan/UBSan in CI. Rejected: assert, which Release disables.
- Seeded Zipf data generator: repeatable, skewed input. Rejected: random uniform words.
