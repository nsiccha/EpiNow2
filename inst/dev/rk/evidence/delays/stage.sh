#!/usr/bin/env bash
# One stage of the delay increment, end to end: native Julia check against the
# previous model, C++ emission, static Enzyme wrapper, native LLVM and portable
# C builds, references, and compiled checks. Run under a compute token from the
# repository root:
#
#   bash inst/dev/rk/evidence/delays/stage.sh STAGE OUTPUT_DIRECTORY
#
# STAGE is stage1 to stage4, parametric1 to parametric4, population1,
# backcalc1, combined1, gpprior1, rtprior1, matern1, combined2, merge1 (the
# combined stage after stable depletion), periodic1 or periodic2; the reference
# points of every stage up to STAGE are checked, and
# the previous stage's accepted points are the regression. The parametric,
# population and back-calculation stages use ReactiveKernels 0.1.469 and
# libEnzyme 71799732, and start from the model with the GP coefficients formed
# once (../gp-coefficients/). The population and back-calculation stages also
# check the native WANT cuts (R_adj, infections, the growth rate r and gen_R)
# against the oracle (check_cuts.jl). Emission, wrapper and build reuse
# ../observation-params/.
set -uo pipefail
stage=$1
out=$(mkdir -p "$2" && cd "$2" && pwd)
here=inst/dev/rk/evidence/delays
observation=inst/dev/rk/evidence/observation-params
env=.cache/rk/nb2-b20a/env # ReactiveKernels b20a54ee, RKDK 0.1.20, Julia 1.10
compiled_extra=()
case $stage in
  stage1) stages="stage1"
    previous=4137bc5fb3b7576318fd7b0042ca837f194a6b6d # last commit of model cdb0adb9
    earlier=() ;;
  stage2) stages="stage1 stage2"
    previous=18931e909db0b918b97e94c82044e02538916bf4 # stage 1 model 21627ba8
    earlier=(stage1) ;;
  stage3) stages="stage1 stage2 stage3"
    previous=cbc90c467dd10639f84ba06114ddeadcdeced282 # stage 2 model 21dbebc1
    earlier=(stage2) ;;
  stage4) stages="stage1 stage2 stage3 stage4"
    previous=713a75a843a408577efd192e9cd03b228146b224 # stage 3 model d7264202
    earlier=(stage3) ;;
  parametric1) stages="stage1 stage2 stage3 stage4 parametric1"
    previous=f02c64893ddf1b906f7171c467b09a1b2a1a09d6 # GP coefficients model f5736673
    earlier=(stage4)
    # The stage-4 points' saved outputs for that model.
    saved_stage4=inst/dev/rk/evidence/gp-coefficients/llvm-results.json ;;
  parametric2) stages="stage1 stage2 stage3 stage4 parametric1 parametric2"
    previous=75a6fc1d5dd6e9d5feffc9fedd43cd002e87a64d # parametric stage 1 model 0bf55532
    earlier=(parametric1) ;; # its points include the stage-4 points
  parametric3) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3"
    previous=20c99af46db2cb25e604a962819b8eeaf5c94e33 # parametric stage 2 model 97eef2f5
    earlier=(parametric2) ;; # its points include every earlier delay point
  parametric4) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4"
    previous=dc01db3cc4b3fce6eeda83eaf449cde53d72effe # parametric stage 3 model d90eb34e
    earlier=(parametric3) ;; # its points include every earlier delay point
  population1) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1"
    previous=b897c62db4a33974f173853cfd45665d7bdc83d6 # parametric stage 4 model d90eb34e
    earlier=(parametric4) ;; # its points include every earlier delay point
  backcalc1) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1 backcalc1"
    previous=60fa919fd7894b520c6304921c2b9a131032e7fc # population stage 1 model 97b51ecc
    earlier=(population1) ;; # its points include every earlier point
  combined1) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1 backcalc1 combined1"
    previous=3669744a20748837b8a7952c2c6065986d1c6de1 # back-calculation model 0548e5f4
    earlier=(backcalc1) ;; # its points include every earlier point
  gpprior1) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1 backcalc1 combined1 gpprior1"
    previous=284ef909d9ea9c1b1a4a5ddb5005673577a9cce6 # combined-stage model 0548e5f4
    earlier=(combined1) ;; # its points include every earlier point
  rtprior1) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1 backcalc1 combined1 gpprior1 rtprior1"
    previous=c9c4483e1918e2695f6d8ccc1af6263b606499da # GP prior stage 1 model a566f79c
    earlier=(gpprior1) # its points include every earlier point
    # The R0 lognormal is now evaluated on R[1], as upstream's is, rather than
    # on log R[1]; log(exp(log R[1])) can differ from log R[1] by one ulp.
    native_tolerance=--tolerance=1e-15 ;;
  matern1) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1 backcalc1 combined1 gpprior1 rtprior1 matern1"
    previous=a40e58382cc5e6086b184a9e836abeb68f9c8e5d # R0 prior stage model 76668dd2
    earlier=(rtprior1) ;; # its points include every earlier point
  combined2) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1 backcalc1 combined1 gpprior1 rtprior1 matern1 combined2"
    previous=78609e9e4c0c48a7a21ab54d75ff4d685c6a0f63 # Matérn stage model 0b4575cb
    earlier=(matern1) ;; # its points include every earlier point
  merge1) stages="stage1 stage2 stage3 stage4 parametric1 parametric2 parametric3 parametric4 population1 backcalc1 combined1 gpprior1 rtprior1 matern1 combined2"
    previous=d45b33df0d65d1cabbaf612765be70d03d27fad5 # second combined stage, before the merge
    earlier=(combined2) # its points include every earlier point
    # Main's -expm1(-a) for 1 - exp(-a) moves the compiled gradients of the
    # configurations with depletion (by up to 1.3e-11, scaled); every other
    # configuration stays bit-identical and keeps the 1e-12 bound.
    compiled_extra=(--depletion-gradient-tolerance 1e-10) ;;
  periodic1) stages="periodic1"
    previous=2e7680ef1b939e68dbbcbe04cfdc708994c2618d
    earlier=(merge1) ;;
  periodic2) stages="periodic1 periodic2"
    previous=bf43f7047aa268d1ad6e4d0f431960b265c3a934
    earlier=(merge1 periodic1) ;;
  *) echo "unknown stage $stage"; exit 64 ;;
