#!/usr/bin/env bash
# One token; inputs are prepared by prepare.R on a host with R installed.
# Run from the repository root with INPUT_ARCHIVE OUTPUT_DIRECTORY.
set -euo pipefail
archive=$1
out=$(mkdir -p "$2" && cd "$2" && pwd)
here=$PWD/inst/dev/rk/evidence/delays/periodic-bessel-fixed
reference=$PWD/inst/dev/rk/evidence/delays/periodic2/reference.json
mkdir -p "$out/input" "$out/original" "$out/fixed"
tar -xzf "$archive" -C "$out/input"
input=$out/input
fixed=$input/fixed/log_modified_bessel_first_kind.hpp
expected=e1112121cebedea39b3c79c5d0b0d2e3636037ccce7130fc6c40058c404f9f35
echo "$expected  $fixed" | sha256sum -c -
export LD_LIBRARY_PATH=$input/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
includes=(-I "$input" -isystem "$input/StanHeaders"
  -isystem "$input/StanHeaders/src" -isystem "$input/RcppEigen"
  -isystem "$input/BH" -isystem "$input/RcppParallel")
g++ --version > "$out/compiler.txt"
for variant in original fixed; do
  selected=$input/StanHeaders/stan/math/prim/fun
  [ "$variant" != fixed ] || selected=$input/fixed
  /usr/bin/time -v -o "$out/$variant/build.time" \
    g++ -std=c++17 -O2 -pthread -DTBB_INTERFACE_NEW \
    "${includes[@]}" \
    -include "$selected/log_modified_bessel_first_kind.hpp" \
    "$here/native.cpp" -L "$input/lib" -ltbb \
    -o "$out/$variant/evaluator" > "$out/$variant/build.log" 2>&1
  python3 "$here/evaluate.py" "$out/$variant/evaluator" "$input" \
    "$reference" "$out/$variant/reference.json"
done
python3 "$here/compare.py" "$reference" \
  "$out/original/reference.json" "$out/fixed/reference.json" \
  inst/dev/rk/evidence/delays/periodic2/llvm-results.json "$out"
sha256sum "$fixed" "$input/stan_model.hpp" \
  "$input/StanHeaders/stan/math/prim/fun/log_modified_bessel_first_kind.hpp" \
  "$out"/{original,fixed}/evaluator > "$out/SHA256SUMS"
echo BESSEL_MODEL_CHECK_COMPLETE
