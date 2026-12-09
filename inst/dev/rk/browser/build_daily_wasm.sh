#!/usr/bin/env bash
# Build epinow2_daily.wasm and epinow2_daily.bindings.mjs from the committed
# kernels (../generated/daily.jl and ../generated/primary.jl):
# 1. build_daily_wasm.jl emits the portable C++ entries (using pocketfft via
#    ReactiveKernels >= 0.1.609) and ReactiveKernels' wasm bindings;
# 2. ReactiveKernels' exporter (benchmark/cpp_export/export.py) compiles the
#    C++ for wasm32-wasip1 and links it with the shim, wasi-sdk noeh libc++,
#    libc++abi, libc, and compiler-rt builtins;
# 3. epinow2_daily.build.json records what the module was built from.
#
# Usage, from the worktree root:
#   build_daily_wasm.sh ENV RK_DIR PLUGIN WASI_SDK BOOST_INCLUDE WORK_DIR
#   ENV            Julia environment with ReactiveKernels (>= 0.1.609),
#                  ReactiveKernelsPPL and AbstractFFTs from RK_DIR
#   RK_DIR         that ReactiveKernels checkout, clean
#   PLUGIN         LLVMEnzyme-21.so (../evidence/rkppl/build_plugin.sh)
#   WASI_SDK       wasi-sdk 34 root (contains wasi-sysroot and libclang_rt)
#   BOOST_INCLUDE  Boost headers
#   WORK_DIR       new directory for the emitted sources and the export
set -euo pipefail
ENV=${1:?Julia environment} RK=${2:?ReactiveKernels checkout}
PLUGIN=${3:?LLVMEnzyme-21.so} WASI_SDK=${4:?wasi-sdk 34 root}
BOOST=${5:?Boost include directory} WORK=${6:?new work directory}
SYSROOT=$WASI_SDK/wasi-sysroot
BUILTINS=$WASI_SDK/libclang_rt/wasm32-unknown-wasip1/libclang_rt.builtins.a
HERE=$(cd "$(dirname "$0")" && pwd)
if [ -e "$WORK" ]; then
  echo "$WORK exists; give a new directory" >&2
  exit 1
fi
test -z "$(git -C "$RK" status --porcelain)" || {
  echo "$RK has uncommitted changes; the record names its commit" >&2
  exit 1
}
mkdir -p "$WORK"
julia --startup-file=no --project="$ENV" "$HERE/build_daily_wasm.jl" \
  "$WORK/emit"
clang-21 --target=wasm32-wasip1 --sysroot="$SYSROOT" -std=c11 -O2 \
  -c "$WORK/emit/bindings.c" -o "$WORK/bindings.o"
python3 "$RK/benchmark/cpp_export/export.py" "$WORK/emit/unit.cpp" \
  "$WORK/export" \
  --clang "$(command -v clang++-21)" --opt "$(command -v opt-21)" \
  --enzyme "$PLUGIN" --isystem "$BOOST" \
  --target wasm32-wasip1 --sysroot "$SYSROOT" \
  --link epinow2_daily.wasm --wasm-ld "$(command -v wasm-ld-21)" \
  --link-input "$WORK/bindings.o" \
  --link-input "$SYSROOT/lib/wasm32-wasip1/noeh/libc++.a" \
  --link-input "$SYSROOT/lib/wasm32-wasip1/noeh/libc++abi.a" \
  --link-input "$SYSROOT/lib/wasm32-wasip1/libc.a" \
  --link-input "$BUILTINS" \
  --link-flag=-zstack-size=8388608
cp "$WORK/export/epinow2_daily.wasm" "$HERE/epinow2_daily.wasm"
cp "$WORK/emit/bindings.mjs" "$HERE/epinow2_daily.bindings.mjs"
julia --startup-file=no --project="$ENV" -e '
using ReactiveKernels, ReactiveKernelsPPL
println(pkgversion(ReactiveKernels), " ", pkgversion(ReactiveKernelsPPL))' \
  > "$WORK/versions.txt"
python3 - "$HERE" "$RK" "$PLUGIN" "$WORK" <<'PY'
import hashlib, json, subprocess, sys
from pathlib import Path
here, rk, plugin, work = map(Path, sys.argv[1:])
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
rk_version, rkppl_version = (work / "versions.txt").read_text().split()
manifest = json.loads((work / "export" / "manifest.json").read_text())
sources = ["../generated/daily.jl", "../generated/primary.jl",
           "build_daily_wasm.jl"]
record = {
    "kernel_sources": {s: sha(here / s) for s in sources},
    "cpp_sha256": sha(work / "emit" / "unit.cpp"),
    "rk_version": rk_version,
    "rkppl_version": rkppl_version,
    "rk_commit": subprocess.check_output(
        ["git", "-C", str(rk), "rev-parse", "HEAD"], text=True).strip(),
    "enzyme_plugin_sha256": sha(plugin),
    "clang": manifest["versions"]["clang"].splitlines()[0],
    "simd128": manifest["simd128"],
    "wasm_sha256": sha(here / "epinow2_daily.wasm"),
    "bindings_sha256": sha(here / "epinow2_daily.bindings.mjs"),
}
(here / "epinow2_daily.build.json").write_text(
    json.dumps(record, indent=1) + "\n")
print(json.dumps(record, indent=1))
PY
ls -l "$HERE/epinow2_daily.wasm" "$HERE/epinow2_daily.bindings.mjs"
