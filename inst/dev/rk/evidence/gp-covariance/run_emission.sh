#!/usr/bin/env bash
set -euo pipefail
status=0
julia --compiled-modules=no --compile=min -O0 --startup-file=no --project=/home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/epinow2-gp-default/env-softplus emit.jl /home/niko/.local/state/kb-agents-worktrees/ReactiveKernels-cran-softplus 17e63f4878f6c8503dd06dd712770032e2671c8f emitted > emission.log 2>&1 || status=$?
cat emission.log
exit "$status"
