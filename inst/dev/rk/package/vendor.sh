#!/usr/bin/env bash
# Regenerate the compiled entries EpiNow2's package ships from the @rkppl
# model, inst/dev/rk/generated/primary.jl, at one ReactiveKernels commit.
#
# emit_cpp.jl translates both programs' entries, each bound to one reference
# group (every group of a program emits the same source:
# evidence/rkppl/compiled/variants.txt for estimate_infections' 118,
# evidence/secondary/results/variants-*.txt for estimate_secondary's 20),
# with their R bindings and Rcpp registration. export_c.sh differentiates the
# density with the static Enzyme plugin and lowers everything to portable C
# with llvm-cbe. ReactiveKernels' vendor.py then copies the C, the bindings
# and the registration byte for byte into src/, and the notices, licences and
# provenance into inst/rk/. The licences beside ReactiveKernels' own are
# LLVM-CBE's (the C it writes) and Apache-2.0 (upstream R_to_r's Newton
# iteration, which the model follows); Boost.Math's digamma carries its
# licence in the kernel's notice.
#
# Usage, from the worktree root:
#   vendor.sh RK_COMMIT ENZYME_DOGFOOD_COMMIT PLUGIN LLVM_CBE BRM_COMMIT
#     [--verify]
# PLUGIN's directory holds its build's provenance.json, which names the
# native libEnzyme commit. With --verify it compares the regeneration with
# inst/rk/provenance.json and writes nothing to the package.
set -euo pipefail
W=$(git rev-parse --show-toplevel)
E=$W/inst/dev/rk/evidence/rkppl
MIRRORS=/home/niko/.local/state/kb-agents/git-mirrors
RK=${1:?ReactiveKernels commit}
ENZYME=${2:?Enzyme.jl dogfood commit}
PLUGIN=$(realpath "${3:?LLVMEnzyme-21.so}")
CBE=$(realpath "${4:?llvm-cbe}")
BRM=${5:?BayesianRegressionModels commit}
MODE=${6:-}
RK_SHA=$(git -C "$MIRRORS/ReactiveKernels.jl.git" rev-parse "$RK^{commit}")
ENZYME_SHA=$(git -C "$MIRRORS/Enzyme.jl.git" rev-parse "$ENZYME^{commit}")
BRM_SHA=$(git -C "$MIRRORS/BayesianRegressionModels.jl.git" \
  rev-parse "$BRM^{commit}")
BOOST=$(Rscript -e 'cat(system.file("include", package = "BH"))')
cd "$W"
bash "$E/setup.sh" "$RK_SHA" "$ENZYME_SHA" "$BRM_SHA"
D=$W/.cache/rk/rkppl-${RK_SHA:0:9}-brm-${BRM_SHA:0:9}
OUT=$D/package-$(date -u +%Y%m%dT%H%M%SZ)
mkdir -p "$OUT"
python3 "$E/rkppl_points.py" "$OUT/points.jl"
julia --startup-file=no --project="$D/env" "$E/emit_cpp.jl" "$OUT" \
  "$OUT/points.jl" epinow2 od_halfnormal_matern32 -- \
  "$W/inst/dev/rk/evidence/secondary/points-stage1.jl" epinow2_secondary \
  incidence_negbin_scaled
"$E/export_c.sh" "$D/rk" "$OUT" "$PLUGIN" "$CBE" "$BOOST"
# rk_-prefixed names keep the vendored sources apart from rstantools' output.
cp "$OUT/bindings_r.c" "$OUT/rk_bindings.c"
cp "$OUT/registration.cpp" "$OUT/rk_exports.cpp"
python3 - "$OUT/provenance-input.json" "$W" "$ENZYME_SHA" "$PLUGIN" "$BRM_SHA" <<'PY'
import hashlib, json, subprocess, sys
out, root, enzyme, plugin, brm = sys.argv[1:]
model = "inst/dev/rk/generated/primary.jl"
digest = lambda p: hashlib.sha256(open(p, "rb").read()).hexdigest()
# The plugin's build writes provenance.json beside it, naming the native
# libEnzyme commit it was built from.
built = json.load(open(f"{plugin.rsplit('/', 1)[0]}/provenance.json"))
if built["plugin_sha256"] != digest(plugin):
    sys.exit("the plugin does not match the provenance.json beside it")
commit = subprocess.run(["git", "-C", root, "log", "-1", "--format=%H", "--",
                         model], capture_output=True, text=True, check=True)
json.dump({"model": {"path": model, "sha256": digest(f"{root}/{model}"),
                     "last_commit": commit.stdout.strip()},
           "programs": [
               {"name": "epinow2", "bound_to": "od_halfnormal_matern32"},
               {"name": "epinow2_secondary",
                "bound_to": "incidence_negbin_scaled"}],
           "brm_commit": brm,
           "enzyme_jl_dogfood": enzyme,
           "static_enzyme_plugin_sha256": digest(plugin),
           "static_enzyme_plugin_commit": built["native_commit"]},
          open(out, "w"), indent=2)
PY
VERIFY=()
if [ "$MODE" = --verify ]; then
  VERIFY=(--verify-against "$W/inst/rk/provenance.json")
fi
python3 "$D/rk/benchmark/cpp_export/vendor.py" "$OUT/export" "$W" \
  --package EpiNow2 --source "$OUT/rk_bindings.c" \
  --source "$OUT/rk_exports.cpp" --provenance "$OUT/provenance-input.json" \
  --licence "Apache-2.0=$W/inst/dev/rk/package/licences/Apache-2.0-LICENSE.txt" \
  --licence "LLVM-CBE=$W/inst/dev/rk/package/licences/LLVM-CBE-LICENSE.txt" \
  --root "BH=$BOOST" "${VERIFY[@]}"
echo "regenerated in $OUT"
