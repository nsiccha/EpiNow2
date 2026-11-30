#!/usr/bin/env bash
# Bisection: historical model 12bdb394 emitted by the inlining compiler b20a54ee, then only the Enzyme pass.
set -euo pipefail
cd /home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk
b=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a-old
julia --startup-file=no --project=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/nb2-b20a/env "$b/nb2/generate.jl" "$b/out"
sha256sum "$b/out/primal.cpp"
cp inst/dev/rk/nb2/enzyme-wrapper.cpp "$b/out/"
python3 inst/dev/rk/evidence/gp-covariance/native_export.py "$b/out/enzyme-wrapper.cpp" "$b/out/export"   --clang /usr/lib/llvm-21/bin/clang++ --opt /usr/lib/llvm-21/bin/opt   --enzyme /home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/enzyme-static-952fea4f/LLVMEnzyme-21.so   --define epinow2_nb2=rk_epinow2_nb2_status_raw --define epinow2_nb2_logdensity=rk_epinow2_nb2_density_raw   --define epinow2_nb2_gradient=rk_epinow2_nb2_gradient_raw
