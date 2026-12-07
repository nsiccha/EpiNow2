#!/usr/bin/env bash
# Build the staged EpiNow2 emission for wasm32 from its C++ source: the same
# commands as the staged generation (export/commands.json) with
# --target=wasm32-wasip1 against the wasi-sdk 34 sysroot, then the same
# Enzyme pass and O2 pipeline, then wasm32 code generation. No llvm-cbe step.
# Enzyme bd648461 and later declare its cache-growth realloc with wasm32's
# size_t, realloc(ptr, i32), and the build links it as it is. Enzyme up to
# d446e665 declares realloc(ptr, i64), which wasm-ld turns into traps: such a
# plugin is refused unless RK_MEASURE_REALLOC_SHIM=1, which renames its calls
# to realloc64_shim.c's rk_measure_realloc64. That shim only reproduces the
# earlier measurements (see the README); it is not part of any delivery.
# Usage: build_w32.sh STAGED_DIR ENZYME_PLUGIN SYSROOT OUT_DIR WORK_DIR CRT_SRC
#   WORK_DIR holds harness.c, rk_model_abi.h, digamma.c and the wasm32
#   openlibm (olm/w32) and compiler-rt tf builtins (crt/libtf-wasm32.a);
#   CRT_SRC is compiler-rt 21.1.8's lib/builtins.
set -euo pipefail
S=$1 ENZ=$2 SYSROOT=$3 O=$4 W=$5 CRT=$6
HERE=$(cd "$(dirname "$0")" && pwd)
BH=/home/niko/R/x86_64-pc-linux-gnu-library/4.5/BH/include
# clang 21 does not search wasi-sdk 34's per-triple libc++ layout; name the
# no-exceptions headers explicitly.
T=(--target=wasm32-wasip1 --sysroot="$SYSROOT")
CXXT=("${T[@]}" -nostdinc++ -isystem "$SYSROOT/include/wasm32-wasip1/noeh/c++/v1" -fno-exceptions)
FLAGS=(-std=c++17 -O2 -fno-vectorize -fno-slp-vectorize -fno-unroll-loops -fno-builtin-fmax -fno-builtin-fmin)
mkdir -p "$O"
clang++-21 --version | head -1
sha256sum "$ENZ"
clang++-21 "${CXXT[@]}" "${FLAGS[@]}" -isystem "$BH" -E -C "$S/emit/enzyme-wrapper.cpp" -o "$O/translation-unit.ii"
/usr/bin/time -f 'clang -emit-llvm: %e s, %M KB' clang++-21 "${CXXT[@]}" "${FLAGS[@]}" -S -emit-llvm "$O/translation-unit.ii" -o "$O/primal.ll"
grep -m1 '^target datalayout' "$O/primal.ll"
/usr/bin/time -f 'enzyme: %e s, %M KB' opt-21 -load-pass-plugin="$ENZ" -passes=preserve-nvvm,enzyme -S "$O/primal.ll" -o "$O/enzyme.ll"
/usr/bin/time -f 'O2: %e s, %M KB' opt-21 -passes='default<O2>' -S "$O/enzyme.ll" -o "$O/optimized.ll"
echo "realloc call sites: $(grep -c 'call .*@realloc(' "$O/optimized.ll" || true)"
SHIM=()
if grep -qx 'declare ptr @realloc(ptr, i64) local_unnamed_addr' "$O/optimized.ll"; then
  if [ "${RK_MEASURE_REALLOC_SHIM:-0}" != 1 ]; then
    echo "realloc declared (ptr, i64): this Enzyme predates bd648461; use bd648461 or later," >&2
    echo "or set RK_MEASURE_REALLOC_SHIM=1 to reproduce a measurement with the shim" >&2
    exit 1
  fi
  echo "realloc declared (ptr, i64): renamed to the measurement shim (RK_MEASURE_REALLOC_SHIM=1)"
  sed 's/@realloc(/@rk_measure_realloc64(/g' "$O/optimized.ll" > "$O/kernel-input.ll"
  clang-21 "${T[@]}" -O2 -c "$HERE/realloc64_shim.c" -o "$O/realloc64-shim.o"
  SHIM=("$O/realloc64-shim.o")
  REALLOC=measurement-shim
elif grep -qE '^declare [^@]*ptr @realloc\(ptr[^,]*, i32[^)]*\)' "$O/optimized.ll" \
  || ! grep -q '@realloc(' "$O/optimized.ll"; then
  echo "realloc declared with wasm32's size type, or not used: no shim"
  cp "$O/optimized.ll" "$O/kernel-input.ll"
  REALLOC=$(grep -q '@realloc(' "$O/optimized.ll" && echo size_t || echo unused)
else
  grep '^declare.*@realloc' "$O/optimized.ll"
  echo "unexpected realloc declaration" >&2
  exit 1
fi
/usr/bin/time -f 'codegen: %e s, %M KB' clang-21 "${T[@]}" -O2 -c "$O/kernel-input.ll" -o "$O/kernel-w32.o"
# 128-bit shifts and the default rounding mode, which the tf builtins need.
for f in ashlti3 lshrti3 fp_mode; do
  clang-21 --target=wasm32-unknown-unknown -O2 -I "$CRT" -c "$CRT/$f.c" -o "$O/crt-$f.o"
done
clang-21 "${T[@]}" -O2 -DRK_HARNESS_LIBC -I "$W" -c "$W/harness.c" -o "$O/harness-w32.o"
clang-21 "${T[@]}" -O2 -I "$W/inc-wasm" -I "$W/olm/w32/include" -c "$W/digamma.c" -o "$O/digamma-w32.o"
# openlibm before libc, so the maths matches the native openlibm build.
wasm-ld-21 --no-entry -z stack-size=8388608 \
  --export=run_point --export=repeat_gradient --export=run_trajectory --export=trajectory_count \
  --export=malloc --export=free \
  -o "$O/epinow2-w32.wasm" "$O/kernel-w32.o" "$O/harness-w32.o" "$O/digamma-w32.o" \
  "${SHIM[@]}" "$O"/crt-*.o \
  "$W/olm/w32/libopenlibm.a" "$W/crt/libtf-wasm32.a" "$SYSROOT/lib/wasm32-wasip1/libc.a"
ls -la "$O/epinow2-w32.wasm"
sha256sum "$O/epinow2-w32.wasm"
# What the module was built from, for ../../browser/build_page.sh.
python3 - "$S/provenance.json" "$ENZ" "$REALLOC" "$O/epinow2-w32.wasm" "$O/build.json" <<'PY'
import hashlib, json, sys
provenance, plugin, realloc, wasm, out = sys.argv[1:]
p = json.load(open(provenance))
sha = lambda f: hashlib.sha256(open(f, "rb").read()).hexdigest()
json.dump({"model_commit": p["model_commit"],
           "rk_version": p["shared_exporter"]["version"],
           "rk_commit": p["shared_exporter"]["commit"],
           "enzyme_plugin_sha256": sha(plugin), "realloc": realloc,
           "wasm_sha256": sha(wasm)}, open(out, "w"), indent=1)
PY
cat "$O/build.json"
