#!/usr/bin/env bash
# Portable C export of the already-checked static-activity LLVM, then the same checks on the C.
set -euo pipefail
out=$(pwd)/.cache/rk/nb2-static-952f
c=$out/c
domain=$(pwd)/inst/dev/rk/nb2
cbe=/home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/cran-toolchain/cbe-landed-bit-counts/llvm-cbe
clang=/usr/lib/llvm-21/bin/clang
mkdir -p "$c"
"$cbe" "$out/export/optimized.ll" -o "$c/kernel.c"
cp "$out/reference.json" "$out/native-values.txt" "$c/"
cp "$domain/adapter.c" "$domain/bridge.c" "$domain/model_api.h" "$domain/math_runtime.c" "$c/"
(
  cd "$c"
  PKG_CFLAGS=-std=gnu17 PKG_LIBS=-lm \
    R CMD SHLIB kernel.c adapter.c bridge.c math_runtime.c -o rkcranbridge.so
)
nm -u "$c/rkcranbridge.so" > "$c/undefined-symbols.txt"
Rscript "$domain/check_compiled.R" "$c"
# AddressSanitizer on the exported C kernel; UBSan stays on the C boundary and driver only.
read -r -a r_cppflags <<< "$(R CMD config --cppflags)"
"$clang" -std=gnu17 -O1 -g -fno-omit-frame-pointer -fsanitize=address \
  -c "$c/kernel.c" -o "$c/asan-kernel.o"
for source in adapter check_sanitizer math_runtime; do
  "$clang" -x c -std=c17 -O1 -g -fno-omit-frame-pointer \
    -fsanitize=address,undefined -fno-sanitize-recover=all \
    -I"$domain" -I"$out" "${r_cppflags[@]}" \
    -c "$domain/$source.c" -o "$c/asan-$source.o"
done
r_home=$(R RHOME)
"$clang" -fsanitize=address,undefined -fno-sanitize-recover=all \
  "$c/asan-kernel.o" "$c/asan-adapter.o" "$c/asan-check_sanitizer.o" \
  "$c/asan-math_runtime.o" -L"$r_home/lib" -Wl,-rpath,"$r_home/lib" \
  -lR -lm -o "$c/check-sanitizer-c"
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
  UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
  "$c/check-sanitizer-c" > "$c/sanitizer.json" 2> "$c/sanitizer.log"
cat "$c/sanitizer.json"
