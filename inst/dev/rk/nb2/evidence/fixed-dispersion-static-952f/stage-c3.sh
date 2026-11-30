#!/usr/bin/env bash
# Bounded stack-usage report for the exported C (same gcc flags as R's build); no execution.
set -euo pipefail
cd "$(dirname "$0")/c"
ulimit -v 16000000
timeout 300 gcc -std=gnu17 -fpic -g -O2 -fno-omit-frame-pointer -fstack-protector-strong \
  -fstack-clash-protection -fstack-usage -c kernel.c -o stack-usage.o 2> stack-usage-build.log
sort -t$'\t' -k2,2nr kernel.su | head -15
