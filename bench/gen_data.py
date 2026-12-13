#!/usr/bin/env python3
"""Write a repeatable log-like text file with skewed word frequencies."""
import argparse
import itertools
import pathlib
import random

COMMON = ["info", "request", "user", "ok", "get", "warn", "error", "timeout",
          "retry", "failed", "connection", "database", "cache", "post"]
WORDS_PER_LINE = 12
LINES_PER_BATCH = 1000


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("-o", "--output", default="bench/data/app.log")
    ap.add_argument("--size-mb", type=int, default=10)
    ap.add_argument("--vocab", type=int, default=50000)
    ap.add_argument("--seed", type=int, default=42)
    args = ap.parse_args()

    extra = max(0, args.vocab - len(COMMON))
    words = (COMMON + [f"id_{i}" for i in range(extra)])[:args.vocab]
    # Zipf weights: the word at rank r gets weight 1/r.
    cum = list(itertools.accumulate(1 / r for r in range(1, len(words) + 1)))

    rng = random.Random(args.seed)
    target = args.size_mb * 1024 * 1024
    written = 0

    path = pathlib.Path(args.output)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="ascii", newline="\n") as out:
        while written < target:
            picks = rng.choices(words, cum_weights=cum,
                                k=WORDS_PER_LINE * LINES_PER_BATCH)
            batch = "".join(
                " ".join(picks[i:i + WORDS_PER_LINE]) + "\n"
                for i in range(0, len(picks), WORDS_PER_LINE))
            out.write(batch)
            written += len(batch)

    print(f"wrote {written} bytes to {path}")


if __name__ == "__main__":
    main()
