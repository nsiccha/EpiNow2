#!/usr/bin/env bash
set -euo pipefail
task_root=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a
task_tree=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a/rk
task_sha=$(git -C "$task_tree" rev-parse HEAD)
source /home/niko/github/nsiccha/Claude/lib-resolve.sh
export RESOLVE_ACCEPTANCE=1
consumer_env_init "$task_root/env" "$task_tree" "$task_tree/packages/ReactiveKernelsDistributionKernels"
resolve_script "$task_root/env" ReactiveKernels "$task_tree" "ReactiveKernels=$task_tree=$task_sha" "ReactiveKernelsDistributionKernels=$task_tree/packages/ReactiveKernelsDistributionKernels=$task_sha" > "$task_root/resolve.jl"
if head -c 6 "$task_root/resolve.jl" | grep -q '^error('; then cat "$task_root/resolve.jl"; exit 1; fi
echo resolve-script-ok
