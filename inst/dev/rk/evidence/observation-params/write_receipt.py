#!/usr/bin/env python3
"""Write a stage receipt from a stage.sh output directory.

Usage: write_receipt.py STAGE_OUTPUT EVIDENCE_DIRECTORY STAGE_LABEL [NOTE_JSON]

It records the hashes of every input and output the evidence does not keep
(emitted C++, IR, libraries) and the compiled-check summaries. NOTE_JSON, if
given, is a JSON object merged into the receipt (for example a blocked step).
"""
import hashlib
import json
import pathlib
import sys

out, evidence, label = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2]), sys.argv[3]
note = json.loads(sys.argv[4]) if len(sys.argv) > 4 else {}


def sha(path):
    return hashlib.sha256(pathlib.Path(path).read_bytes()).hexdigest()


opt_command = next(c for c in json.loads((out / "export/commands.json").read_text())
                   if any(a.startswith("-load-pass-plugin=") for a in c))
plugin = next(a.split("=", 1)[1] for a in opt_command if a.startswith("-load-pass-plugin="))
emission = dict(line.split(" ", 1) for line in (out / "emit/emission.txt").read_text().splitlines())
receipt = {
    "stage": label,
    "model_sha256": emission["model_sha256"],
    "reactivekernels_commit": emission["reactivekernels_commit"],
    "observation_cpp_sha256": sha(out / "emit/observation.cpp"),
    "enzyme_wrapper_sha256": sha(out / "emit/enzyme-wrapper.cpp"),
    "enzyme_plugin": plugin,
    "enzyme_plugin_sha256": sha(plugin),
    "llvm_cbe_sha256": sha("/home/niko/scratch/kb-agent-artifacts/ReactiveKernels-cran-snag.llvm-cbe-is-fpcl-9c792a3f/llvm-cbe"),
    "reference_sha256": sha(out / "reference/reference.json"),
}
for name in ("primal", "enzyme", "optimized"):
    receipt[name + "_ll_sha256"] = sha(out / "export" / (name + ".ll"))
libraries = {"native_llvm": out / "llvm/observation-llvm.so"}
libraries.update({p.stem: p for p in sorted((out / "c").glob("observation-c-*.so"))})
c_source = out / "c/kernel.c"
if c_source.exists() and c_source.stat().st_size:
    receipt["kernel_c_sha256"] = sha(c_source)
for name, library in libraries.items():
    results_file = out / ("llvm-results.json" if name == "native_llvm" else name + "-results.json")
    entry = {"library_sha256": sha(library)}
    if results_file.exists():
        results = json.loads(results_file.read_text())
        entry.update({key: results[key] for key in ("status", "points", "groups", "maxima", "regression")})
    receipt[name] = entry
receipt.update(note)
receipt.update({"fits": 0, "chains": 0})
(evidence / "receipt.json").write_text(json.dumps(receipt, indent=1) + "\n")
print(json.dumps({k: v for k, v in receipt.items() if not k.endswith("sha256")}, indent=1)[:1500])
