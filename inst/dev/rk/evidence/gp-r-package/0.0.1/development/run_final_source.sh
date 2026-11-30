#!/usr/bin/env bash
set -uo pipefail
cd /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/gp-r-package
python3 run_source.py > final-source-run.log 2>&1
status=$?
printf '\nexit_code=%s\n' "$status" >> final-source-run.log
exit "$status"
