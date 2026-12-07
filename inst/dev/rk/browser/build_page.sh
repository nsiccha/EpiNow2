#!/usr/bin/env bash
# Assemble the static page: index.html, page.mjs, model.mjs and
# fit_worker.mjs from this folder, the wasm32 module built by
# ../evidence/wasm/build_w32.sh from the staged emission, the inputs written
# by prepare_inputs.R, and model.json (the input schema and the trajectory
# ports in the ABI header's order, which is the order of the harness's
# run_trajectory). model.json also carries the module's build.json, which
# build_w32.sh writes beside it, so the page can say what it runs, and the
# fit's settings, switched off.
# Usage: build_page.sh STAGED_DIR WASM_MODULE INPUTS_JSON SITE_DIR
set -euo pipefail
S=$1 WASM=$2 INPUTS=$3 SITE=$4
HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$SITE"
cp "$HERE/index.html" "$HERE/page.mjs" "$HERE/model.mjs" "$HERE/fit_worker.mjs" "$SITE/"
cp "$WASM" "$SITE/epinow2.wasm"
cp "$INPUTS" "$SITE/inputs.json"
python3 - "$S/schema.json" "$S/generated/rk_model_abi.h" "$(dirname "$WASM")/build.json" "$SITE" <<'EOF'
import hashlib, json, re, sys
schema_path, abi_path, build_path, site = sys.argv[1:]
schema = json.load(open(schema_path))
ports = re.findall(r"\nuint32_t epinow2_(\w+)\(", open(abi_path).read())
assert sorted(ports) == sorted(schema["trajectories"]), (ports, schema["trajectories"])
wasm = open(f"{site}/epinow2.wasm", "rb").read()
build = json.load(open(build_path))
assert build["wasm_sha256"] == hashlib.sha256(wasm).hexdigest(), "build.json describes another module"
# The fit stays switched off until our own emitted sampler exists:
# ReactiveKernelMethods' resumable segment of transitions with its warm-up,
# the JavaScript driver around it, and the binding of EpiNow2's gradient into
# it. The plan is EpiNow2's stan_sampling_opts defaults.
fit = {"enabled": False,
       "reason": "our own sampler, emitted from ReactiveKernelMethods with its "
                 "warm-up and able to call this model's gradient, is not built yet.",
       "module": None, "driver": None,
       "plan": {"chains": 4, "warmup": 500, "kept": 500, "segment": 5,
                "maxDepth": 12, "seed": 1}}
json.dump({"schema": schema["inputs"], "ports": ports, "build": build,
           "wasm_sha256": build["wasm_sha256"], "wasm_bytes": len(wasm),
           "fit": fit},
          open(f"{site}/model.json", "w"))
print(len(schema["inputs"]), "inputs;", "ports", " ".join(ports))
EOF
