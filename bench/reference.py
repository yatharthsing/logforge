#!/usr/bin/env python3
"""Independent word count, used to check logforge's topk output."""
import collections
import re
import sys


def main():
    path, k = sys.argv[1], int(sys.argv[2])
    with open(path, "rb") as f:
        data = f.read()
    # Bytes pattern and bytes.lower() treat only ASCII as letters.
    counts = collections.Counter(
        w.lower() for w in re.findall(rb"[A-Za-z0-9_]+", data))
    ranked = sorted(counts.items(), key=lambda item: (-item[1], item[0]))
    for word, count in ranked[:k]:
        print(word.decode("ascii"), count)


if __name__ == "__main__":
    main()
