#!/usr/bin/env python3
"""Install and check an EpiNow2 binary with network and compilers blocked.

Reuses the accepted rkgpeval isolation controls. Existing R dependency
libraries remain read-only, including Rcpp and rstan required by EpiNow2.
Only the new isolated library may supply EpiNow2 itself.
"""
import argparse
import hashlib
import http.server
import json
import os
from pathlib import Path
import re
import shutil
import socketserver
import subprocess
import tarfile
import threading
import time
import urllib.request


def sha(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path)
    parser.add_argument("installed_package", type=Path)
    parser.add_argument("developer_points", type=Path)
    parser.add_argument("builder_points", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--block", type=Path, action="append", default=[],
                        help="additional generator/plugin path to hide")
    options = parser.parse_args()
    archive = options.archive.resolve(strict=True)
    installed = options.installed_package.resolve(strict=True)
    out = options.output.resolve()
    out.mkdir(parents=True, exist_ok=False)
    (out / "library").mkdir()
    with tarfile.open(archive) as source:
        description = source.extractfile("EpiNow2/DESCRIPTION").read().decode()
        assert "\nBuilt:" in description, "requires a binary package archive"
        source_so = source.extractfile("EpiNow2/libs/EpiNow2.so").read()
        assert hashlib.sha256(source_so).hexdigest() == sha(
            installed / "libs/EpiNow2.so")
    shutil.copyfile(archive, out / "EpiNow2-binary.tar.gz")
    shutil.copyfile(options.developer_points, out / "developer-points.json")
    shutil.copyfile(options.builder_points, out / "builder-points.rds")
    shutil.copyfile(Path(__file__).with_name("check_installed.R"),
                    out / "check_installed.R")
    block = out / "blocked-tool"
    block.write_text('#!/bin/sh\nprintf "blocked %s\\n" "$0" '
                     '>> /tmp/work/blocked-tools.log\nexit 97\n')
    block.chmod(0o755)
    commands = {
        "gcc", "cc", "g++", "c++", "clang", "clang++", "gfortran",
        "make", "gmake", "cmake", "ninja", "julia", "opt", "llc",
        "llvm-cbe", "stanc", "stanc3",
    }
    commands.update(f"{name}-{version}" for name in
                    ("clang", "clang++", "opt", "llc") for version in (21, 22))
    blocked = {str(Path(path).resolve()) for name in commands
               if (path := shutil.which(name))}
    blocked.update(str(p.resolve(strict=True)) for p in options.block)
    (out / "blocked-paths.json").write_text(json.dumps(sorted(blocked)))
    (out / "compiler-disabled.Makevars").write_text("".join(
        f"{name} = /tmp/work/blocked-tool\n" for name in
        ("CC", "CC17", "CC23", "CXX", "CXX11", "CXX14", "CXX17",
         "CXX20", "CXX23", "FC", "F77")))
    # Keep the same active compiler and network controls as the accepted
    # binary check. Controls run before the audited install/evaluation.
    (out / "controls.py").write_text('''from pathlib import Path
import json, os, socket, subprocess
paths = json.loads(Path('/tmp/work/blocked-paths.json').read_text())
for path in paths:
    result = subprocess.run([path, '--version'], capture_output=True)
    assert result.returncode == 97, (path, result.returncode)
namespace = os.readlink('/proc/self/ns/net')
assert namespace != os.environ['RK_HOST_NETNS']
try:
    s = socket.create_connection(('127.0.0.1', int(os.environ['RK_HOST_PORT'])),
                                 timeout=2)
except OSError:
    pass
else:
    s.close()
    raise AssertionError('isolated process reached the host network control')
Path('/tmp/work/controls.json').write_text(json.dumps({
    'status': 'PASS', 'blocked_paths': paths, 'network_namespace': namespace,
    'host_namespace': os.environ['RK_HOST_NETNS']}))
''')
    (out / "install_and_check.sh").write_text('''#!/bin/sh
set -eu
R CMD INSTALL --library=/tmp/work/library /tmp/work/EpiNow2-binary.tar.gz \
  > /tmp/work/binary-install.log 2>&1
Rscript --vanilla -e 'stopifnot(find.package("EpiNow2") == \
  "/tmp/work/library/EpiNow2")' > /tmp/work/library-selection.log 2>&1
Rscript --vanilla /tmp/work/check_installed.R \
  /tmp/work/developer-points.json /tmp/work/builder-points.rds \
  > /tmp/work/installed-checks.log 2>&1
''')
    (out / "isolation.sh").write_text('''#!/bin/sh
set -eu
python3 /tmp/work/controls.py
strace -f -qq -s 512 -e trace=execve -o /tmp/work/package-exec.log \
  /bin/sh /tmp/work/install_and_check.sh
''')

    class Handler(http.server.BaseHTTPRequestHandler):
        def do_GET(self):
            self.send_response(200)
            self.end_headers()
            self.wfile.write(b"EpiNow2 binary network control")

        def log_message(self, *_):
            pass

    server = socketserver.TCPServer(("127.0.0.1", 0), Handler)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    port = server.server_address[1]
    assert urllib.request.urlopen(f"http://127.0.0.1:{port}", timeout=2).read()
    libraries = subprocess.check_output(
        ["Rscript", "--vanilla", "-e", 'cat(.libPaths(), sep="\\n")'],
        text=True).splitlines()
    dependencies = libraries
    command = [
        "bwrap", "--die-with-parent", "--unshare-net", "--ro-bind", "/", "/",
        "--proc", "/proc", "--dev-bind", "/dev", "/dev", "--tmpfs", "/tmp",
        "--bind", str(out), "/tmp/work", "--chdir", "/tmp/work",
    ]
    for path in sorted(blocked):
        command += ["--ro-bind", str(block), path]
    env = {
        "R_LIBS_USER": ":".join(["/tmp/work/library", *dependencies]),
        "R_LIBS_SITE": "/nonexistent", "R_PROFILE_USER": "/dev/null",
        "R_ENVIRON_USER": "/dev/null",
        "R_MAKEVARS_USER": "/tmp/work/compiler-disabled.Makevars",
        "R_MAKEVARS_SITE": "/tmp/work/compiler-disabled.Makevars",
        "CC": "/tmp/work/blocked-tool", "CXX": "/tmp/work/blocked-tool",
        "MAKE": "/tmp/work/blocked-tool", "PATH": "/usr/bin:/bin",
        "RK_HOST_NETNS": os.readlink("/proc/self/ns/net"),
        "RK_HOST_PORT": str(port),
    }
    for key, value in env.items():
        command += ["--setenv", key, value]
    command += ["/bin/sh", "/tmp/work/isolation.sh"]
    receipt = {"status": "RUNNING", "command": command,
               "archive_sha256": sha(archive), "fits": 0, "chains": 0,
               "dependency_libraries": dependencies}
    started = time.monotonic()
    try:
        with (out / "isolation.log").open("w") as log:
            result = subprocess.run(
                command, stdout=log, stderr=subprocess.STDOUT, timeout=600)
        receipt["exit_code"] = result.returncode
        result.check_returncode()
        receipt["controls"] = json.loads((out / "controls.json").read_text())
        executions = re.findall(r'execve\("([^\"]+)"',
                                (out / "package-exec.log").read_text())
        forbidden_names = commands | {"blocked-tool", "cc1", "cc1plus"}
        forbidden = [p for p in executions if p in blocked or
                     Path(p).name in forbidden_names]
        assert not forbidden, forbidden
        receipt["executed_programs"] = sorted(set(executions))
        receipt["shared_library_sha256"] = sha(
            out / "library/EpiNow2/libs/EpiNow2.so")
        assert receipt["shared_library_sha256"] == sha(
            installed / "libs/EpiNow2.so")
        receipt["status"] = "PASS"
    except BaseException as error:
        receipt.update(status="FAIL", error=repr(error))
        raise
    finally:
        server.shutdown()
        server.server_close()
        receipt["seconds"] = time.monotonic() - started
        (out / "receipt.json").write_text(json.dumps(receipt, indent=2) + "\n")
    print("BINARY_ISOLATION_PASS", receipt["shared_library_sha256"])


if __name__ == "__main__":
    main()
