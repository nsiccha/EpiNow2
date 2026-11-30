#!/usr/bin/env bash
set -euo pipefail
python3 build.py > build.log 2>&1
status=0
Rscript --vanilla compare.R > run.log 2>&1 || status=$?
cat build.log run.log
exit "$status"
