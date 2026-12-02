#!/usr/bin/env python3
"""Record a clean RK checkout for generation on hosts without Git metadata."""
import hashlib
from pathlib import Path
import subprocess
import sys
import tomllib

root, output = map(Path, sys.argv[1:])
root = root.resolve()


def git(*args):
    return subprocess.check_output(["git", "-C", root, *args])


if git("status", "--porcelain").strip():
    raise RuntimeError("tool checkout must be clean")
commit = git("rev-parse", "HEAD").decode().strip()
files = git("ls-files", "-z").decode().split("\0")[:-1]
lines = [f'commit = "{commit}"']
for name, prefix in (
    ("ReactiveKernels", ""),
    ("ReactiveKernelsDistributionKernels",
     "packages/ReactiveKernelsDistributionKernels/"),
):
    project = tomllib.loads((root / prefix / "Project.toml").read_text())
    lines += [f"\n[packages.{name}]", f'version = "{project["version"]}"',
              f"\n[packages.{name}.files]"]
    for file in files:
        if not file.startswith(prefix):
            continue
        relative = file[len(prefix):]
        # TOML literal strings preserve the tracked path exactly.
        if "'" in relative or "\n" in relative:
            raise RuntimeError(f"unsupported tracked path: {relative!r}")
        digest = hashlib.sha256((root / file).read_bytes()).hexdigest()
        lines.append(f"'{relative}' = '{digest}'")
output.write_text("\n".join(lines) + "\n")
print("recorded RK source inventory", commit, len(files), "files")
