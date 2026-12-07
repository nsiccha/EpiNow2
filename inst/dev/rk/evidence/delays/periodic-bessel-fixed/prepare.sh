#!/usr/bin/env bash
# Stage the exact installed headers and full-model inputs for a fleet job.
# This reads the R installation; it neither installs nor changes packages.
# Arguments: new output directory and Stan's RapidJSON include directory.
set -euo pipefail
out=$(mkdir -p "$1" && cd "$1" && pwd)
rapidjson=$2
test ! -e "$out/StanHeaders"
test -f "$rapidjson/rapidjson/encodings.h"
here=inst/dev/rk/evidence/delays/periodic-bessel-fixed
Rscript "$here/prepare.R" "$out" .cache/rk/reference-model.rds \
  inst/dev/rk/evidence/delays/periodic2/reference.json
for package in StanHeaders RcppEigen BH RcppParallel; do
  path=$(Rscript -e "cat(system.file('include', package='$package'))")
  test -n "$path"
  cp -a "$path" "$out/$package"
done
path=$(Rscript -e "cat(system.file('lib', package='RcppParallel'))")
test -n "$path"
cp -a "$path" "$out/lib"
cp -a "$rapidjson/rapidjson" "$out/rapidjson"
cp -a inst/include/epinow2.hpp inst/include/epinow2 "$out/"
mkdir -p "$out/fixed"
math=f4a13d61fe7f63cb60b4b47a074feb1295c0133d
url=https://raw.githubusercontent.com/nsiccha/math/$math
curl -sS --fail-with-body \
  "$url/stan/math/prim/fun/log_modified_bessel_first_kind.hpp" \
  -o "$out/fixed/log_modified_bessel_first_kind.hpp"
python3 - "$out" <<'PY'
import hashlib
import json
import pathlib
import sys

out = pathlib.Path(sys.argv[1])
hashes = {str(p.relative_to(out)): hashlib.sha256(p.read_bytes()).hexdigest()
          for p in sorted(out.rglob('*')) if p.is_file()}
(out / 'input-hashes.json').write_text(json.dumps(hashes, indent=2))
assert hashes['fixed/log_modified_bessel_first_kind.hpp'] == (
    'e1112121cebedea39b3c79c5d0b0d2e3636037ccce7130fc6c40058c404f9f35')
PY
tar -czf "$out.tar.gz" -C "$out" .
wc -c "$out.tar.gz"
