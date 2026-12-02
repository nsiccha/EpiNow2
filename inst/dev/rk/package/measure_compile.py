#!/usr/bin/env python3
"""Measure the generated C with the exact compile command R just used."""
import json
from pathlib import Path
import shlex
import subprocess
import sys
import tarfile

archive, output = map(Path, sys.argv[1:])
output = output.resolve()
source = output / "compile-measurement"
source.mkdir(exist_ok=False)
with tarfile.open(archive) as stream:
    stream.extractall(source, filter="data")
lines = (output / "install.log").read_text().splitlines()
commands = [shlex.split(line) for line in lines
            if "-c rk_kernel.c" in line and " -o rk_kernel.o" in line]
if len(commands) != 1:
    raise RuntimeError(f"expected one R compile command, got {len(commands)}")
command = commands[0]
command[command.index("-o") + 1] = str(source / "rk_kernel.o")
(source / "command.json").write_text(json.dumps(command, indent=2) + "\n")
with (source / "compile.log").open("w") as log:
    subprocess.run(
        ["/usr/bin/time", "-v", "-o", str(source / "compile.time"), *command],
        cwd=source / "EpiNow2/src", stdout=log, stderr=subprocess.STDOUT,
        check=True)
receipt = {
    "source_archive_bytes": archive.stat().st_size,
    "installed_bytes": sum(p.stat().st_size for p in
                           (output / "library/EpiNow2").rglob("*")
                           if p.is_file()),
    "shared_library_bytes":
        (output / "library/EpiNow2/libs/EpiNow2.so").stat().st_size,
    "generated_c_bytes": (source / "EpiNow2/src/rk_kernel.c").stat().st_size,
    "compiler_warning_lines": sum("warning:" in line for line in
                                  (source / "compile.log").read_text()
                                  .splitlines()),
    "compile_command": command,
    "compile_time_receipt": (source / "compile.time").read_text(),
}
(output / "build-costs.json").write_text(json.dumps(receipt, indent=2) + "\n")
print("recorded source, installed and default-R-flag compilation costs")
