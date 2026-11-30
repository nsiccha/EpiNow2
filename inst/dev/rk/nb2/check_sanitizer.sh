#!/usr/bin/env bash
set -euo pipefail
# Instrument the accepted post-AD LLVM and the actual packed-data boundary.
out=${1:?Usage: check_sanitizer.sh ARTIFACT_DIRECTORY}
: "${CLANG:?Set clang++ matching the Enzyme LLVM version}"
: "${OPT:?Set opt matching the Enzyme LLVM version}"
domain=$(pwd)/inst/dev/rk/nb2
out=$(cd "$out" && pwd)
Rscript "$domain/make_sanitizer_fixture.R" "$out"
python3 "$domain/instrument_asan.py" "$out/export/optimized.ll" \
  "$out/asan-marked.ll"
"$OPT" -passes=asan -S "$out/asan-marked.ll" -o "$out/asan.ll"
"$CLANG" -O1 -g -c "$out/asan.ll" -o "$out/asan-kernel.o"
"$CLANG" -x c -std=c17 -O1 -g -fno-omit-frame-pointer \
  -fsanitize=address,undefined -fno-sanitize-recover=all \
  -I"$domain" -I"$out" -c "$domain/adapter.c" -o "$out/asan-adapter.o"
"$CLANG" -x c -std=c17 -O1 -g -fno-omit-frame-pointer \
  -fsanitize=address,undefined -fno-sanitize-recover=all \
  -I"$domain" -I"$out" -c "$domain/check_sanitizer.c" \
  -o "$out/asan-driver.o"
read -r -a r_cppflags <<< "$(R CMD config --cppflags)"
"$CLANG" -x c -std=c17 -O1 -g -fsanitize=address,undefined \
  -fno-sanitize-recover=all "${r_cppflags[@]}" \
  -c "$domain/math_runtime.c" -o "$out/asan-math.o"
r_home=$(R RHOME)
"$CLANG" -fsanitize=address,undefined -fno-sanitize-recover=all \
  "$out/asan-kernel.o" "$out/asan-adapter.o" "$out/asan-driver.o" \
  "$out/asan-math.o" -L"$r_home/lib" -Wl,-rpath,"$r_home/lib" \
  -lR -lm -o "$out/check-sanitizer"
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
  UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
  "$out/check-sanitizer" > "$out/sanitizer.json" \
  2> "$out/sanitizer.log"
cat "$out/sanitizer.json"
