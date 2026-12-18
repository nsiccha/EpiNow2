#!/usr/bin/env bash
# Resolve the environment for the @rkppl or @brm models.
# The @rkppl build uses the original ReactiveKernelsPPL subdirectory.
# The @brm build needs the standalone package, EpiRenewal from the BRM
# checkout and StanBlocks. Both use Enzyme and EnzymeCore from one dogfood
# repair line (native reverse needs its repairs; rkppl-use §14), plus
# SpecialFunctions (reuse/referee.jl), AbstractFFTs
# (daily.jl), ADTypes (the AD backend), JSON (reference points and results),
# and BayesianRegressionModels, whose censored_pmf and StatisticalPreparation
# helpers give the parametric delay PMFs, GP basis and spectral weights.
# Usage, from the worktree root:
#   setup.sh RK_COMMIT ENZYME_DOGFOOD_COMMIT BRM_COMMIT \
#     [RKPPL_COMMIT STANBLOCKS_COMMIT BUILD_DIR]
set -euo pipefail
if (( $# != 3 && $# != 6 )); then
  echo "Supply three commits or five commits and a build directory" >&2
  exit 2
fi
MIRRORS=/home/niko/.local/state/kb-agents/git-mirrors
RK_SHA=$(git -C "$MIRRORS/ReactiveKernels.jl.git" \
  rev-parse "${1:?ReactiveKernels commit}^{commit}")
ENZYME_SHA=$(git -C "$MIRRORS/Enzyme.jl.git" \
  rev-parse "${2:?Enzyme dogfood commit}^{commit}")
BRM_SHA=$(git -C "$MIRRORS/BayesianRegressionModels.jl.git" \
  rev-parse "${3:?BayesianRegressionModels commit}^{commit}")
W=$(git rev-parse --show-toplevel)
D=$W/.cache/rk/rkppl-${RK_SHA:0:9}-brm-${BRM_SHA:0:9}
PPL=$D/rk/packages/ReactiveKernelsPPL
PPL_SHA=$RK_SHA
model=rkppl
root=(ReactiveKernels "$D/rk")
extra_packages=()
extra_overlays=()
if (( $# == 6 )); then
  model=brm
  root=('' '')
  mkdir -p "$6"
  D=$(realpath "$6")
  PPL=$D/rkppl
  PPL_SHA=$(git -C "$MIRRORS/ReactiveKernelsPPL.jl.git" \
    rev-parse "${4}^{commit}")
  SB_SHA=$(git -C "$MIRRORS/StanBlocks.jl.git" rev-parse "${5}^{commit}")
  EPI=$D/brm/examples/EpiRenewal
  extra_packages=("$EPI" "$D/stanblocks")
  extra_overlays=("EpiRenewal=$EPI=$BRM_SHA" "StanBlocks=$D/stanblocks=$SB_SHA")
fi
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
checkout "$MIRRORS/BayesianRegressionModels.jl.git" "$D/brm" "$BRM_SHA"
if [[ $model == brm ]]; then
  checkout "$MIRRORS/ReactiveKernelsPPL.jl.git" "$PPL" "$PPL_SHA"
  checkout "$MIRRORS/StanBlocks.jl.git" "$D/stanblocks" "$SB_SHA"
fi
grep -E '^version' "$D/rk/Project.toml" "$PPL/Project.toml" \
  "$D/enzyme/Project.toml" "$D/brm/Project.toml"
source /home/niko/github/nsiccha/Claude/lib-resolve.sh
export RESOLVE_ACCEPTANCE=1
test -e "$D/env/Project.toml" ||
  consumer_env_init "$D/env" "$D/rk" "$PPL" "$DK" "$D/brm" \
    "${extra_packages[@]}"
python3 - "$D/env/Project.toml" "$model" <<'PY'
import sys
from pathlib import Path
p = Path(sys.argv[1])
s = p.read_text()
deps = [
    'SpecialFunctions = "276daf66-3868-5448-9aa4-cd146d93841b"',
    'AbstractFFTs = "621f4979-c628-5d54-868e-fcf4e3e8185c"',
    'Enzyme = "7da242da-08ed-463a-9acd-ee780be4f1d9"',
    'JSON = "682c06a0-de6a-54ab-a142-c8b1cf79cde6"',
    'ADTypes = "47edcb42-4c32-4615-8424-f2b9edc5f35b"',
]
if sys.argv[2] == "brm":
    import tomllib

    deps.extend([
        'Distributions = "31c24e10-a181-5473-b8eb-7969acd0382f"',
        'LogDensityProblems = "6fdf6af0-433a-55f7-b3ed-c6c6e0b8df7c"',
        'StatsFuns = "4c63d2b9-4356-54db-8cca-17b64c39e42c"',
    ])
    # BRM and RK request different revisions. Select one source for each
    # package in the consumer project before resolving the complete graph.
    pins = {
        "Distributions": "7beed552589bfb593038b1055827724695c3b492",
        "SpecialFunctions": "51941d72276a8838a56c43b2cbe07df9faa1c6d4",
        "StatsFuns": "12e056b8a3c84f77bd773361f986d5dad3dcc1ab",
    }
    sources = tomllib.loads(s).get("sources", {})
    for name, rev in pins.items():
        url = f"https://github.com/nsiccha/{name}.jl.git"
        if name not in sources:
            s += f'\n[sources.{name}]\nrev = "{rev}"\nurl = "{url}"\n'
        elif sources[name] != {"rev": rev, "url": url}:
            sys.exit(f"Different {name} source in {p}. Use a fresh build dir.")
for line in deps:
    if line.split(' =')[0] + ' =' not in s:
        s = s.replace('[deps]\n', '[deps]\n' + line + '\n')
p.write_text(s)
PY
if [[ ! -e $D/env/Manifest.toml || $model == brm ]]; then
  resolve_script "$D/env" "${root[@]}" \
    "ReactiveKernels=$D/rk=$RK_SHA" "ReactiveKernelsPPL=$PPL=$PPL_SHA" \
    "ReactiveKernelsDistributionKernels=$DK=$RK_SHA" \
    "Enzyme=$D/enzyme=$ENZYME_SHA" \
    "BayesianRegressionModels=$D/brm=$BRM_SHA" \
    "${extra_overlays[@]}" > "$D/resolve.jl"
  julia --startup-file=no --project="$D/env" "$D/resolve.jl"
fi
julia --startup-file=no --project="$D/env" -e '
using ReactiveKernels, ReactiveKernelsPPL, ReactiveKernelsDistributionKernels,
    SpecialFunctions, Enzyme, BayesianRegressionModels
for m in (ReactiveKernels, ReactiveKernelsPPL,
        ReactiveKernelsDistributionKernels, SpecialFunctions, Enzyme,
        BayesianRegressionModels)
    println(m, "=", pkgversion(m))
end
Enzyme.require_dogfood_repairs(:const_slot_reloads,
    :reverse_only_array_shadows; requester = "EpiNow2 @rkppl and @brm checks")
println(Enzyme.dogfood_libenzyme())'
