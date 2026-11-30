#!/usr/bin/env bash
# Resolve the isolated b20a54ee environment, then native values and C++ emission of the current primary.jl.
set -euo pipefail
cd /home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk
out=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a
export RESOLVE_ACCEPTANCE=1 JULIA_PKG_PRECOMPILE_AUTO=0
julia --startup-file=no --project="$out/env" "$out/resolve.jl"
git -C "$out/rk" rev-parse HEAD
sha256sum inst/dev/rk/generated/primary.jl
julia --startup-file=no --project="$out/env" inst/dev/rk/nb2/generate.jl "$out"
python3 inst/dev/rk/nb2/check_native.py "$out"
sha256sum "$out/primal.cpp"
