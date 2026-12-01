#!/usr/bin/env python3
"""Assemble rkgpeval's generated sources and provenance.

Usage: assemble.py EMIT_DIRECTORY BUILD_DIRECTORY PACKAGE_DIRECTORY [options]

Copies, byte for byte: the portable C kernel from LLVM-CBE (src/kernel.c), the
three trajectory C++ queries (src/epinow2_*.cpp), and the provenance (the
authored model, the emitted density and basis sources, the Enzyme wrapper, the
schema, the emission record and the accepted-results receipt). It then runs
make_bridge.py and writes inst/provenance/package-inputs.json with the hashes of
every package file. Nothing is generated here except that index.

The options name the authored model and the kernel's Enzyme provenance. Their
defaults are 0.0.4's: the repository's model, libEnzyme 6290f193 and its stage 3
receipt, and an export whose Enzyme IR is not reproducible byte for byte.
"""
import argparse
import hashlib
import json
import shutil
import subprocess
import sys
from pathlib import Path

here = Path(__file__).resolve().parent
evidence = here.parents[2]
parser = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
parser.add_argument("emit", type=Path)
parser.add_argument("build", type=Path)
parser.add_argument("package", type=Path)
parser.add_argument("--model", type=Path, default=evidence.parents[0] / "generated/primary.jl",
                    help="the authored model the emission was made from (its sha256 is checked)")
parser.add_argument("--libenzyme-commit", default="6290f193c6291f064194fa641aa2a6455230706e")
parser.add_argument("--enzyme-plugin-sha256",
                    default="2a4a40ec604f6915e372b75ba57f66e93debb215c0c7ede74b997b1ada60d05b",
                    help="must equal the plugin hash in the build's export manifest")
parser.add_argument("--receipt", default="observation-params/stage3-enzyme-6290f193/receipt.json",
                    help="accepted-results receipt, relative to inst/dev/rk/evidence")
parser.add_argument("--reproducible-export", action="store_true",
                    help="two exports with this plugin gave byte-identical Enzyme IR and kernel.c")
options = parser.parse_args()
emit, build, package = options.emit, options.build, options.package
provenance = package / "inst/provenance"


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


emission = dict(line.split(" ", 1) for line in (emit / "emission.txt").read_text().splitlines()
                if not line.startswith("trajectory_trial "))
model = options.model
assert sha(model) == emission["model_sha256"], "the authored model changed since emission"
receipt = (evidence / options.receipt).resolve(strict=True)
export = json.loads((build / "export/manifest.json").read_text())
assert export["enzyme_plugin_sha256"] == options.enzyme_plugin_sha256, "the build used another plugin"
enzyme = options.libenzyme_commit[:8]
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
record = {
    "kernel_sha256": sha(package / "src/kernel.c"),
    "model_sha256": emission["model_sha256"],
    "reactivekernels_commit": emission["reactivekernels_commit"],
    "reactivekernels_version": emission["reactivekernels_version"],
    "libEnzyme_commit": options.libenzyme_commit,
    "enzyme_plugin_sha256": options.enzyme_plugin_sha256,
    "LLVM_CBE_binary_sha256": "7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92",
    "IR_sha256": export.get("artifacts", {}),
    "model_scope": ("Current graph, full and staged density cuts and the basis query. Gradient "
                    "acceptance: Poisson and NB2 with a fixed or estimated dispersion, the "
                    "day-of-week effect and reporting-fraction scaling, with the GP, breakpoints "
                    "and reporting delay; only q active (EpiNow2 "
                    f"inst/dev/rk/evidence/{Path(options.receipt).parent.as_posix()}). No fits or chains."),
    "packaging": ("kernel.c is the LLVM-CBE output of the full and staged cuts and the basis query "
                  f"from one static-Enzyme module (libEnzyme {enzyme}, default options); its full cut "
                  "is the accepted observation cut renamed, and its values and gradients equal the "
                  "accepted results bit for bit natively and as GCC and Clang C. "
                  + ("Two exports of this emission with this plugin gave byte-identical Enzyme IR "
                     "and kernel.c (Enzyme snags enzyme-plugin-de-611083fc and "
                     "static-enzyme-pl-f03e0cba are repaired in it), so this kernel is identified "
                     "by its bytes as well as by its outputs. " if options.reproducible_export else
                     "Enzyme's IR text differs between runs for one input (Enzyme snags "
                     "enzyme-plugin-de-611083fc, static-enzyme-pl-f03e0cba), so this kernel is "
                     "identified by its outputs, not by regenerating the same bytes. ")
                  + "Trajectory C++ sources are direct WANT cuts of the same model. Source install "
                  "requires ordinary C17 and C++17."),
    "basis_have": json.loads((emit / "schema.json").read_text())["basis_have"],
    "trajectory_have": json.loads((emit / "schema.json").read_text())["trajectory_have"],
}
record["files"] = {str(p.relative_to(package)): sha(p) for p in sorted(package.rglob("*"))
                   if p.is_file() and p.name != "package-inputs.json"}
(provenance / "package-inputs.json").write_text(json.dumps(record, indent=2) + "\n")
print("assembled", package, "kernel", record["kernel_sha256"][:8], "files", len(record["files"]))
