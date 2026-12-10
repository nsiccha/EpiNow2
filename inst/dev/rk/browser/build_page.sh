#!/usr/bin/env bash
# Assemble the static browser page from committed page files and an upstream
# wasm_sources module directory built by build_fit_wasm.sh:
#   - index.html, page.mjs, fit_worker.mjs from this folder;
#   - epinow2.wasm, bindings.mjs, inputs.mjs, meta.mjs, resumable_driver.mjs,
#     layout.mjs and build.json from MODULE_DIR;
#   - inputs.json from prepare_inputs.R (and optional stan_ref.json for the
#     posterior comparison overlay);
#   - model.json carrying build.json's provenance and fit settings (evidence-
#     ended warm-up and sampling through PreWarmupHMC + RKM runResumable, no
#     preset warm-up length).
#
# Usage: build_page.sh MODULE_DIR INPUTS_JSON SITE_DIR [STAN_REF_JSON]
set -euo pipefail
MOD=$1 INPUTS=$2 SITE=$3 STAN_REF=${4:-}
HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$SITE"
cp "$HERE/index.html" "$HERE/page.mjs" "$HERE/fit_worker.mjs" "$SITE/"
for f in epinow2.wasm bindings.mjs inputs.mjs meta.mjs resumable_driver.mjs layout.mjs build.json; do
  cp "$MOD/$f" "$SITE/$f"
done
cp "$INPUTS" "$SITE/inputs.json"
if [ -n "$STAN_REF" ]; then
  cp "$STAN_REF" "$SITE/stan_ref.json"
else
  rm -f "$SITE/stan_ref.json"
fi
python3 - "$SITE" "$STAN_REF" <<'EOF'
import hashlib, json, pathlib, sys
site = pathlib.Path(sys.argv[1])
has_stan_ref = bool(sys.argv[2])
wasm = (site / "epinow2.wasm").read_bytes()
build = json.loads((site / "build.json").read_text())
sha = hashlib.sha256(wasm).hexdigest()
assert build["wasm_sha256"] == sha, f"build.json wasm_sha256 {build['wasm_sha256']} != {sha}"
fit = {
    "enabled": True,
    "module": "epinow2.wasm",
    "bindings": "bindings.mjs",
    "driver": "resumable_driver.mjs",
    "inputs": "inputs.mjs",
    "meta": "meta.mjs",
    "layout": "layout.mjs",
}
model = {
    "build": build,
    "wasm_sha256": sha,
    "wasm_bytes": len(wasm),
    "hasStanRef": has_stan_ref,
    "fit": fit,
}
(site / "model.json").write_text(json.dumps(model, indent=1) + "\n")
print(f"assembled {site}: epinow2.wasm ({len(wasm)} B), entries={build['entries']}, stan_ref={has_stan_ref}")
EOF
