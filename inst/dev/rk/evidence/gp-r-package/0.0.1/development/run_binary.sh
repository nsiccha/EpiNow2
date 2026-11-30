#!/usr/bin/env bash
set -uo pipefail
cd /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/gp-r-package
python3 run_binary.py > binary-final-run.log 2>&1
status=$?
printf '\nexit_code=%s\n' "$status" >> binary-final-run.log
exit "$status"
