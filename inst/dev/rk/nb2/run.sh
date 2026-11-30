#!/usr/bin/env bash
set -euo pipefail
# Run from the EpiNow2 repository root. Toolchain locations are explicit inputs.
out=${1:?Usage: run.sh ARTIFACT_DIRECTORY CACHED_STAN_MODEL}
reference=${2:?A compiled full upstream Stan model is required}
: "${RK_JULIA_PROJECT:?Set the environment containing ReactiveKernels}"
: "${CLANG:?Set clang++ for the Enzyme LLVM version}"
: "${OPT:?Set opt for the Enzyme LLVM version}"
: "${ENZYME_PLUGIN:?Set the ordinary Enzyme plugin path}"
format=${RK_EXPORT_FORMAT:-c}
case "$format" in
  c)
    : "${RK_EXPORTER:?Set the generic cpp_export/export.py path}"
    : "${LLVM_CBE:?Set the patched LLVM-CBE executable path}"
    ;;
  llvm) ;;
  *) echo "RK_EXPORT_FORMAT must be c or llvm" >&2; exit 2 ;;
esac
domain=$(pwd)/inst/dev/rk/nb2
mkdir -p "$out"
out=$(cd "$out" && pwd)
Rscript "$domain/make_reference.R" "$reference" "$out"
julia --project="$RK_JULIA_PROJECT" "$domain/generate.jl" "$out"
python3 "$domain/check_native.py" "$out"
cp "$domain/enzyme-wrapper.cpp" "$out/enzyme-wrapper.cpp"
export_args=(
  "$out/enzyme-wrapper.cpp" "$out/export"
  --clang "$CLANG" --opt "$OPT" --enzyme "$ENZYME_PLUGIN"
  --define epinow2_nb2=rk_epinow2_nb2_status_raw
  --define epinow2_nb2_logdensity=rk_epinow2_nb2_density_raw
  --define epinow2_nb2_gradient=rk_epinow2_nb2_gradient_raw
)
if [ "$format" = c ]; then
  python3 "$RK_EXPORTER" "${export_args[@]}" --cbe "$LLVM_CBE"
  cp "$out/export/kernel.c" "$out/kernel.c"
  kernel=kernel.c
else
  python3 "$domain/../evidence/gp-covariance/native_export.py" \
    "${export_args[@]}"
  "$CLANG" -O2 -fPIC -c "$out/export/optimized.ll" -o "$out/kernel.o"
  kernel=kernel.o
fi
cp "$domain/adapter.c" "$domain/bridge.c" "$domain/model_api.h" \
  "$domain/math_runtime.c" "$out/"
(
  cd "$out"
  PKG_CFLAGS=-std=gnu17 PKG_LIBS=-lm \
    R CMD SHLIB "$kernel" adapter.c bridge.c math_runtime.c \
      -o rkcranbridge.so
)
Rscript "$domain/check_compiled.R" "$out"
bash "$domain/check_sanitizer.sh" "$out"
