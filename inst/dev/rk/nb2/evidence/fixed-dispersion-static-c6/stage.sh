#!/usr/bin/env bash
# Bounded re-export of the frozen static NB2 IR with the six-patch LLVM-CBE.
# Order: CBE, gcc stack-usage gate, R build and check; AddressSanitizer only if all of that passes.
set -euo pipefail
out=$(pwd)/.cache/rk/nb2-static-952f-c6
c=$out/c
domain=$(pwd)/inst/dev/rk/nb2
clang=/usr/lib/llvm-21/bin/clang
( ulimit -v 8000000; timeout 300 "$out/tool/llvm-cbe" "$out/optimized.ll" -o "$c/kernel.c" ) 2> "$c/cbe.log"
sha256sum "$c/kernel.c"
( cd "$c"; ulimit -v 8000000; timeout 300 gcc -std=gnu17 -fpic -g -O2 -fno-omit-frame-pointer \
    -fstack-protector-strong -fstack-clash-protection -fstack-usage -c kernel.c -o stack-usage.o ) \
    2> "$c/stack-usage-build.log"
total=$(awk -F'\t' '{s+=$2} END {print s}' "$c/stack-usage.su")
largest=$(sort -t$'\t' -k2,2nr "$c/stack-usage.su" | head -1 | cut -f2)
limit=$(Rscript -e 'cat(Cstack_info()[["size"]])')
echo "largest_frame=$largest total_frames=$total r_c_stack=$limit"
if [ $((total * 2)) -ge "$limit" ]; then echo "Frames too large for R's C stack; stopping before R."; exit 3; fi
cp "$out/reference.json" "$out/native-values.txt" "$c/"
cp "$domain/adapter.c" "$domain/bridge.c" "$domain/model_api.h" "$domain/math_runtime.c" "$c/"
( cd "$c"; ulimit -v 8000000; PKG_CFLAGS=-std=gnu17 PKG_LIBS=-lm timeout 600 \
    R CMD SHLIB kernel.c adapter.c bridge.c math_runtime.c -o rkcranbridge.so ) > "$c/shlib.log" 2>&1
nm -u "$c/rkcranbridge.so" > "$c/undefined-symbols.txt"
timeout 600 Rscript "$domain/check_compiled.R" "$c"
echo "GCC R check passed; starting bounded AddressSanitizer build"
read -r -a r_cppflags <<< "$(R CMD config --cppflags)"
( ulimit -v 6000000; timeout 300 "$clang" -std=gnu17 -O1 -g -fno-omit-frame-pointer -fsanitize=address \
    -c "$c/kernel.c" -o "$c/asan-kernel.o" ) 2> "$c/asan-kernel-build.log"
for source in adapter check_sanitizer math_runtime; do
  "$clang" -x c -std=c17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all \
    -I"$domain" -I"$out" "${r_cppflags[@]}" -c "$domain/$source.c" -o "$c/asan-$source.o"
done
r_home=$(R RHOME)
"$clang" -fsanitize=address,undefined -fno-sanitize-recover=all "$c/asan-kernel.o" "$c/asan-adapter.o" \
  "$c/asan-check_sanitizer.o" "$c/asan-math_runtime.o" -L"$r_home/lib" -Wl,-rpath,"$r_home/lib" -lR -lm \
  -o "$c/check-sanitizer-c"
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
  timeout 300 "$c/check-sanitizer-c" > "$c/sanitizer.json" 2> "$c/sanitizer.log"
cat "$c/sanitizer.json"
