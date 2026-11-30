#!/usr/bin/env bash
# Combined GP, breakpoint, delay and fixed-dispersion NB2 gradients from the
# frozen shared-model GP sources (model 8277d46c, compiler cec2f758) with the
# static libEnzyme 404f3acb plugin. Reference points come from
# make_reference.R. A: native LLVM library. B: portable C from the six-patch
# LLVM-CBE, checked the same way and compared bit for bit with A.
set -euo pipefail
cd /home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk
out=$(pwd)/.cache/rk/combined-404f
ev=$(pwd)/inst/dev/rk/evidence
plugin=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/enzyme-static-404f3acb/LLVMEnzyme-21.so
cbe=/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran/llvm-cbe-six-9880f26/llvm-cbe
clang=/usr/lib/llvm-21/bin/clang
sha256sum "$plugin" "$cbe" "$out"/inputs/* "$out/reference/reference.json"
echo "== A: static Enzyme export and native LLVM library"
rm -rf "$out/export"
( ulimit -v 16000000; timeout 900 python3 "$ev/gp-covariance/native_export.py" \
    "$out/inputs/enzyme-wrapper.cpp" "$out/export" \
    --clang "$clang++" --opt /usr/lib/llvm-21/bin/opt --enzyme "$plugin" )
echo "runtime_activity_mentions=$(grep -c enzyme_runtime_activity "$out/export/translation-unit.ii" || true)"
sha256sum "$out/export/primal.ll" "$out/export/enzyme.ll" "$out/export/optimized.ll"
timeout 60 "$clang" -O2 -fPIC -I/usr/share/R/include -c "$out/inputs/rmath-bridge.c" \
  -o "$out/rmath-bridge.o"
( ulimit -v 16000000; timeout 600 "$clang++" -O2 -fPIC -shared "$out/export/optimized.ll" \
    "$out/rmath-bridge.o" -L/usr/lib/R/lib -lR -lm -o "$out/combined-llvm.so" )
timeout 900 python3 "$ev/combined-nb2-gp/check_compiled.py" --library "$out/combined-llvm.so" \
  --reference "$out/reference/reference.json" --schema "$out/inputs/schema.json" \
  --output "$out/llvm-results.json"
echo "== B: portable C"
mkdir -p "$out/c"
( ulimit -v 8000000; timeout 600 "$cbe" "$out/export/optimized.ll" -o "$out/c/kernel.c" ) \
  2> "$out/c/cbe.log"
sha256sum "$out/c/kernel.c"
( cd "$out/c"; ulimit -v 8000000; timeout 900 gcc -std=gnu17 -O2 -fPIC -fstack-usage \
    -c kernel.c -o kernel.o ) 2> "$out/c/gcc-build.log"
largest=$(sort -t$'\t' -k2,2nr "$out/c/kernel.su" | head -1 | cut -f2)
total=$(awk -F'\t' '{s+=$2} END {print s}' "$out/c/kernel.su")
echo "largest_frame=$largest total_frames=$total"
timeout 60 gcc -std=gnu17 -O2 -fPIC -I/usr/share/R/include -c "$out/inputs/rmath-bridge.c" \
  -o "$out/c/rmath-bridge.o"
gcc -shared "$out/c/kernel.o" "$out/c/rmath-bridge.o" -L/usr/lib/R/lib -lR -lm \
  -o "$out/c/combined-c.so"
timeout 900 python3 "$ev/combined-nb2-gp/check_compiled.py" --library "$out/c/combined-c.so" \
  --reference "$out/reference/reference.json" --schema "$out/inputs/schema.json" \
  --output "$out/c-results.json"
python3 - "$out/llvm-results.json" "$out/c-results.json" <<'PY'
import json, sys
a, b = (json.load(open(p)) for p in sys.argv[1:])
keys = ("value_bits", "gradient_bits", "full_bits", "staged_bits")
pairs = [(x, y) for ga, gb in zip(a["results"], b["results"])
         for x, y in zip(ga["points"], gb["points"])]
same = sum(all(x[k] == y[k] for k in keys) for x, y in pairs)
entries = sum(1 + len(x["gradient_bits"]) for x, _ in pairs)
print(f"portable C bit-identical to native LLVM at {same} of {len(pairs)} points ({entries} value and gradient entries per cut)")
assert same == len(pairs)
PY
echo STAGES_DONE
