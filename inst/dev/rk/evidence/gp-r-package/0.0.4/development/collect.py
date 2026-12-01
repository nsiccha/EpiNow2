#!/usr/bin/env python3
"""Collect rkgpeval's runs into the evidence tree and a durable copy.

Usage: collect.py RUN_DIRECTORY EVIDENCE_DIRECTORY DURABLE_DIRECTORY [options]

RUN_DIRECTORY holds emit/, build/, check/, source-validation/ and
binary-validation/ and their logs. Logs, receipts and R CMD check's own records
go into EVIDENCE_DIRECTORY (acceptance/ and the kernel records directory,
development/kernel/ by default, as for 0.0.4); everything is copied to
DURABLE_DIRECTORY with a sha256 manifest; preservation.json lists every file the
runs wrote, with its hash and where it is kept.

With --emission-records, the emission record and schema are not copied: they
must equal, byte for byte, the files of that name in the given directory (an
earlier version's kernel records), which preservation.json then names.
"""
import argparse
import hashlib
import json
import os
import shutil
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
parser.add_argument("run", type=Path)
parser.add_argument("evidence", type=Path)
parser.add_argument("durable", type=Path)
parser.add_argument("--kernel-records", type=Path, default=Path("development/kernel"),
                    help="where, under EVIDENCE_DIRECTORY, the kernel build and check records go")
parser.add_argument("--emission-records", type=Path,
                    help="EVIDENCE_DIRECTORY-relative directory already holding this emission's records")
parser.add_argument("--gate", action="append", default=[],
                    help="a further file of RUN_DIRECTORY to keep with the kernel records (repeatable)")
options = parser.parse_args()
run, evidence, durable, records = options.run, options.evidence, options.durable, options.kernel_records
emission = ("emit/emission.txt", "emit/schema.json")
if options.emission_records:
    for name in emission:
        earlier = Path(os.path.normpath(evidence / options.emission_records / Path(name).name))
        assert (run / name).read_bytes() == earlier.read_bytes(), f"{name} differs from {earlier}"
assert not durable.exists(), f"preserve existing {durable}"
shutil.copytree(run, durable, symlinks=True)


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


kept = {}


def keep(source, target):
    target = evidence / target
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, target)
    kept[str(source.relative_to(run))] = str(target.relative_to(evidence))


for name in emission:
    if options.emission_records:
        kept[name] = f"{(options.emission_records / Path(name).name).as_posix()} (identical)"
    else:
        keep(run / name, records / Path(name).name)
for name in ("build.log", "build/c/gcc-build.log", "build/export/manifest.json",
             "build/export/enzyme.log", "build/c/cbe.log", *options.gate):
    keep(run / name, records / Path(name).name)
for tag in ("package-llvm", "package-c-gcc", "package-c-clang"):
    for result in ("full-results.json", "staged-results.json"):
        keep(run / "check" / tag / result, records / f"{tag}-{result}")
clang = (run / "build/c/clang-build.log").read_text()
(evidence / records).mkdir(parents=True, exist_ok=True)
summary = evidence / records / "clang-build-summary.txt"
classes = {}
for line in clang.splitlines():
    if "warning:" in line and "[-W" in line:
        flag = line.rsplit("[", 1)[1].rstrip("]")
        classes[flag] = classes.get(flag, 0) + 1
summary.write_text("Clang 21.1.8 build of the package kernel.c (summary of clang-build.log, "
                   f"sha256 {sha(run / 'build/c/clang-build.log')}):\n"
                   + "".join(f"{count:5d} {flag}\n" for flag, count in sorted(classes.items())))
source = run / "source-validation"
for p in sorted(source.glob("*.log")) + [source / "receipt.json"]:
    keep(p, Path("acceptance/source-validation") / p.name)
for p in ["00check.log", "00install.out", "rkgpeval-Ex.R", "rkgpeval-Ex.Rout"]:
    keep(source / "rkgpeval.Rcheck" / p, Path("acceptance/source-validation/rkgpeval.Rcheck") / p)
for p in sorted((source / "rkgpeval.Rcheck/tests").iterdir()):
    keep(p, Path("acceptance/source-validation/rkgpeval.Rcheck/tests") / p.name)
binary = run / "binary-validation"
for p in sorted(binary.iterdir()):
    if p.is_file() and not p.name.endswith(".tar.gz") and not p.name.endswith(".R"):
        keep(p, Path("acceptance/binary-validation") / p.name)
written = {str(p.relative_to(run)): sha(p) for p in sorted(run.rglob("*")) if p.is_file()}
version = next(line.split(":", 1)[1].strip() for line in
               (source / "rkgpeval.Rcheck/00_pkg_src/rkgpeval/DESCRIPTION").read_text().splitlines()
               if line.startswith("Version:"))
record = {
    "description": (f"Hashes for rkgpeval {version} generation and validation. Every file the runs "
                    "wrote is listed: kept here (path given) or only in the durable copy."),
    "durable_copy": str(durable),
    "source_archive": written[f"source-validation/rkgpeval_{version}.tar.gz"],
    "binary_archive": written[f"source-validation/rkgpeval_{version}_R_x86_64-pc-linux-gnu.tar.gz"],
    "source_built_shared_library": written["source-validation/library/rkgpeval/libs/rkgpeval.so"],
    "installed_shared_library": written["binary-validation/library/rkgpeval/libs/rkgpeval.so"],
    "kernel_c": written["build/c/kernel.c"],
    "files": {k: {"sha256": v, "in_git": kept.get(k)} for k, v in written.items()},
}
(evidence / "preservation.json").write_text(json.dumps(record, indent=1) + "\n")
manifest = "".join(f"{sha(p)}  {p.relative_to(durable)}\n" for p in sorted(durable.rglob("*")) if p.is_file())
(durable / "manifest.sha256").write_text(manifest)
print("kept", len(kept), "files in git;", len(written), "written in all; durable", durable)
