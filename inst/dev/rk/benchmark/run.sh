#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
domain=$(cd .. && pwd)
gcc -O2 -std=c17 -fPIC -shared "$domain/manual/epinow2_raw.c" "$domain/manual/epinow2_adapter.c" -lm -o manual.so
gcc -O2 -std=c17 -fPIC -shared -I"$domain/generated/density" "$domain/generated/density/epinow2_rk.c" "$domain/generated/density/epinow2_rk_adapter.c" -lm -o rkplusplus.so
PKG_LIBS=-ldl R CMD SHLIB bridge.c
export OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1 MKL_NUM_THREADS=1
Rscript --vanilla benchmark.R "$@"
