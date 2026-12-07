#!/usr/bin/env bash
# Resolve the environment the @rkppl model is written and checked in:
# ReactiveKernels with ReactiveKernelsPPL and ReactiveKernelsDistributionKernels
# at one RK commit, Enzyme and EnzymeCore from one commit of Enzyme's dogfood
# repair line (native reverse needs its repairs; rkppl-use §14), plus
# SpecialFunctions (besselix in the periodic GP), ADTypes (the AD backend) and
# JSON (reference points and results).
# Usage, from the worktree root: setup.sh RK_COMMIT ENZYME_DOGFOOD_COMMIT
set -euo pipefail
MIRRORS=/home/niko/.local/state/kb-agents/git-mirrors
RK_SHA=$(git -C "$MIRRORS/ReactiveKernels.jl.git" \
  rev-parse "${1:?ReactiveKernels commit}^{commit}")
ENZYME_SHA=$(git -C "$MIRRORS/Enzyme.jl.git" \
  rev-parse "${2:?Enzyme dogfood commit}^{commit}")
W=$(git rev-parse --show-toplevel)
# One environment per ReactiveKernels commit, so a newer one never
# replaces the environment an earlier result was measured in.
D=$W/.cache/rk/rkppl-${RK_SHA:0:9}
PPL=$D/rk/packages/ReactiveKernelsPPL
DK=$D/rk/packages/ReactiveKernelsDistributionKernels
mkdir -p "$D"
# One clean checkout per package at its exact commit.
checkout() {
  local mirror=$1 dir=$2 sha=$3
  if [ ! -e "$dir" ]; then
    git clone -q --no-checkout "$mirror" "$dir"
    git -C "$dir" checkout -q --detach "$sha"
  fi
  test "$(git -C "$dir" rev-parse HEAD)" = "$sha"
  test -z "$(git -C "$dir" status --porcelain)"
}
checkout "$MIRRORS/ReactiveKernels.jl.git" "$D/rk" "$RK_SHA"
checkout "$MIRRORS/Enzyme.jl.git" "$D/enzyme" "$ENZYME_SHA"
grep -E '^version' "$D/rk/Project.toml" "$PPL/Project.toml" \
  "$D/enzyme/Project.toml"
source /home/niko/github/nsiccha/Claude/lib-resolve.sh
export RESOLVE_ACCEPTANCE=1
test -e "$D/env/Project.toml" ||
  consumer_env_init "$D/env" "$D/rk" "$PPL" "$DK"
python3 - "$D/env/Project.toml" <<'PY'
import sys
from pathlib import Path
p = Path(sys.argv[1])
s = p.read_text()
for line in ('SpecialFunctions = "276daf66-3868-5448-9aa4-cd146d93841b"',
             'Enzyme = "7da242da-08ed-463a-9acd-ee780be4f1d9"',
             'JSON = "682c06a0-de6a-54ab-a142-c8b1cf79cde6"',
             'ADTypes = "47edcb42-4c32-4615-8424-f2b9edc5f35b"'):
    if line.split(' =')[0] + ' =' not in s:
        s = s.replace('[deps]\n', '[deps]\n' + line + '\n')
p.write_text(s)
PY
resolve_script "$D/env" ReactiveKernels "$D/rk" \
  "ReactiveKernels=$D/rk=$RK_SHA" "ReactiveKernelsPPL=$PPL=$RK_SHA" \
  "ReactiveKernelsDistributionKernels=$DK=$RK_SHA" \
  "Enzyme=$D/enzyme=$ENZYME_SHA" > "$D/resolve.jl"
julia --startup-file=no --project="$D/env" "$D/resolve.jl"
julia --startup-file=no --project="$D/env" -e '
using ReactiveKernels, ReactiveKernelsPPL, ReactiveKernelsDistributionKernels,
    SpecialFunctions, Enzyme
for m in (ReactiveKernels, ReactiveKernelsPPL,
        ReactiveKernelsDistributionKernels, SpecialFunctions, Enzyme)
    println(m, "=", pkgversion(m))
end
Enzyme.require_dogfood_repairs(:const_slot_reloads;
    requester = "EpiNow2 @rkppl check")
println(Enzyme.dogfood_libenzyme())'
