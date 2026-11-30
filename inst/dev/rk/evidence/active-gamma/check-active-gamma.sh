#!/usr/bin/env bash
set -euo pipefail
probe_root=$(cd "$(dirname "$0")" && pwd)
gcc -std=c17 -O2 -fPIC -shared -I/usr/share/R/include \
    "$probe_root/kernel.c" "$probe_root/active-gamma-rmath.c" \
    -L/usr/lib/R/lib -lR -lm -o "$probe_root/libgamma-rmath.so"
Rscript "$probe_root/check-active-gamma.R" "$probe_root/libgamma-rmath.so" \
    "$probe_root/parity-rmath.csv"
nm -u "$probe_root/libgamma-rmath.so"
