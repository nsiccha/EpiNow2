#!/usr/bin/env bash
# Build epinow2_prepare.wasm and epinow2_prepare.bindings.mjs from the
# committed kernels (../generated/prepare_data.jl, which includes
# ../generated/primary.jl):
# 1. build_prepare_wasm.jl emits the portable C++ entries and ReactiveKernels'
#    wasm bindings (the C export shim and the ES module);
# 2. ReactiveKernels' exporter (benchmark/cpp_export/export.py) compiles the
#    C++ for wasm32-wasip1 and links it with the shim and wasi-libc;
# 3. epinow2_prepare.build.json records what the module was built from.
# test_prepare_data.mjs refuses a module or bindings the record does not
# describe, and a record whose kernel sources differ from the files here, so a
# kernel change cannot leave a stale module in place unnoticed.
#
# The entries have no gradient, so the exporter's Enzyme pass changes nothing;
# the exporter still needs the plugin (the model's module needs it anyway).
#
# Usage, from the worktree root:
#   build_prepare_wasm.sh ENV RK_DIR PLUGIN SYSROOT BOOST_INCLUDE WORK_DIR
#   ENV            Julia environment with ReactiveKernels and its distribution
#                  kernels from RK_DIR, plus ReactiveKernelsPPL
#                  (../evidence/rkppl/setup.sh resolves one)
#   RK_DIR         that ReactiveKernels checkout, clean
#   PLUGIN         LLVMEnzyme-21.so (../evidence/rkppl/build_plugin.sh)
#   SYSROOT        wasi-sdk 34's wasi-sysroot
#   BOOST_INCLUDE  Boost headers (the distribution kernels' special functions)
#   WORK_DIR       new directory for the emitted sources and the export
set -euo pipefail
ENV=${1:?Julia environment} RK=${2:?ReactiveKernels checkout}
PLUGIN=${3:?LLVMEnzyme-21.so} SYSROOT=${4:?wasi-sysroot}
BOOST=${5:?Boost include directory} WORK=${6:?new work directory}
HERE=$(cd "$(dirname "$0")" && pwd)
if [ -e "$WORK" ]; then
  echo "$WORK exists; give a new directory" >&2
  exit 1
fi
mkdir -p "$WORK"
julia --startup-file=no --project="$ENV" \
  "$HERE/../package/rk_versions.jl" "$RK" > "$WORK/versions.txt"
julia --startup-file=no --project="$ENV" "$HERE/build_prepare_wasm.jl" \
  "$WORK/emit"
# The shim is the caller's own C: compiled for the same target and sysroot.
clang-21 --target=wasm32-wasip1 --sysroot="$SYSROOT" -std=c11 -O2 \
  -c "$WORK/emit/bindings.c" -o "$WORK/bindings.o"
python3 "$RK/benchmark/cpp_export/export.py" "$WORK/emit/unit.cpp" \
  "$WORK/export" \
  --clang "$(command -v clang++-21)" --opt "$(command -v opt-21)" \
  --enzyme "$PLUGIN" --isystem "$BOOST" \
  --target wasm32-wasip1 --sysroot "$SYSROOT" \
  --link epinow2_prepare.wasm --wasm-ld "$(command -v wasm-ld-21)" \
  --link-input "$WORK/bindings.o" \
  --link-input "$SYSROOT/lib/wasm32-wasip1/libc.a" \
  --link-flag=-zstack-size=8388608
cp "$WORK/export/epinow2_prepare.wasm" "$HERE/epinow2_prepare.wasm"
cp "$WORK/emit/bindings.mjs" "$HERE/epinow2_prepare.bindings.mjs"
python3 - "$HERE" "$PLUGIN" "$WORK" <<'PY'
import hashlib, json, sys
from pathlib import Path
here, plugin, work = map(Path, sys.argv[1:])
sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
rk_ver, ppl_ver, rk_sha, ppl_sha = (work / "versions.txt").read_text().split()
manifest = json.loads((work / "export" / "manifest.json").read_text())
# Paths relative to this folder; test_prepare_data.mjs hashes the same files.
sources = ["../generated/prepare_data.jl", "../generated/primary.jl",
           "build_prepare_wasm.jl"]
record = {
    "kernel_sources": {s: sha(here / s) for s in sources},
    "cpp_sha256": sha(work / "emit" / "unit.cpp"),
    "rk_version": rk_ver,
    "rkppl_version": ppl_ver,
    "rk_commit": rk_sha,
    **({"rkppl_commit": ppl_sha} if ppl_sha != rk_sha else {}),
    "enzyme_plugin_sha256": sha(plugin),
    "clang": manifest["versions"]["clang"].splitlines()[0],
    "simd128": manifest["simd128"],
    "wasm_sha256": sha(here / "epinow2_prepare.wasm"),
    "bindings_sha256": sha(here / "epinow2_prepare.bindings.mjs"),
}
(here / "epinow2_prepare.build.json").write_text(
    json.dumps(record, indent=1) + "\n")
print(json.dumps(record, indent=1))
PY
ls -l "$HERE/epinow2_prepare.wasm" "$HERE/epinow2_prepare.bindings.mjs"
