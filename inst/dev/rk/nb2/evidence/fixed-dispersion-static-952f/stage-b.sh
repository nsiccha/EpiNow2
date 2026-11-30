#!/usr/bin/env bash
# Numerical comparison of the memory-checked static-activity LLVM (no CBE).
set -euo pipefail
out=$(pwd)/.cache/rk/nb2-static-952f
domain=$(pwd)/inst/dev/rk/nb2
/usr/lib/llvm-21/bin/clang++ -O2 -fPIC -c "$out/export/optimized.ll" -o "$out/kernel.o"
cp "$domain/adapter.c" "$domain/bridge.c" "$domain/model_api.h" "$domain/math_runtime.c" "$out/"
(
  cd "$out"
  PKG_CFLAGS=-std=gnu17 PKG_LIBS=-lm \
    R CMD SHLIB kernel.o adapter.c bridge.c math_runtime.c -o rkcranbridge.so
)
nm -u "$out/rkcranbridge.so" > "$out/undefined-symbols.txt"
Rscript "$domain/check_compiled.R" "$out"
