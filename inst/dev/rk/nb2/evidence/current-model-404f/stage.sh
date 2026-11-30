#!/usr/bin/env bash
# Current-model fixed-dispersion NB2 (primary.jl 8277d46c, RK b20a54ee emission 0b4fd2e6)
# with the repaired static libEnzyme 404f3acb (LLVM 21 plugin 4354bd1a).
# A: Enzyme export + AddressSanitizer harness on the post-AD LLVM (42 points x 20).
# B: R comparison of the native LLVM build.
# C: bounded portable C with the six-patch LLVM-CBE, gcc stack gate, R comparison. No C ASan.
set -euo pipefail
cd /home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk
out=$(pwd)/.cache/rk/nb2-b20a-404f
c=$out/c
domain=$(pwd)/inst/dev/rk/nb2
export CLANG=/usr/lib/llvm-21/bin/clang++ OPT=/usr/lib/llvm-21/bin/opt
plugin=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/enzyme-static-404f3acb/LLVMEnzyme-21.so
sha256sum "$plugin" "$out/primal.cpp" "$domain/enzyme-wrapper.cpp" "$out/tool/llvm-cbe"
echo "== stage A: Enzyme export and AddressSanitizer"
cp "$domain/enzyme-wrapper.cpp" "$out/enzyme-wrapper.cpp"
python3 "$domain/../evidence/gp-covariance/native_export.py" \
  "$out/enzyme-wrapper.cpp" "$out/export" \
  --clang "$CLANG" --opt "$OPT" --enzyme "$plugin" \
  --define epinow2_nb2=rk_epinow2_nb2_status_raw \
  --define epinow2_nb2_logdensity=rk_epinow2_nb2_density_raw \
  --define epinow2_nb2_gradient=rk_epinow2_nb2_gradient_raw
echo "runtime_activity_mentions=$(grep -c enzyme_runtime_activity "$out/export/translation-unit.ii" || true)"
sha256sum "$out/export/primal.ll" "$out/export/enzyme.ll" "$out/export/optimized.ll"
bash "$domain/check_sanitizer.sh" "$out"
echo "== stage B: native LLVM R comparison"
/usr/lib/llvm-21/bin/clang++ -O2 -fPIC -c "$out/export/optimized.ll" -o "$out/kernel.o"
cp "$domain/adapter.c" "$domain/bridge.c" "$domain/model_api.h" "$domain/math_runtime.c" "$out/"
( cd "$out"; PKG_CFLAGS=-std=gnu17 PKG_LIBS=-lm R CMD SHLIB kernel.o adapter.c bridge.c math_runtime.c -o rkcranbridge.so )
nm -u "$out/rkcranbridge.so" > "$out/undefined-symbols.txt"
Rscript "$domain/check_compiled.R" "$out"
cp "$out/comparison.json" "$out/comparison-native.json" 2>/dev/null || true
echo "== stage C: bounded portable C"
( ulimit -v 8000000; timeout 300 "$out/tool/llvm-cbe" "$out/export/optimized.ll" -o "$c/kernel.c" ) 2> "$c/cbe.log"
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
echo "STAGES_DONE"
