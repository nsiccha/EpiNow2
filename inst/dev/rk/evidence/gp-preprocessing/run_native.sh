#!/usr/bin/env bash
set -euo pipefail
cd /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/epinow2-gp-preprocessing
exec timeout --kill-after=20s 600 julia --project=/home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/combined-next/env --startup-file=no --compiled-modules=no --compile=min -O0 check_native.jl
