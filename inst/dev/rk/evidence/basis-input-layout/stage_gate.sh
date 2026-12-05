#!/usr/bin/env bash
# Stage the basis-input cut layout (no full density; trajectories take the
# prepared GP basis) with RK 0.1.532 and Enzyme 9b12ed29, build it with clang
# from optimized.ll, and gate it at the 354 developer points against the
# accepted reference and against the same RK/Enzyme generation in the earlier
# layout. Also compiles the generated bridge and Rcpp exports with R's flags.
# No package install, fit or chain. Run from the EpiNow2 worktree root.
set -euo pipefail
W=/home/niko/.local/state/kb-agents-worktrees/EpiNow2-rk
O=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/basis-input-layout
D=$W/.cache/rk/package-integration/rk0532
S=$D/staged-basis-input
OLD=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/rk0532-retime/lib/rk532-9b12ed29.so
REF=$W/.cache/rk/package-integration/developer-fixed.json
LIB=$O/rk532-basis-input-9b12ed29.so
cd "$W"
test ! -e "$S"; test ! -e "$LIB"; test -e "$OLD"
echo "loadavg at start: $(cat /proc/loadavg)"
git -C "$W" log --oneline -1
python3 inst/dev/rk/package/regenerate.py \
  39277c1cbcdd7c564b1320f6c514a359fa465394 "$S" \
  --env $D/env --tool-inventory $D/tool-inventory.toml \
  --enzyme /home/niko/scratch/kb-agent-artifacts/Enzyme-snag.fb66e8f3-epinow2-fa0c3cb0/verify-9b12ed29/LLVMEnzyme-21-9b12ed29.so \
  --enzyme-sha256 360900657d2c25db1cc295f260c37b40f8c8544d02fc06fc43d82c3efa7ef565 \
  --cbe .cache/rk/package-integration/finish-current-v4/input/tools/llvm-cbe \
  --cbe-sha256 7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92 \
  --isystem /home/niko/R/x86_64-pc-linux-gnu-library/4.5/BH/include \
  --stage-only
ls -la "$S/emit" "$S/generated"
cmp "$S/schema.json" "$W/inst/rk/schema.json" && echo SCHEMA_UNCHANGED
wc -c "$S/generated/rk_kernel.c" "$D/staged-9b12ed29/generated/rk_kernel.c"
mkdir -p "$O/build"
cd "$O/build"
clang -O2 -fPIC -I/usr/share/R/include \
  -c "$W/inst/dev/rk/evidence/observation-params/rmath-bridge.c" -o rmath-bridge.o
/usr/bin/time -v -o clang-lib.time clang++ -O2 -fPIC -shared "$S/export/optimized.ll" rmath-bridge.o \
  -L/usr/lib/R/lib -lR -lm -o "$LIB" > clang-lib.log 2>&1
echo "clang warnings: $(grep -c 'warning:' clang-lib.log || true)"
grep -E 'Elapsed|Maximum resident' clang-lib.time
RCPP=$(Rscript -e 'cat(system.file("include", package = "Rcpp"))')
gcc -std=gnu11 -O2 -Wall -fsyntax-only -I/usr/share/R/include -I"$S/generated" "$S/generated/rk_bridge.c"
g++ -std=gnu++17 -O2 -Wall -fsyntax-only -I/usr/share/R/include -I"$RCPP" "$S/generated/rk_exports.cpp"
echo BRIDGE_EXPORTS_COMPILE_OK
cd "$W"
python3 "$O/gate_basis_input.py" "$LIB" "$S/schema.json" "$OLD" "$D/staged-9b12ed29/schema.json" "$REF" "$O/gate.json"
sha256sum "$LIB"
echo "loadavg at end: $(cat /proc/loadavg)"
echo LAYOUT_GATE_DONE
