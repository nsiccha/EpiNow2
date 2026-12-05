#!/usr/bin/env bash
# Assemble the static page: index.html, page.mjs and model.mjs from this
# folder, the wasm32 module built by ../evidence/wasm/build_w32.sh from the
# staged emission, the inputs written by prepare_inputs.R, and model.json
# (the input schema and the trajectory ports in the ABI header's order, which
# is the order of the harness's run_trajectory).
# Usage: build_page.sh STAGED_DIR WASM_MODULE INPUTS_JSON SITE_DIR
set -euo pipefail
S=$1 WASM=$2 INPUTS=$3 SITE=$4
HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$SITE"
cp "$HERE/index.html" "$HERE/page.mjs" "$HERE/model.mjs" "$SITE/"
cp "$WASM" "$SITE/epinow2.wasm"
cp "$INPUTS" "$SITE/inputs.json"
python3 - "$S/schema.json" "$S/generated/rk_model_abi.h" "$SITE" <<'EOF'
import hashlib, json, re, sys
schema_path, abi_path, site = sys.argv[1:]
schema = json.load(open(schema_path))
ports = re.findall(r"\nuint32_t epinow2_(\w+)\(", open(abi_path).read())
assert sorted(ports) == sorted(schema["trajectories"]), (ports, schema["trajectories"])
wasm = open(f"{site}/epinow2.wasm", "rb").read()
json.dump({"schema": schema["inputs"], "ports": ports,
           "wasm_sha256": hashlib.sha256(wasm).hexdigest(), "wasm_bytes": len(wasm)},
          open(f"{site}/model.json", "w"))
print(len(schema["inputs"]), "inputs;", "ports", " ".join(ports))
EOF
