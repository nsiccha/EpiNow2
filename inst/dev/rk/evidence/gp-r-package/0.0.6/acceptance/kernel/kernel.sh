#!/usr/bin/env bash
# rkgpeval 0.0.6 kernel with libEnzyme 71799732: build.sh twice at the same
# output path from the 0.0.4 emission (build-first/, then build/), compare the
# two builds file by file, then run the gate (check.sh) on build/.
# Run from the repository root under one compute token:  bash RUN/kernel.sh RUN
set -uo pipefail
run=$(cd "$1" && pwd)
emit=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk/.cache/rk/pkg-004/emit
plugin=/home/niko/scratch/kb-agent-artifacts/Enzyme/enzyme-static-71799732/LLVMEnzyme-21.so
plugin_sha256=c455823b3786d4915aff37e6a906b2c3b1034216f2245013cd934a7635b8f02b
build=inst/dev/rk/evidence/gp-r-package/0.0.4/development/build.sh
test ! -e "$run/build" && test ! -e "$run/build-first" || { echo "refusing to overwrite a build"; exit 1; }
bash "$build" "$emit" "$run/build" "$plugin" "$plugin_sha256" > "$run/build-first.log" 2>&1 \
  || { echo "first build failed"; exit 1; }
mv "$run/build" "$run/build-first"
bash "$build" "$emit" "$run/build" "$plugin" "$plugin_sha256" > "$run/build.log" 2>&1 \
  || { echo "second build failed"; exit 1; }
python3 - "$run" > "$run/determinism.log" <<'PY'
import hashlib, json, sys
from pathlib import Path
run = Path(sys.argv[1])
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
names = ["export/translation-unit.ii", "export/primal.ll", "export/enzyme.ll", "export/optimized.ll",
         "export/manifest.json", "c/kernel.c", "c/kernel-gcc.o", "c/kernel-clang.o",
         "llvm/package-llvm.so", "c/package-c-gcc.so", "c/package-c-clang.so"]
rows = {}
print("Two builds of the same emission with libEnzyme 71799732, both at", run / "build")
for name in names:
    first, second = sha(run / "build-first" / name), sha(run / "build" / name)
    rows[name] = {"first": first, "second": second, "identical": first == second}
    print(f"{name}: {'identical' if first == second else 'DIFFERENT'} {first} {second}")
(run / "determinism.json").write_text(json.dumps(rows, indent=1) + "\n")
PY
cat "$run/determinism.log"
bash "$run/check.sh" "$run" > "$run/check.log" 2>&1
status=$?
grep -E 'bit-identical|GATE' "$run/check.log"
echo "gate exit=$status"
exit $status
