#!/usr/bin/env bash
# Regenerate the compiled entries EpiNow2's package ships from the @brm
# declarations, inst/dev/rk/generated/brm_models.jl, at named commits.
#
# evidence/brm/emit_cpp.jl translates every program's entries, each bound to
# one reference group (one source serves every data set), with their R
# bindings and Rcpp registration. export_c.sh differentiates the
# densities with the static Enzyme plugin and lowers everything to portable C
# with llvm-cbe. ReactiveKernels' vendor.py then copies the C, the bindings
# and the registration byte for byte into src/, and the notices, licences and
# provenance into inst/rk/. The licences beside ReactiveKernels' own are
# BayesianRegressionModels' and ReactiveKernelsPPL's (the source they
# generate), LLVM-CBE's (the C it writes) and Apache-2.0 (upstream R_to_r's
# Newton iteration, which the model follows); Boost.Math's digamma carries its
# licence in the kernel's notice.
#
# Usage, from the worktree root:
#   vendor.sh RK_COMMIT ENZYME_DOGFOOD_COMMIT PLUGIN LLVM_CBE BRM_COMMIT
#     RKPPL_COMMIT STANBLOCKS_COMMIT BUILD_DIR [--verify]
# PLUGIN's directory holds its build's provenance.json, which names the
# native libEnzyme commit. BUILD_DIR receives the checkouts and the Julia
# environment; an existing one is used if it is clean at these commits. With
# --verify the script compares the regeneration with inst/rk/provenance.json
# and writes nothing to the package.
set -euo pipefail
W=$(git rev-parse --show-toplevel)
E=$W/inst/dev/rk/evidence
L=$W/inst/dev/rk/package/licences
MIRRORS=/home/niko/.local/state/kb-agents/git-mirrors
commit() { git -C "$MIRRORS/$1.git" rev-parse "$2^{commit}"; }
RK_SHA=$(commit ReactiveKernels.jl "${1:?ReactiveKernels commit}")
ENZYME_SHA=$(commit Enzyme.jl "${2:?Enzyme.jl dogfood commit}")
PLUGIN=$(realpath "${3:?LLVMEnzyme-21.so}")
CBE=$(realpath "${4:?llvm-cbe}")
BRM_SHA=$(commit BayesianRegressionModels.jl \
  "${5:?BayesianRegressionModels commit}")
PPL_SHA=$(commit ReactiveKernelsPPL.jl "${6:?ReactiveKernelsPPL commit}")
SB_SHA=$(commit StanBlocks.jl "${7:?StanBlocks commit}")
D=$(realpath -m "${8:?build directory}")
MODE=${9:-}
BOOST=$(Rscript -e 'cat(system.file("include", package = "BH"))')
cd "$W"
bash "$E/rkppl/setup.sh" "$RK_SHA" "$ENZYME_SHA" "$BRM_SHA" "$PPL_SHA" \
  "$SB_SHA" "$D"
OUT=$D/package-$(date -u +%Y%m%dT%H%M%SZ)
mkdir -p "$OUT"
python3 "$E/rkppl/rkppl_points.py" "$OUT/points.jl"
julia --startup-file=no --project="$D/env" "$E/brm/emit_cpp.jl" "$OUT" \
  "$OUT/points.jl"
"$E/rkppl/export_c.sh" "$D/rk" "$OUT" "$PLUGIN" "$CBE" "$BOOST"
# rk_-prefixed names keep the vendored sources apart from rstantools' output.
cp "$OUT/bindings_r.c" "$OUT/rk_bindings.c"
cp "$OUT/registration.cpp" "$OUT/rk_exports.cpp"
python3 - "$OUT" "$W" "$PLUGIN" "$ENZYME_SHA" "$BRM_SHA" "$PPL_SHA" \
  "$SB_SHA" <<'PY'
import hashlib, json, subprocess, sys
out, root, plugin, enzyme, brm, rkppl, stanblocks = sys.argv[1:]
digest = lambda p: hashlib.sha256(open(p, "rb").read()).hexdigest()
def source(path):
    commit = subprocess.run(["git", "-C", root, "log", "-1", "--format=%H",
                             "--", path],
                            capture_output=True, text=True, check=True)
    return {"path": path, "sha256": digest(f"{root}/{path}"),
            "last_commit": commit.stdout.strip()}
# The plugin's build writes provenance.json beside it, naming the native
# libEnzyme commit it was built from.
built = json.load(open(f"{plugin.rsplit('/', 1)[0]}/provenance.json"))
if built["plugin_sha256"] != digest(plugin):
    sys.exit("the plugin does not match the provenance.json beside it")
programs = [line.rstrip("\n").split("\t")
            for line in open(f"{out}/programs.tsv")]
json.dump({"model": source("inst/dev/rk/generated/brm_models.jl"),
           "emitter": source("inst/dev/rk/evidence/brm/emit_cpp.jl"),
           "programs": [{"name": name, "bound_to": group}
                        for name, group in programs],
           "brm_commit": brm, "rkppl_commit": rkppl,
           "stanblocks_commit": stanblocks,
           "enzyme_jl_dogfood": enzyme,
           "static_enzyme_plugin_sha256": digest(plugin),
           "static_enzyme_plugin_commit": built["native_commit"]},
          open(f"{out}/provenance-input.json", "w"), indent=2)
PY
VERIFY=()
if [ "$MODE" = --verify ]; then
  VERIFY=(--verify-against "$W/inst/rk/provenance.json")
fi
python3 "$D/rk/benchmark/cpp_export/vendor.py" "$OUT/export" "$W" \
  --package EpiNow2 --source "$OUT/rk_bindings.c" \
  --source "$OUT/rk_exports.cpp" --provenance "$OUT/provenance-input.json" \
  --licence "BayesianRegressionModels=$D/brm/LICENSE" \
  --licence "ReactiveKernelsPPL=$D/rkppl/LICENSE" \
  --licence "Apache-2.0=$L/Apache-2.0-LICENSE.txt" \
  --licence "LLVM-CBE=$L/LLVM-CBE-LICENSE.txt" \
  --root "BH=$BOOST" "${VERIFY[@]}"
echo "regenerated in $OUT"