esac
case $stage in
  parametric*|population*|backcalc*|combined*|gpprior*|rtprior*|matern*|\
  merge*|periodic*)
    env=.cache/rk/rk0469/env # ReactiveKernels 06c4172c (0.1.469), RKDK 0.1.23, Julia 1.10
    export ENZYME_PLUGIN=/home/niko/scratch/kb-agent-artifacts/Enzyme/enzyme-static-71799732/LLVMEnzyme-21.so
    echo "c455823b3786d4915aff37e6a906b2c3b1034216f2245013cd934a7635b8f02b  $ENZYME_PLUGIN" \
      | sha256sum -c - ;;
esac
case $stage in
  periodic*) env=.cache/rk/periodic/env ;;
esac
set -e
echo "== emission"
rm -rf "$out/emit"
julia --startup-file=no --project="$env" "$observation/emit.jl" "$out/emit"
python3 "$observation/make_wrapper.py" "$out/emit/schema.json" observation.cpp \
  epinow2_observation "$out/emit/enzyme-wrapper.cpp"
echo "== native Julia against the previous accepted model"
python3 "$observation/julia_inputs.py" .cache/rk/combined-404f/inputs/schema.json \
  inst/dev/rk/evidence/combined-nb2-gp/reference.json "$out/combined_points.jl"
python3 "$observation/julia_inputs.py" "$observation/stage3/schema.json" \
  "$observation/stage3/reference.json" "$out/observation_points.jl"
