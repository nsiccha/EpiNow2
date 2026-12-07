#!/usr/bin/env bash
# Take ReactiveKernels 0.1.539 (checked float-to-integer conversion without
# long double) with static Enzyme d446e665 for the prepared count-normaliser
# layout:
# 1. stage the generation (same exporter and llvm-cbe as RK 0.1.532/0.1.538);
# 2. check that no long double type (x86_fp80, fp128, ppc_fp128) is left in
#    the IR or the exported C;
# 3. gate it against the RK 0.1.532 / Enzyme 9b12ed29 generation of the same
#    layout at the 354 developer points: values, gradients and all seven
#    trajectories (epinow2_r carries the conversion).
# No package install, fit or chain. Usage, from the worktree root:
#   stage_gate.sh MODEL_COMMIT
set -euo pipefail
MODEL=${1:?model commit}
W=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk
E=$W/inst/dev/rk/evidence
D=$W/.cache/rk/package-integration/rk0539
S=$D/staged-normaliser-input
O=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/rk0539-long-double
RK_MIRROR=/home/niko/.local/state/kb-agents/git-mirrors/ReactiveKernels.jl.git
RK_SHA=d036f2098e1be917166bc70fdc8804892a602f7a
ENZ=/home/niko/scratch/kb-agent-artifacts/Enzyme-snag.static-c-custom-1a9b45fd/plugin-d446e665/LLVMEnzyme-21.so
ENZ_SHA=5ee5821efb043d421ee4bc6ab15e15d6c2b2b04ceceb16c2545cf88734be5004
CBE=$W/.cache/rk/package-integration/finish-current-v4/input/tools/llvm-cbe
CBE_SHA=7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92
BH=/home/niko/R/x86_64-pc-linux-gnu-library/4.5/BH/include
OLD=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/normaliser-input/rk532-normaliser-input-9b12ed29.so
OLD_SCHEMA=$W/.cache/rk/package-integration/rk0532/staged-normaliser-input/schema.json
REF=$W/.cache/rk/package-integration/developer-fixed.json
LIB=$O/rk539-normaliser-input-d446e665.so
cd "$W"
test ! -e "$D"; test ! -e "$O"
test -e "$OLD"; test -e "$OLD_SCHEMA"; test -e "$REF"
echo "$ENZ_SHA  $ENZ" | sha256sum -c -
echo "$CBE_SHA  $CBE" | sha256sum -c -
mkdir -p "$D" "$O"
echo "loadavg at start: $(cat /proc/loadavg)"
git -C "$W" log --oneline -1

echo "== 1. ReactiveKernels $RK_SHA and its resolved environment"
git clone -q "$RK_MIRROR" "$D/rk"
git -C "$D/rk" checkout -q "$RK_SHA"
grep -E '^version' "$D/rk/Project.toml"
source /home/niko/github/nsiccha/Claude/lib-resolve.sh
export RESOLVE_ACCEPTANCE=1
consumer_env_init "$D/env" "$D/rk" "$D/rk/packages/ReactiveKernelsDistributionKernels"
python3 - "$D/env/Project.toml" <<'PY'
import sys
from pathlib import Path
p = Path(sys.argv[1])
s = p.read_text()
if 'SpecialFunctions =' not in s:
    s = s.replace('[deps]\n', '[deps]\nSpecialFunctions = "276daf66-3868-5448-9aa4-cd146d93841b"\n')
p.write_text(s)
PY
resolve_script "$D/env" ReactiveKernels "$D/rk" "ReactiveKernels=$D/rk=$RK_SHA" \
  "ReactiveKernelsDistributionKernels=$D/rk/packages/ReactiveKernelsDistributionKernels=$RK_SHA" > "$D/resolve.jl"
julia --startup-file=no --project="$D/env" "$D/resolve.jl"
julia --startup-file=no --project="$D/env" -e 'using ReactiveKernels, ReactiveKernelsDistributionKernels, SpecialFunctions; println("RK=", pkgversion(ReactiveKernels)); println("laws=", pkgversion(ReactiveKernelsDistributionKernels)); println("SpecialFunctions=", pkgversion(SpecialFunctions))'
python3 inst/dev/rk/package/tool_inventory.py "$D/rk" "$D/tool-inventory.toml"

echo "== 2. stage model $MODEL with Enzyme d446e665"
python3 inst/dev/rk/package/regenerate.py \
  "$MODEL" "$S" \
  --env "$D/env" --tool-inventory "$D/tool-inventory.toml" \
  --enzyme "$ENZ" --enzyme-sha256 "$ENZ_SHA" \
  --cbe "$CBE" --cbe-sha256 "$CBE_SHA" \
  --isystem "$BH" \
  --stage-only
python3 -c 'import json, sys; a, b = (json.load(open(p)) for p in sys.argv[1:]); assert a == b; print("SCHEMA_IDENTICAL_TO_RK532")' "$S/schema.json" "$OLD_SCHEMA"

echo "== 3. long double left in the emission"
for f in "$S/export/primal.ll" "$S/export/optimized.ll"; do
  echo "$(basename "$f"): $(grep -cE 'x86_fp80|fp128|ppc_fp128' "$f" || true) lines with x86_fp80/fp128/ppc_fp128"
done
echo "exported C: $(grep -c 'long double' "$S/generated/rk_kernel.c" || true) lines with long double"
echo "emitted C++: $(cat "$S/emit/"*.cpp | grep -c 'long double' || true) lines with long double"
mkdir -p "$O/build"
clang -O2 -fPIC -I/usr/share/R/include -c "$E/observation-params/rmath-bridge.c" -o "$O/build/rmath-bridge.o"
clang++ -O2 -fPIC -shared "$S/export/optimized.ll" "$O/build/rmath-bridge.o" -L/usr/lib/R/lib -lR -lm -o "$LIB"

echo "== 4. gate at the 354 developer points against RK 0.1.532"
python3 "$E/rk0538-struct-tape/gate_same_layout.py" "$LIB" "$S/schema.json" "$OLD" "$OLD_SCHEMA" "$REF" "$O/gate-rk539.json"
python3 -c 'import json, sys; s = json.load(open(sys.argv[1]))["summary"]; print({k: s[k] for k in ("points", "nonzero_status", "old_status_mismatches", "old_value_identical", "old_gradient_bit_mismatches", "trajectory_calls", "trajectory_status_mismatches", "trajectory_bit_mismatches", "repeat_failures", "input_mutations", "max_value_scaled_error", "max_gradient_scaled_error")})' "$O/gate-rk539.json"
sha256sum "$LIB" "$S"/generated/*
echo "loadavg at end: $(cat /proc/loadavg)"
echo STAGE_GATE_DONE
