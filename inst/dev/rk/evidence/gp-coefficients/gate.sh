#!/usr/bin/env bash
# Gate for a change to the shared model that only reorders floating-point
# operations (forming the GP coefficients once). Run under a compute token from
# the repository root:
#
#   bash inst/dev/rk/evidence/gp-coefficients/gate.sh OUTPUT_DIRECTORY
#
# Native Julia must agree with the previous model (09e9770a, delays stage 4)
# within 1e-13 scaled at every accepted point. The compiled cut must pass the
# delay increment's checks at the 63 stage-4 reference points (oracle, finite
# differences, Stan with the growth attribution, repeats, malformed inputs),
# agree with every saved accepted output within 1e-13 (value) and 1e-12
# (gradient) scaled, and portable C must be bit-identical to native LLVM.
# References do not depend on the model, so the committed stage-4 ones are
# reused. libEnzyme 71799732 (deterministic derivative IR).
set -euo pipefail
out=$(mkdir -p "$1" && cd "$1" && pwd)
delays=inst/dev/rk/evidence/delays
observation=inst/dev/rk/evidence/observation-params
env=.cache/rk/nb2-b20a/env
previous=09e9770ac8333a12c082c333e92f1f743c8274f1
export ENZYME_PLUGIN=/home/niko/scratch/kb-agent-artifacts/Enzyme/enzyme-static-71799732/LLVMEnzyme-21.so
echo "c455823b3786d4915aff37e6a906b2c3b1034216f2245013cd934a7635b8f02b  $ENZYME_PLUGIN" | sha256sum -c -
echo "== emission"
rm -rf "$out/emit"
julia --startup-file=no --project="$env" "$observation/emit.jl" "$out/emit"
python3 "$observation/make_wrapper.py" "$out/emit/schema.json" observation.cpp \
  epinow2_observation "$out/emit/enzyme-wrapper.cpp"
echo "== native Julia against the previous accepted model, by tolerance"
python3 "$observation/julia_inputs.py" .cache/rk/combined-404f/inputs/schema.json \
  inst/dev/rk/evidence/combined-nb2-gp/reference.json "$out/combined_points.jl"
python3 "$observation/julia_inputs.py" "$observation/stage3/schema.json" \
  "$observation/stage3/reference.json" "$out/observation_points.jl"
python3 "$observation/julia_inputs.py" "$delays/stage4/schema.json" \
  "$delays/stage4/reference.json" "$out/delay_points.jl"
julia --startup-file=no --project="$env" "$delays/check_native.jl" --tolerance=1e-13 "$previous" \
  "$out/combined_points.jl" "$out/observation_points.jl" "$out/delay_points.jl" \
  | tee "$out/native-check.log"
echo "== builds"
bash "$observation/build.sh" "$out" > "$out/build.log" 2>&1
grep -v -E '^[0-9a-f]{64} ' "$out/build.log" | tail -12
echo "== compiled checks"
check() {
  python3 "$delays/check_compiled.py" --library "$1" --reference "$delays/stage4/reference.json" \
    --schema "$out/emit/schema.json" --output "$2" \
    --regression inst/dev/rk/evidence/combined-nb2-gp/reference.json \
      inst/dev/rk/evidence/combined-nb2-gp/llvm-results.json \
    --regression "$observation/stage3/reference.json" \
      "$observation/stage3-enzyme-6290f193/llvm-results.json" \
    --regression "$delays/stage4/reference.json" "$delays/stage4/llvm-results.json"
}
check "$out/llvm/observation-llvm.so" "$out/llvm-results.json"
for library in "$out"/c/observation-c-*.so; do
  tag=$(basename "$library" .so)
  check "$library" "$out/$tag-results.json"
  python3 - "$out/llvm-results.json" "$out/$tag-results.json" <<'PY'
import json, sys
a, b = (json.load(open(p)) for p in sys.argv[1:])
pairs = [(x, y) for ga, gb in zip(a["results"], b["results"])
         for x, y in zip(ga["points"], gb["points"])]
same = sum(x["value_bits"] == y["value_bits"] and x["gradient_bits"] == y["gradient_bits"]
           for x, y in pairs)
print(f"{sys.argv[2]}: bit-identical to native LLVM at {same} of {len(pairs)} points")
assert same == len(pairs)
PY
done
echo GATE_DONE
