#!/usr/bin/env bash
# Build one emitted stage: static Enzyme export and native LLVM library (A),
# then portable C from LLVM-CBE built with GCC and with Clang (B). The CBE is
# the eight-patch build (upstream a13fcf3 plus ReactiveKernels main 977826ec's
# patches, sha256 7066cb08), which lowers llvm.is.fpclass. The Enzyme plugin
# is libEnzyme 6290f193 (sha256 2a4a40ec) with default options; ENZYME_PLUGIN
# selects another build, such as 404f3acb (sha256 4354bd1a) for the first
# stage 1-3 evidence.
#
#   bash build.sh STAGE_DIRECTORY
#
# STAGE_DIRECTORY/emit holds observation.cpp, schema.json and
# enzyme-wrapper.cpp from emit.jl and make_wrapper.py. Every compiler step has
# explicit time and memory limits.
set -euo pipefail
stage=$(cd "$1" && pwd)
here=$(cd "$(dirname "$0")" && pwd)
plugin=${ENZYME_PLUGIN:-/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/enzyme-static-6290f193/LLVMEnzyme-21.so}
cbe=/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran-snag.llvm-cbe-is-fpcl-9c792a3f/llvm-cbe
llvm=/usr/lib/llvm-21/bin
rmath=$here/rmath-bridge.c
sha256sum "$plugin" "$cbe" "$stage"/emit/* "$rmath"
echo "7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92  $cbe" | sha256sum -c -
echo "== A: static Enzyme export and native LLVM library"
rm -rf "$stage/export" "$stage/llvm" "$stage/c"
( ulimit -v 16000000; timeout 900 python3 "$here/../gp-covariance/native_export.py" \
    "$stage/emit/enzyme-wrapper.cpp" "$stage/export" \
    --clang "$llvm/clang++" --opt "$llvm/opt" --enzyme "$plugin" )
echo "runtime_activity_mentions=$(grep -c enzyme_runtime_activity "$stage/export/translation-unit.ii" || true)"
sha256sum "$stage/export/primal.ll" "$stage/export/enzyme.ll" "$stage/export/optimized.ll"
mkdir -p "$stage/llvm" "$stage/c"
timeout 60 "$llvm/clang" -O2 -fPIC -I/usr/share/R/include -c "$rmath" -o "$stage/llvm/rmath-bridge.o"
( ulimit -v 16000000; timeout 600 "$llvm/clang++" -O2 -fPIC -shared "$stage/export/optimized.ll" \
    "$stage/llvm/rmath-bridge.o" -L/usr/lib/R/lib -lR -lm -o "$stage/llvm/observation-llvm.so" )
echo "== B: portable C"
( ulimit -v 8000000; timeout 600 "$cbe" "$stage/export/optimized.ll" -o "$stage/c/kernel.c" ) \
  2> "$stage/c/cbe.log"
echo "cbe_log_lines=$(wc -l < "$stage/c/cbe.log")"
sha256sum "$stage/c/kernel.c"
for cc in gcc "$llvm/clang"; do
  tag=$(basename "$cc")
  ( cd "$stage/c"; ulimit -v 8000000; timeout 900 "$cc" -std=gnu17 -O2 -fPIC -fstack-usage \
      -c kernel.c -o "kernel-$tag.o" ) 2> "$stage/c/$tag-build.log"
  echo "$tag build warnings: $(grep -c 'warning:' "$stage/c/$tag-build.log" || true)"
  timeout 60 "$cc" -std=gnu17 -O2 -fPIC -I/usr/share/R/include -c "$rmath" \
    -o "$stage/c/rmath-bridge-$tag.o"
  "$cc" -shared "$stage/c/kernel-$tag.o" "$stage/c/rmath-bridge-$tag.o" -L/usr/lib/R/lib -lR -lm \
    -o "$stage/c/observation-c-$tag.so"
done
for su in "$stage"/c/kernel-*.su; do
  largest=$(sort -t$'\t' -k2,2nr "$su" | head -1 | cut -f2)
  total=$(awk -F'\t' '{s+=$2} END {print s}' "$su")
  echo "$(basename "$su") largest_frame=$largest total_frames=$total"
done
sha256sum "$stage/llvm/observation-llvm.so" "$stage/c/"observation-c-*.so
echo BUILD_DONE
