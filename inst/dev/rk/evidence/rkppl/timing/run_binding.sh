#!/usr/bin/env bash
# Attribute the per-call cost of the package's R binding (benchmark.R
# binding): REPEATS interleaved runs of five rounds each, into
# OUT_DIR/binding. No fits, chains or Stan compilation.
#
# Usage, from the worktree root: run_binding.sh OUT_DIR [REPEATS]
set -euo pipefail
OUT=$1/binding
REPEATS=${2:-3}
source "$(pwd)/inst/dev/rk/evidence/rkppl/timing/paths.sh"
test ! -e "$OUT"
mkdir -p "$OUT"
record_inputs
BRIDGE=$(build_bridge "$OUT/bridge")
for r in $(seq 1 "$REPEATS"); do
  echo "== repeat $r, loadavg $(cat /proc/loadavg)"
  mkdir -p "$OUT/r$r"
  benchmark binding "$OUT/r$r"
done
echo "loadavg at end: $(cat /proc/loadavg)"
echo BINDING_DONE
