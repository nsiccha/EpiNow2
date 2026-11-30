#!/usr/bin/env bash
set -euo pipefail
# Run from the EpiNow2 repository root. Toolchain locations are explicit inputs.
out=${1:?Usage: run.sh ARTIFACT_DIRECTORY CACHED_STAN_MODEL}
reference=${2:?A compiled full upstream Stan model is required}
: "${RK_JULIA_PROJECT:?Set the environment containing ReactiveKernels}"
: "${RK_EXPORTER:?Set the generic cpp_export/export.py path}"
: "${CLANG:?Set clang++ for the Enzyme LLVM version}"
: "${OPT:?Set opt for the Enzyme LLVM version}"
: "${ENZYME_PLUGIN:?Set the ordinary Enzyme plugin path}"
: "${LLVM_CBE:?Set the patched LLVM-CBE executable path}"
domain=$(pwd)/inst/dev/rk/nb2
mkdir -p "$out"
out=$(cd "$out" && pwd)
Rscript "$domain/make_reference.R" "$reference" "$out"
julia --project="$RK_JULIA_PROJECT" "$domain/generate.jl" "$out"
cp "$domain/enzyme-wrapper.cpp" "$out/enzyme-wrapper.cpp"
python3 "$RK_EXPORTER" "$out/enzyme-wrapper.cpp" "$out/export" \
  --clang "$CLANG" --opt "$OPT" --enzyme "$ENZYME_PLUGIN" --cbe "$LLVM_CBE" \
  --define epinow2_nb2=rk_epinow2_nb2_status_raw \
  --define epinow2_nb2_logdensity=rk_epinow2_nb2_density_raw \
  --define epinow2_nb2_gradient=rk_epinow2_nb2_gradient_raw
cp "$domain/adapter.c" "$domain/bridge.c" "$domain/model_api.h" "$out/"
cp "$out/export/kernel.c" "$out/kernel.c"
(
  cd "$out"
  PKG_CFLAGS=-std=gnu17 PKG_LIBS=-lm \
    R CMD SHLIB kernel.c adapter.c bridge.c -o rkcranbridge.so
)
Rscript "$domain/check_compiled.R" "$out"
