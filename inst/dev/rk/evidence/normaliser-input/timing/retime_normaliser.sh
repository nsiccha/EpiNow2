#!/usr/bin/env bash
# Time the prepared-normaliser layout against the basis-input layout, the
# earlier RK 0.1.532 layout and cached native Stan: three interleaved repeats
# of five rounds, then exact allocation counts. Same RK/Enzyme generation for
# all three; the bridge prepares the basis (and for the new layout the count
# normaliser) once per data set. No fits, chains or Stan compilation.
set -euo pipefail
T=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/enzyme-9b12ed29-adoption
O=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/normaliser-input
N=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/rk0532-retime/lib/rk532-9b12ed29.so
B=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/basis-input-layout/rk532-basis-input-9b12ed29.so
P=$O/rk532-normaliser-input-9b12ed29.so
BR=$O/bridge/bench_bridge.so
ACC=$T/inputs/accepted.json; SCHEMA=$T/inputs/schema.json; REFT=$T/inputs/reference-timing.json
STAN=$T/stan-native/stan_native.cpp.R
test -e "$P"; test ! -e "$O/timing"
echo "loadavg at start: $(cat /proc/loadavg)"
sha256sum "$N" "$B" "$P" "$BR" "$T/bridge/alloc_counter.so" "$ACC" "$REFT" "$SCHEMA"
for r in 1 2 3; do
  echo "== repeat $r, loadavg $(cat /proc/loadavg)"
  mkdir -p "$O/timing/r$r"
  OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 Rscript --vanilla "$O/timing-scripts/benchmark.R" "$O/timing/r$r" "$BR" \
    "$SCHEMA" "$REFT" "$STAN" \
    rk532_staged=staged:tolerance:"$N":"$ACC" basis_staged=staged:tolerance:"$B":"$ACC" \
    normaliser_prepared=prepared:tolerance:"$P":"$ACC"
done
echo "== allocation counts (separate process, LD_PRELOAD counter)"
LD_PRELOAD="$T/bridge/alloc_counter.so" Rscript --vanilla "$T/timing-scripts/alloc.R" "$O/timing/alloc.json" "$BR" \
  "$SCHEMA" "$REFT" \
  rk532_staged=staged:"$N" basis_staged=staged:"$B" normaliser_prepared=prepared:"$P"
echo "loadavg at end: $(cat /proc/loadavg)"
echo RETIME_DONE
