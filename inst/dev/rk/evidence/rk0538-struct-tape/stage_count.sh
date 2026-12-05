#!/usr/bin/env bash
# Take ReactiveKernels 0.1.538 (struct-tape rule adapters) with static Enzyme
# d446e665 for the prepared count-normaliser layout, and check what it changes:
# 1. stage the generation (same exporter and llvm-cbe as RK 0.1.532), plus a
#    control built from the same emission with every rule registration removed;
# 2. gate both against the RK 0.1.532 / Enzyme 9b12ed29 generation of the same
#    layout at the 354 developer points (after a self-comparison of the old
#    library as the positive control);
# 3. count allocation calls per gradient on the four timing fixtures for the
#    old generation, the new one and the control (LD_PRELOAD counter).
# No package install, fit or chain. Usage, from the worktree root:
#   stage_count.sh MODEL_COMMIT
set -euo pipefail
MODEL=${1:?model commit}
W=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk
E=$W/inst/dev/rk/evidence
D=$W/.cache/rk/package-integration/rk0538
S=$D/staged-normaliser-input
O=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/rk0538-struct-tape
RK_MIRROR=/home/niko/.local/state/kb-agents/git-mirrors/ReactiveKernels.jl.git
RK_SHA=93191f5262a43a4117be1af735db59b1a4ef5da1
ENZ=/home/niko/scratch/kb-agent-artifacts/Enzyme-snag.static-c-custom-1a9b45fd/plugin-d446e665/LLVMEnzyme-21.so
ENZ_SHA=5ee5821efb043d421ee4bc6ab15e15d6c2b2b04ceceb16c2545cf88734be5004
CBE=$W/.cache/rk/package-integration/finish-current-v4/input/tools/llvm-cbe
CBE_SHA=7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92
BH=/home/niko/R/x86_64-pc-linux-gnu-library/4.5/BH/include
OLD=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/normaliser-input/rk532-normaliser-input-9b12ed29.so
OLD_SCHEMA=$W/.cache/rk/package-integration/rk0532/staged-normaliser-input/schema.json
REF=$W/.cache/rk/package-integration/developer-fixed.json
T=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/enzyme-9b12ed29-adoption
BR=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/normaliser-input/bridge/bench_bridge.so
LIB=$O/rk538-normaliser-input-d446e665.so
NOR=$O/rk538-norules-d446e665.so
cd "$W"
test ! -e "$D"; test ! -e "$O"
test -e "$OLD"; test -e "$OLD_SCHEMA"; test -e "$REF"; test -e "$BR"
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
echo "registrations in emission: $(cat "$S/emit/"*.cpp | grep -c '^void\* __enzyme_register_gradient_' || true)"
echo "struct-tape adapters: $(grep -c 'struct' "$S/emit/enzyme-wrapper.cpp" || true) lines mention struct"
mkdir -p "$O/build"
clang -O2 -fPIC -I/usr/share/R/include -c "$E/observation-params/rmath-bridge.c" -o "$O/build/rmath-bridge.o"
/usr/bin/time -v -o "$O/build/clang-lib.time" clang++ -O2 -fPIC -shared "$S/export/optimized.ll" \
  "$O/build/rmath-bridge.o" -L/usr/lib/R/lib -lR -lm -o "$LIB" > "$O/build/clang-lib.log" 2>&1
grep -E 'Elapsed|Maximum resident' "$O/build/clang-lib.time"

echo "== 3. control: the same emission without rule registrations"
NR=$O/norules
mkdir -p "$NR/emit" "$NR/export"
cp "$S/emit/"*.cpp "$NR/emit/"
before=$(cat "$NR/emit/"*.cpp | grep -c '^void\* __enzyme_register_gradient_' || true)
sed -i '/^void\* __enzyme_register_gradient_.*};$/d' "$NR/emit/"*.cpp
after=$(cat "$NR/emit/"*.cpp | grep -c '__enzyme_register_gradient' || true)
echo "registrations removed: $before (remaining mentions: $after)"
test "$after" = 0
CXX=/usr/lib/llvm-21/bin/clang++
FLAGS=(-std=c++17 -O2 -fno-vectorize -fno-slp-vectorize -fno-unroll-loops -fno-builtin-fmax -fno-builtin-fmin)
"$CXX" "${FLAGS[@]}" -isystem "$BH" -E -C "$NR/emit/enzyme-wrapper.cpp" -o "$NR/export/translation-unit.ii"
"$CXX" "${FLAGS[@]}" -S -emit-llvm "$NR/export/translation-unit.ii" -o "$NR/export/primal.ll"
/usr/lib/llvm-21/bin/opt -load-pass-plugin="$ENZ" -passes=preserve-nvvm,enzyme -S \
  "$NR/export/primal.ll" -o "$NR/export/enzyme.ll" 2> "$NR/export/enzyme.log"
/usr/lib/llvm-21/bin/opt -passes='default<O2>' -S "$NR/export/enzyme.ll" -o "$NR/export/optimized.ll"
clang++ -O2 -fPIC -shared "$NR/export/optimized.ll" "$O/build/rmath-bridge.o" \
  -L/usr/lib/R/lib -lR -lm -o "$NOR"

echo "== 4. gates at the 354 developer points"
python3 "$E/rk0538-struct-tape/gate_same_layout.py" "$OLD" "$OLD_SCHEMA" "$OLD" "$OLD_SCHEMA" "$REF" "$O/gate-control-self.json"
python3 "$E/rk0538-struct-tape/gate_same_layout.py" "$LIB" "$S/schema.json" "$OLD" "$OLD_SCHEMA" "$REF" "$O/gate-rk538.json"
python3 "$E/rk0538-struct-tape/gate_same_layout.py" "$NOR" "$S/schema.json" "$OLD" "$OLD_SCHEMA" "$REF" "$O/gate-norules.json"
for g in control-self rk538 norules; do
  python3 -c 'import json, sys; s = json.load(open(sys.argv[1]))["summary"]; print(sys.argv[2], {k: s[k] for k in ("points", "nonzero_status", "old_status_mismatches", "old_value_identical", "old_gradient_bit_mismatches", "trajectory_bit_mismatches", "repeat_failures", "input_mutations", "max_value_scaled_error", "max_gradient_scaled_error")})' "$O/gate-$g.json" "$g"
done

echo "== 5. allocation calls per gradient (separate process, LD_PRELOAD counter)"
LD_PRELOAD="$T/bridge/alloc_counter.so" Rscript --vanilla "$T/timing-scripts/alloc.R" "$O/alloc.json" "$BR" \
  "$T/inputs/schema.json" "$T/inputs/reference-timing.json" \
  rk532_prepared=prepared:"$OLD" rk538_prepared=prepared:"$LIB" rk538_norules=prepared:"$NOR"
python3 -c 'import json, sys; [print(r["fixture"], r["backend"], "malloc", r["malloc"], "calloc", r["calloc"], "realloc", r["realloc"], "free", r["free"]) for r in json.load(open(sys.argv[1]))["rows"]]' "$O/alloc.json"
sha256sum "$LIB" "$NOR" "$S"/generated/*
echo "loadavg at end: $(cat /proc/loadavg)"
echo STAGE_COUNT_DONE
