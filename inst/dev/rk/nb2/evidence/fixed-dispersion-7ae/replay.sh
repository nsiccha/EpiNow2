#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")" && pwd)
clang=${CLANG:-/usr/lib/llvm-21/bin/clang++}
opt=${OPT:-/usr/lib/llvm-21/bin/opt}
out=$(mktemp -d "$root/replay.XXXXXX")
python3 "$root/instrument_asan.py" "$root/optimized.ll" "$out/marked.ll"
"$opt" -passes=asan -S "$out/marked.ll" -o "$out/asan.ll"
"$clang" -O1 -g -c "$out/asan.ll" -o "$out/kernel.o"
read -r -a r_cppflags <<< "$(R CMD config --cppflags)"
for source in adapter check_sanitizer math_runtime; do
  "$clang" -x c -std=c17 -O1 -g -fno-omit-frame-pointer \
    -fsanitize=address,undefined -fno-sanitize-recover=all \
    -I"$root" "${r_cppflags[@]}" -c "$root/$source.c" -o "$out/$source.o"
done
r_home=$(R RHOME)
"$clang" -fsanitize=address,undefined -fno-sanitize-recover=all \
  "$out/kernel.o" "$out/adapter.o" "$out/check_sanitizer.o" \
  "$out/math_runtime.o" -L"$r_home/lib" -Wl,-rpath,"$r_home/lib" \
  -lR -lm -o "$out/check-sanitizer"
printf 'Replay outputs: %s\n' "$out"
RK_CHECK_TRACE=1 ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
  UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 "$out/check-sanitizer"
