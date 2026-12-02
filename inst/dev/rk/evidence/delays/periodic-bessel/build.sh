#!/usr/bin/env bash
# Build a scalar probe of the same installed headers as the cached RStan model.
set -euo pipefail
out=$1
mkdir -p "$out"
includes=()
for package in StanHeaders RcppEigen BH RcppParallel; do
  path=$(Rscript -e "cat(system.file('include', package='$package'))")
  test -n "$path"
  includes+=("-isystem" "$path")
done
g++ -std=c++17 -O2 -fPIC -shared -pthread -DTBB_INTERFACE_NEW \
  "${includes[@]}" \
  inst/dev/rk/evidence/delays/periodic-bessel/scalar.cpp \
  -o "$out/stan-bessel.so"
