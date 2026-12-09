#!/usr/bin/env bash
# Time the installed package's compiled density against cached native Stan
# and the earlier generated kernel (benchmark.R): REPEATS interleaved runs of
# five rounds each, then exact allocation counts. No fits, chains or Stan
# compilation; the bridge is the only thing compiled.
#
# Usage, from the worktree root: run_timing.sh OUT_DIR [REPEATS]
set -euo pipefail
OUT=$1
REPEATS=${2:-3}
source "$(pwd)/inst/dev/rk/evidence/rkppl/timing/paths.sh"
test ! -e "$OUT"
mkdir -p "$OUT"
record_inputs
BRIDGE=$(build_bridge "$OUT/bridge")
for r in $(seq 1 "$REPEATS"); do
  echo "== repeat $r, loadavg $(cat /proc/loadavg)"
  mkdir -p "$OUT/r$r"
  benchmark time "$OUT/r$r"
done
echo "== allocation counts (separate process, LD_PRELOAD counter)"
LD_PRELOAD="$COUNTER" benchmark alloc "$OUT"
echo "loadavg at end: $(cat /proc/loadavg)"
echo RETIME_DONE
