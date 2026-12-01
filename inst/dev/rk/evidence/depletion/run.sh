#!/usr/bin/env bash
# Run from the repository root with a prepared RK environment and output path.
# ENZYME_PLUGIN selects the ordinary Enzyme build, as in the other RK checks.
set -euo pipefail
rk_env=$1
out=$(mkdir -p "$2" && cd "$2" && pwd)
here=inst/dev/rk/evidence/depletion
observation=inst/dev/rk/evidence/observation-params
reference=inst/dev/rk/evidence/delays/combined1/reference.json

Rscript "$here/reference.R" "$out/reference.json"
python3 "$observation/julia_inputs.py" \
  inst/dev/rk/evidence/delays/combined1/schema.json \
  "$out/reference.json" "$out/points.jl" oracle_infections
julia --startup-file=no --project="$rk_env" \
  "$here/check_native.jl" "$out/points.jl"
julia --startup-file=no --project="$rk_env" "$observation/emit.jl" "$out/emit"
python3 "$observation/make_wrapper.py" "$out/emit/schema.json" \
  observation.cpp epinow2_observation "$out/emit/enzyme-wrapper.cpp"
bash "$observation/build.sh" "$out" > "$out/build.log" 2>&1
for library in "$out/llvm/observation-llvm.so" \
  "$out/c/observation-c-gcc.so" "$out/c/observation-c-clang.so"; do
  name=$(basename "$library" .so)
  python3 "$here/check_compiled.py" --library "$library" \
    --schema "$out/emit/schema.json" --reference "$reference" \
    --output "$out/$name.json" "$out/reference.json"
done
python3 - "$out" <<'PY'
import json
from pathlib import Path
import sys

root = Path(sys.argv[1])
for suffix in ('.json', '.small.json'):
    native = json.loads((root / ('observation-llvm' + suffix)).read_text())
    for cc in ('gcc', 'clang'):
        path = root / ('observation-c-' + cc + suffix)
        portable = json.loads(path.read_text())
        assert native['results'] == portable['results']
print('Native LLVM and both portable C builds agree exactly.')
PY
