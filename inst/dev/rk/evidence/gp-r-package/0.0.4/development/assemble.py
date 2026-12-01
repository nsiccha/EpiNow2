#!/usr/bin/env python3
"""Assemble rkgpeval 0.0.4's generated sources and provenance.

Usage: assemble.py EMIT_DIRECTORY BUILD_DIRECTORY PACKAGE_DIRECTORY

Copies, byte for byte: the portable C kernel from LLVM-CBE (src/kernel.c), the
three trajectory C++ queries (src/epinow2_*.cpp), and the provenance (the
authored model, the emitted density and basis sources, the Enzyme wrapper, the
schema, the emission record and the accepted-results receipt). It then runs
make_bridge.py and writes inst/provenance/package-inputs.json with the hashes of
every package file. Nothing is generated here except that index.
"""
import hashlib
import json
import shutil
import subprocess
import sys
from pathlib import Path

emit, build, package = (Path(p) for p in sys.argv[1:4])
here = Path(__file__).resolve().parent
evidence = here.parents[2]
provenance = package / "inst/provenance"


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


emission = dict(line.split(" ", 1) for line in (emit / "emission.txt").read_text().splitlines()
                if not line.startswith("trajectory_trial "))
model = evidence.parents[0] / "generated/primary.jl"
assert sha(model) == emission["model_sha256"], "the authored model changed since emission"
receipt = evidence / "observation-params/stage3-enzyme-6290f193/receipt.json"
shutil.copyfile(build / "c/kernel.c", package / "src/kernel.c")
for name in ("epinow2_R", "epinow2_infections", "epinow2_reports"):
    shutil.copyfile(emit / f"{name}.cpp", package / f"src/{name}.cpp")
for old in ("gp_original.cpp",):
    (provenance / old).unlink(missing_ok=True)
for name in ("gp_full.cpp", "gp_staged.cpp", "gp_basis.cpp", "enzyme-wrapper.cpp", "schema.json"):
    shutil.copyfile(emit / name, provenance / name)
shutil.copyfile(model, provenance / "primary.jl")
shutil.copyfile(receipt, provenance / "accepted-c-receipt.json")
trajectories = provenance / "trajectories"
for old in trajectories.iterdir():
    old.unlink()
shutil.copyfile(emit / "emission.txt", trajectories / "emission.txt")
subprocess.run([sys.executable, str(here / "make_bridge.py"), str(emit / "schema.json"), str(emit),
                str(package / "src/bridge.c"), str(package)], check=True)
shutil.copyfile(package / "src/trajectory_abi.h", trajectories / "trajectories.h")
export = json.loads((build / "export/manifest.json").read_text())
record = {
    "kernel_sha256": sha(package / "src/kernel.c"),
    "model_sha256": emission["model_sha256"],
    "reactivekernels_commit": emission["reactivekernels_commit"],
    "reactivekernels_version": emission["reactivekernels_version"],
    "libEnzyme_commit": "6290f193c6291f064194fa641aa2a6455230706e",
    "enzyme_plugin_sha256": "2a4a40ec604f6915e372b75ba57f66e93debb215c0c7ede74b997b1ada60d05b",
    "LLVM_CBE_binary_sha256": "7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92",
    "IR_sha256": export.get("artifacts", {}),
    "model_scope": ("Current graph, full and staged density cuts and the basis query. Gradient "
                    "acceptance: Poisson and NB2 with a fixed or estimated dispersion, the "
                    "day-of-week effect and reporting-fraction scaling, with the GP, breakpoints "
                    "and reporting delay; only q active (EpiNow2 "
                    "inst/dev/rk/evidence/observation-params/stage3-enzyme-6290f193). No fits or chains."),
    "packaging": ("kernel.c is the LLVM-CBE output of the full and staged cuts and the basis query "
                  "from one static-Enzyme module (libEnzyme 6290f193, default options); its full cut "
                  "is the accepted observation cut renamed, and its values and gradients equal the "
                  "accepted results bit for bit natively and as GCC and Clang C. Enzyme's IR text "
                  "differs between runs for one input (Enzyme snags enzyme-plugin-de-611083fc, "
                  "static-enzyme-pl-f03e0cba), so this kernel is identified by its outputs, not by "
                  "regenerating the same bytes. Trajectory C++ sources are direct WANT cuts of the "
                  "same model. Source install requires ordinary C17 and C++17."),
    "basis_have": json.loads((emit / "schema.json").read_text())["basis_have"],
    "trajectory_have": json.loads((emit / "schema.json").read_text())["trajectory_have"],
}
record["files"] = {str(p.relative_to(package)): sha(p) for p in sorted(package.rglob("*"))
                   if p.is_file() and p.name != "package-inputs.json"}
(provenance / "package-inputs.json").write_text(json.dumps(record, indent=2) + "\n")
print("assembled", package, "kernel", record["kernel_sha256"][:8], "files", len(record["files"]))
