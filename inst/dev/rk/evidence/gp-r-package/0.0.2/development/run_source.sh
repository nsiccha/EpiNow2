#!/usr/bin/env bash
set -uo pipefail
cd /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/gp-r-package-trajectories
python3 run_source.py > source-run.log 2>&1
status=$?
printf "\nexit_code=%s\n" "$status" >> source-run.log
exit "$status"
