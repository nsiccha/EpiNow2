#!/usr/bin/env python3
"""Regenerate EpiNow2's portable kernels from a named model commit.

Run from the repository root, under the host's compute allocation. The Julia
environment must already resolve RK and its laws package using the supported
consumer resolver. No package installation or evaluation runs this script.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def sha(path):
    return hashlib.file_digest(Path(path).open("rb"), "sha256").hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("model_commit")
    parser.add_argument("output", type=Path, help="new retained build directory")
    parser.add_argument("--env", type=Path, required=True)
    parser.add_argument("--tool-inventory", type=Path, required=True)
    parser.add_argument("--enzyme", type=Path, required=True)
    parser.add_argument("--enzyme-sha256", required=True)
    parser.add_argument("--cbe", type=Path, required=True)
    parser.add_argument("--cbe-sha256", required=True)
    parser.add_argument("--llvm", type=Path, default=Path("/usr/lib/llvm-21/bin"))
    destination = parser.add_mutually_exclusive_group()
    destination.add_argument(
        "--verify-against", type=Path,
        help="compare with installed provenance without replacing package files")
    destination.add_argument(
        "--stage-only", action="store_true",
        help="retain generated files for acceptance without installing them")
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[4]
    here = Path(__file__).resolve().parent
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=False)
    for path, digest in ((args.enzyme, args.enzyme_sha256),
                         (args.cbe, args.cbe_sha256)):
        if sha(path) != digest:
            raise RuntimeError(f"tool hash mismatch: {path}")
    commit = subprocess.check_output(
        ["git", "rev-parse", args.model_commit + "^{commit}"],
        cwd=root, text=True).strip()
    model_path = "inst/dev/rk/generated/primary.jl"
    model = subprocess.check_output(
        ["git", "show", f"{commit}:{model_path}"], cwd=root)
    (out / "primary.jl").write_bytes(model)
    shutil.copyfile(args.tool_inventory, out / "tool-inventory.toml")
    for name in ("Project.toml", "Manifest.toml"):
        shutil.copyfile(args.env / name, out / name)
    commands = []

    def run(command, log):
        command = list(map(str, command))
        commands.append(command)
        (out / "commands.json").write_text(json.dumps(commands, indent=2) + "\n")
        with (out / log).open("w") as stream:
            subprocess.run(command, cwd=root, stdout=stream,
                           stderr=subprocess.STDOUT, check=True)
        print("completed", log, flush=True)

    # A carried executable still needs its host's shared runtime libraries.
    for name, tool in (("clang", args.llvm / "clang++"),
                       ("opt", args.llvm / "opt"), ("cbe", args.cbe)):
        run([tool, "--version"], f"{name}-version.log")

    emitted = out / "emit"
    run(["julia", "--startup-file=no", f"--project={args.env.resolve()}",
         here / "emit.jl", out / "primary.jl", emitted,
         out / "tool-inventory.toml"], "emit.log")
    run(["python3", here / "make_wrapper.py", emitted / "schema.json",
         emitted / "enzyme-wrapper.cpp"], "wrapper.log")
    export = out / "export"
    run(["python3", here.parent / "evidence/gp-covariance/native_export.py",
         emitted / "enzyme-wrapper.cpp", export,
         "--clang", args.llvm / "clang++", "--opt", args.llvm / "opt",
         "--enzyme", args.enzyme], "export.log")
    translation = (export / "translation-unit.ii").read_text()
    if "enzyme_runtime_activity" in translation:
        raise RuntimeError("runtime activity is not permitted")
    run([args.cbe, export / "optimized.ll", "-o", out / "rk_kernel.c"],
        "cbe.log")
    generated = out / "generated"
    generated.mkdir()
    run(["python3", here / "make_bridge.py", emitted / "schema.json",
         generated], "bridge.log")
    # Copy exporter bytes without formatting or rewriting generated code.
    shutil.copyfile(out / "rk_kernel.c", generated / "rk_kernel.c")
    rmath = here.parent / "evidence/observation-params/rmath-bridge.c"
    shutil.copyfile(rmath, generated / "rk_rmath.c")
    generation_files = (
        "regenerate.py", "emit.jl", "make_wrapper.py", "make_bridge.py",
        "readers.c.in", "tool_inventory.py", "NOTICE",
    )
    provenance = {
        "model_commit": commit, "model_path": model_path,
        "model_sha256": sha(out / "primary.jl"),
        "emission": (emitted / "emission.txt").read_text().splitlines(),
        "static_enzyme": json.loads((export / "manifest.json").read_text()),
        "cbe_sha256": sha(args.cbe),
        "tool_inventory_sha256": sha(out / "tool-inventory.toml"),
        "environment": {name: sha(out / name)
                        for name in ("Project.toml", "Manifest.toml")},
        "generated": {p.name: sha(p) for p in sorted(generated.iterdir())},
        "generator": {name: sha(here / name) for name in generation_files},
        "native_export_sha256": sha(
            here.parent / "evidence/gp-covariance/native_export.py"),
        "runtime_activity": False,
    }
    (out / "provenance.json").write_text(
        json.dumps(provenance, indent=2) + "\n")
    if args.verify_against is not None:
        expected = json.loads(args.verify_against.read_text())
        for field in ("model_commit", "model_sha256", "emission", "generated",
                      "cbe_sha256", "tool_inventory_sha256"):
            if provenance[field] != expected[field]:
                raise RuntimeError(f"regeneration differs in {field}")
        for field in ("enzyme_plugin_sha256", "versions"):
            if provenance["static_enzyme"][field] != \
                    expected["static_enzyme"][field]:
                raise RuntimeError(f"regeneration tool differs in {field}")
        for name, tool in provenance["static_enzyme"]["tool_binaries"].items():
            if tool["sha256"] != \
                    expected["static_enzyme"]["tool_binaries"][name]["sha256"]:
                raise RuntimeError(f"regeneration tool differs: {name}")
        if sha(emitted / "schema.json") != sha(
                args.verify_against.with_name("schema.json")):
            raise RuntimeError("regeneration differs in schema.json")
        (out / "reproduction.json").write_text(json.dumps({
            "status": "PASS", "expected_sha256": sha(args.verify_against),
            "generated": provenance["generated"],
            "schema_sha256": sha(emitted / "schema.json"),
        }, indent=2) + "\n")
        print("REGENERATION_BYTE_IDENTITY_PASS", flush=True)
        return
    if args.stage_only:
        print("staged generated sources", provenance["generated"], flush=True)
        return
    for path in generated.iterdir():
        shutil.copyfile(path, root / "src" / path.name)
    installed = root / "inst/rk"
    installed.mkdir(exist_ok=True)
    shutil.copyfile(emitted / "schema.json", installed / "schema.json")
    shutil.copyfile(out / "provenance.json", installed / "provenance.json")
    licences = installed / "licences"
    licences.mkdir(exist_ok=True)
    for name in ("ReactiveKernels", "LLVM-CBE", "Apache-2.0"):
        shutil.copyfile(
            here.parent / "evidence/gp-r-package/source/rkgpeval/inst/licenses"
            / f"{name}-LICENSE.txt", licences / f"{name}-LICENSE.txt")
    shutil.copyfile(here / "NOTICE", installed / "NOTICE")
    print("installed generated sources", provenance["generated"], flush=True)


if __name__ == "__main__":
    main()
