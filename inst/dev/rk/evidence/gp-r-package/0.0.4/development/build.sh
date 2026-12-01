#!/usr/bin/env bash
# Build the rkgpeval density kernel from emit_package.jl's sources: static
# Enzyme export (default options) and a native LLVM library (A), then portable
# C from the eight-patch LLVM-CBE, built with GCC and with Clang (B). Run from
# the repository root under a compute token:
#
#   bash build.sh EMIT_DIRECTORY OUTPUT_DIRECTORY [ENZYME_PLUGIN ENZYME_PLUGIN_SHA256]
#
# The plugin defaults to 0.0.4's, libEnzyme 6290f193. A plugin whose sha256
# differs from the one given is refused.
set -euo pipefail
if [ $# -ne 2 ] && [ $# -ne 4 ]; then
  echo "usage: build.sh EMIT_DIRECTORY OUTPUT_DIRECTORY [ENZYME_PLUGIN ENZYME_PLUGIN_SHA256]" >&2
  exit 64
fi
emit=$(cd "$1" && pwd)
out=$(mkdir -p "$2" && cd "$2" && pwd)
plugin=${3:-/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/enzyme-static-6290f193/LLVMEnzyme-21.so}
plugin_sha256=${4:-2a4a40ec604f6915e372b75ba57f66e93debb215c0c7ede74b997b1ada60d05b}
cbe=/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran-snag.llvm-cbe-is-fpcl-9c792a3f/llvm-cbe
llvm=/usr/lib/llvm-21/bin
rmath=inst/dev/rk/evidence/observation-params/rmath-bridge.c
echo "$plugin_sha256  $plugin" | sha256sum -c -
echo "7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92  $cbe" | sha256sum -c -
sha256sum "$emit"/*.cpp "$rmath"
echo "== A: static Enzyme export and native LLVM library"
rm -rf "$out/export" "$out/llvm" "$out/c"
( ulimit -v 16000000; timeout 900 python3 inst/dev/rk/evidence/gp-covariance/native_export.py \
    "$emit/enzyme-wrapper.cpp" "$out/export" \
    --clang "$llvm/clang++" --opt "$llvm/opt" --enzyme "$plugin" )
echo "runtime_activity_mentions=$(grep -c enzyme_runtime_activity "$out/export/translation-unit.ii" || true)"
sha256sum "$out/export/primal.ll" "$out/export/enzyme.ll" "$out/export/optimized.ll"
mkdir -p "$out/llvm" "$out/c"
timeout 60 "$llvm/clang" -O2 -fPIC -I/usr/share/R/include -c "$rmath" -o "$out/llvm/rmath-bridge.o"
( ulimit -v 16000000; timeout 600 "$llvm/clang++" -O2 -fPIC -shared "$out/export/optimized.ll" \
    "$out/llvm/rmath-bridge.o" -L/usr/lib/R/lib -lR -lm -o "$out/llvm/package-llvm.so" )
echo "== B: portable C"
( ulimit -v 8000000; timeout 600 "$cbe" "$out/export/optimized.ll" -o "$out/c/kernel.c" ) \
  2> "$out/c/cbe.log"
echo "cbe_log_lines=$(wc -l < "$out/c/cbe.log")"
sha256sum "$out/c/kernel.c"
for cc in gcc "$llvm/clang"; do
  tag=$(basename "$cc")
  ( cd "$out/c"; ulimit -v 8000000; timeout 900 "$cc" -std=gnu17 -O2 -fPIC -fstack-usage \
      -c kernel.c -o "kernel-$tag.o" ) 2> "$out/c/$tag-build.log"
  echo "$tag build warnings: $(grep -c 'warning:' "$out/c/$tag-build.log" || true)"
  timeout 60 "$cc" -std=gnu17 -O2 -fPIC -I/usr/share/R/include -c "$rmath" \
    -o "$out/c/rmath-bridge-$tag.o"
  "$cc" -shared "$out/c/kernel-$tag.o" "$out/c/rmath-bridge-$tag.o" -L/usr/lib/R/lib -lR -lm \
    -o "$out/c/package-c-$tag.so"
done
for su in "$out"/c/kernel-*.su; do
  largest=$(sort -t$'\t' -k2,2nr "$su" | head -1 | cut -f2)
  echo "$(basename "$su") largest_frame=$largest"
done
nm -D --defined-only "$out/c/package-c-gcc.so" | grep -E ' T (gp_|epinow2_)'
sha256sum "$out/llvm/package-llvm.so" "$out/c/"package-c-*.so
echo BUILD_DONE