earlier_points=()
regressions=()
for e in "${earlier[@]}"; do
  python3 "$observation/julia_inputs.py" "$here/$e/schema.json" "$here/$e/reference.json" \
    "$out/delay_${e}_points.jl"
  earlier_points+=("$out/delay_${e}_points.jl")
  saved="$here/$e/llvm-results.json"
  [ "$e" = stage4 ] && [ -n "${saved_stage4:-}" ] && saved=$saved_stage4
  regressions+=(--regression "$here/$e/reference.json" "$saved")
done
# shellcheck disable=SC2086
julia --startup-file=no --project="$env" "$here/check_native.jl" ${native_tolerance:-} "$previous" \
  "$out/combined_points.jl" "$out/observation_points.jl" "${earlier_points[@]}" \
  | tee "$out/native-check.log"
echo "== builds"
build_status=0
bash "$observation/build.sh" "$out" > "$out/build.log" 2>&1 || build_status=$?
grep -v -E '^[0-9a-f]{64} ' "$out/build.log" | tail -20
echo "build_status=$build_status"
echo "== references ($stages)"
mkdir -p "$out/reference"
# shellcheck disable=SC2086
Rscript "$here/make_reference.R" .cache/rk/reference-model.rds "$out/reference" $stages \
  > "$out/reference/reference.log" 2>&1
grep -E 'spread|Evaluated' "$out/reference/reference.log"
case $stage in
  periodic*)
    echo "== scalar Stan Bessel diagnostic"
    bash "$here/periodic-bessel/build.sh" "$out/bessel"
    Rscript "$here/periodic-bessel/check.R" "$out/bessel/stan-bessel.so" \
      "$out/reference/reference.json" "$out/bessel/attribution.json"
    python3 "$here/periodic-bessel/check.py" "$out/bessel/attribution.json" \
      "$out/bessel/high-precision.json" ;;
esac
case $stage in
  population*|backcalc*|combined*|gpprior*|rtprior*|matern*|merge*|periodic*)
    echo "== native WANT cuts against the oracle"
    : > "$out/cuts-check.log"
    # Each set of cuts at the points that record all of them.
    cut_sets=("R_adj infections" "r infections" "gen_R")
    [[ $stage == periodic1 ]] && cut_sets=("gp_spectral gp_noise")
    [[ $stage == periodic2 ]] && cut_sets+=("gp_spectral gp_noise")
    for cuts in "${cut_sets[@]}"; do
      fields=()
      for cut in $cuts; do fields+=("oracle_$cut"); done
      tag=${cuts// /_}
      python3 "$observation/julia_inputs.py" "$out/emit/schema.json" \
        "$out/reference/reference.json" "$out/cut_points_$tag.jl" "${fields[@]}"
      # shellcheck disable=SC2086
      julia --startup-file=no --project="$env" "$here/check_cuts.jl" \
        "$out/cut_points_$tag.jl" $cuts | tee -a "$out/cuts-check.log"
    done ;;
esac
echo "== compiled checks"
check() {
  python3 "$here/check_compiled.py" --library "$1" --reference "$out/reference/reference.json" \
    --schema "$out/emit/schema.json" --output "$2" \
    --regression inst/dev/rk/evidence/combined-nb2-gp/reference.json \
      inst/dev/rk/evidence/combined-nb2-gp/llvm-results.json \
    --regression "$observation/stage3/reference.json" \
      "$observation/stage3-enzyme-6290f193/llvm-results.json" "${regressions[@]}" \
    ${compiled_extra[@]+"${compiled_extra[@]}"}
}
check "$out/llvm/observation-llvm.so" "$out/llvm-results.json"
for library in "$out"/c/observation-c-*.so; do
  [ -e "$library" ] || { echo "portable C: no library built"; continue; }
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
echo "STAGE_DONE build_status=$build_status"
