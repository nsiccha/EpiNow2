#!/usr/bin/env bash
# Standalone AddressSanitizer harness on the exported C kernel (no R process).
set -euo pipefail
out=$(pwd)/.cache/rk/nb2-static-952f
c=$out/c
domain=$(pwd)/inst/dev/rk/nb2
clang=/usr/lib/llvm-21/bin/clang
read -r -a r_cppflags <<< "$(R CMD config --cppflags)"
"$clang" -std=gnu17 -O1 -g -fno-omit-frame-pointer -fsanitize=address \
  -c "$c/kernel.c" -o "$c/asan-kernel.o" 2> "$c/asan-kernel-build.log"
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
RK_CHECK_TRACE=1 ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
  UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
  "$c/check-sanitizer-c" > "$c/sanitizer.json" 2> "$c/sanitizer.log"
cat "$c/sanitizer.json"
