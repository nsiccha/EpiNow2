#!/bin/bash
# Interleaved timing: rounds x configurations x builds; each run does 3
# in-process repeats and prints ns per gradient. Run from the build directory.
cd "$(dirname "$0")"
for round in 1 2 3 4 5 6 7; do
  for spec in "24 20000" "0 20000" "102 8000" "147 8000"; do
    set -- $spec
    echo "$round $1 nat-pkg $(./nat-pkg points.bin time $1 $2 3 | tr '\n' ' ')"
    echo "$round $1 nat-olm $(./nat-olm points.bin time $1 $2 3 | tr '\n' ' ')"
    echo "$round $1 wasm64 $(node run.mjs epinow2-w64.wasm points.bin time $1 $2 3 | tr '\n' ' ')"
    echo "$round $1 wasm32 $(node run.mjs epinow2-w32cpp.wasm points.bin time $1 $2 3 | tr '\n' ' ')"
  done
done
