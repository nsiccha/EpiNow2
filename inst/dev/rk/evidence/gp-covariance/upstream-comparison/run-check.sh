#!/usr/bin/env bash
set -euo pipefail
status=0
Rscript --vanilla run.R . /home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/reference-model.rds > run.log 2>&1 || status=$?
cat run.log
exit "$status"
