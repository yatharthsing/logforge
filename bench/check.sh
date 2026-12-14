#!/usr/bin/env bash
# Compare logforge with the Python reference on tidy and messy input.
set -euo pipefail
cd "$(dirname "$0")/.."

dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT

python3 bench/gen_data.py -o "$dir/zipf.log" --size-mb 10 >/dev/null
python3 - "$dir/messy.log" <<'PY'
import random
import sys

rng = random.Random(7)
alphabet = b"abcXYZ019_ .,;-\n\t\x00\xc3\xa9"
with open(sys.argv[1], "wb") as out:
    out.write(bytes(rng.choices(alphabet, k=3 * 1024 * 1024)))
PY

for f in "$dir"/*.log; do
    build/logforge index "$f" -o "$dir/out.idx" >/dev/null
    build/logforge verify "$dir/out.idx" >/dev/null
    for t in 2 4 8; do
        build/logforge index "$f" -o "$dir/t$t.idx" --threads "$t" >/dev/null
        cmp "$dir/out.idx" "$dir/t$t.idx"
    done
    build/logforge topk "$dir/out.idx" 10000000 > "$dir/cpp.txt"
    python3 bench/reference.py "$f" 10000000 > "$dir/py.txt"
    cmp "$dir/cpp.txt" "$dir/py.txt"
    echo "MATCH $(basename "$f"): $(wc -l < "$dir/py.txt") unique words"
done

