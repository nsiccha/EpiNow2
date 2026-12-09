# Sourced by run_timing.sh and run_binding.sh, from the worktree root: the
# inputs of every timing run, and build_bridge DIR, which builds the bridge
# into DIR against the installed package and prints the library's path.
WT=$(pwd)
HERE=$WT/inst/dev/rk/evidence/rkppl/timing
CACHE=$WT/.cache/rk/rkppl-ac64db57b
LIB=$CACHE/package-check/build-20261208T220157Z/library
A=/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk
T=$A/enzyme-9b12ed29-adoption
EARLIER_BRIDGE=$A/normaliser-input/bridge/bench_bridge.so
EARLIER=$A/rk0541-shared-slot/rk541-normaliser-input-d446e665.so
INPUTS=$CACHE/compiled-inputs.json
BITS=$CACHE/package-check/developer-bits.json
REFERENCE=$T/inputs/reference-timing.json
SCHEMA=$T/inputs/schema.json
STAN=$T/stan-native/stan_native.cpp.R
COUNTER=$T/bridge/alloc_counter.so

record_inputs() {
  echo "loadavg at start: $(cat /proc/loadavg)"
  git -C "$WT" rev-parse HEAD
  sha256sum "$LIB/EpiNow2/libs/EpiNow2.so" "$EARLIER" "$EARLIER_BRIDGE" \
    "$INPUTS" "$BITS" "$REFERENCE" "$SCHEMA" "$COUNTER" "$HERE/bench_bridge.c" \
    "$WT/src/rk_bindings.c" "$WT/src/rk_kernel.h"
}

build_bridge() {
  mkdir -p "$1"
  cp "$HERE/bench_bridge.c" "$1/"
  (
    cd "$1"
    PKG_CPPFLAGS="-I$WT/src" \
      PKG_LIBS="-L$LIB/EpiNow2/libs -l:EpiNow2.so -Wl,-rpath,$LIB/EpiNow2/libs" \
      R CMD SHLIB -o rk_bench.so bench_bridge.c >&2
  )
  echo "$1/rk_bench.so"
}

# benchmark.R MODE OUT: one run of the benchmark with every input above.
benchmark() {
  OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 Rscript --vanilla "$HERE/benchmark.R" \
    "$1" "$2" "$LIB" "$BRIDGE" "$EARLIER_BRIDGE" "$EARLIER" "$INPUTS" "$BITS" \
    "$REFERENCE" "$SCHEMA" "$STAN"
}
