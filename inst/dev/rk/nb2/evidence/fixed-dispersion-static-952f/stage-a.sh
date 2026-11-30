#!/usr/bin/env bash
# Static-activity export with libEnzyme 952fea4f, then the AddressSanitizer harness only.
set -euo pipefail
out=$(pwd)/.cache/rk/nb2-static-952f
domain=$(pwd)/inst/dev/rk/nb2
export CLANG=/usr/lib/llvm-21/bin/clang++
export OPT=/usr/lib/llvm-21/bin/opt
plugin=/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/enzyme-static-952fea4f/LLVMEnzyme-21.so
cp "$domain/enzyme-wrapper.cpp" "$out/enzyme-wrapper.cpp"
python3 "$domain/../evidence/gp-covariance/native_export.py" \
  "$out/enzyme-wrapper.cpp" "$out/export" \
  --clang "$CLANG" --opt "$OPT" --enzyme "$plugin" \
  --define epinow2_nb2=rk_epinow2_nb2_status_raw \
  --define epinow2_nb2_logdensity=rk_epinow2_nb2_density_raw \
  --define epinow2_nb2_gradient=rk_epinow2_nb2_gradient_raw
grep -c enzyme_runtime_activity "$out/export/translation-unit.ii" || true
bash "$domain/check_sanitizer.sh" "$out"
