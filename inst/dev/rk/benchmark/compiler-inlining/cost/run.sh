#!/usr/bin/env bash
set -uo pipefail
cd /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/inline-next/cost
python3 run.py > run.log 2>&1
status=$?
printf '\nexit_code=%s\n' "$status" >> run.log
exit "$status"
