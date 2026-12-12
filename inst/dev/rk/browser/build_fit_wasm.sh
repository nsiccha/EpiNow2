#!/usr/bin/env bash
# Build the browser page's single wasm32 module (epinow2.wasm) and its
# upstream bindings/driver/inputs/meta from committed kernels using ONLY
# upstream tools:
#   1. emit_fit_wasm.jl emits the 7 entries via ReactiveKernels.cpp_entry and
#      ReactiveKernelMethods.wasm_sources (with PreWarmupHMC.online_rkppl_model
#      and online_entries);
#   2. ReactiveKernels' export.py --target wasm32-wasip1 compiles each C++
#      translation unit with static Enzyme (LLVMEnzyme-21.so) and Boost.Math
#      headers (no local digamma.c or harness);
#   3. clang-21 compiles bindings.c and wasm-ld-21 links epinow2.wasm with
#      wasi-libc and compiler-rt builtins (0 imports);
#   4. build.json records every SHA-256, upstream version/commit and C++ size.
#
# Usage:
#   build_fit_wasm.sh ENV RK_DIR PLUGIN WASI_SDK BOOST_INCLUDE OUT_DIR
set -euo pipefail
ENV=${1:?Julia environment}
RK=${2:?ReactiveKernels checkout}
PLUGIN=${3:?LLVMEnzyme-21.so}
SDK=${4:?wasi-sdk 34 root}
BOOST=${5:?Boost include directory}
OUT=${6:?output module directory}
HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(git -C "$HERE" rev-parse --show-toplevel)
SYSROOT="$SDK/wasi-sysroot"
BUILTINS="$SDK/libclang_rt/wasm32-unknown-wasip1/libclang_rt.builtins.a"

mkdir -p "$OUT"
WORK="$OUT/_work"
rm -rf "$WORK"
mkdir -p "$WORK"

julia --startup-file=no --project="$ENV" \
  "$HERE/../package/rk_versions.jl" "$RK" > "$WORK/versions.txt"
Rscript "$HERE/prepare_coordinates.R" "$REPO" "$WORK/cases.jl"
julia --startup-file=no --project="$ENV" "$HERE/emit_fit_wasm.jl" \
  "$WORK/cases.jl" "$OUT"

OBJS=()
for nm in epinow2_data epinow2_vg epinow2_trajectories online_inputs \
          online_start carried_start online_step; do
  python3 -I "$RK/benchmark/cpp_export/export.py" \
    --clang "$(command -v clang++-21)" \
    --opt "$(command -v opt-21)" \
    --enzyme "$PLUGIN" \
    --target wasm32-wasip1 \
    --sysroot "$SYSROOT" \
    --isystem "$BOOST" \
    "$OUT/$nm.cpp" "$WORK/obj-$nm"
  OBJS+=("$WORK/obj-$nm/kernel.o")
done

clang-21 --target=wasm32-wasip1 --sysroot="$SYSROOT" -std=c11 -O1 \
  -ffp-contract=off -I"$OUT" -c "$OUT/bindings.c" -o "$WORK/bindings.o"
OBJS+=("$WORK/bindings.o")

wasm-ld-21 --no-entry -z stack-size=8388608 -o "$OUT/epinow2.wasm" \
  "${OBJS[@]}" "$SYSROOT/lib/wasm32-wasip1/libc.a" "$BUILTINS"

julia --startup-file=no --project="$ENV" -e '
using ReactiveKernels, ReactiveKernelsPPL, ReactiveKernelMethods, PreWarmupHMC, JSON, Pkg, SHA
out = ARGS[1]; work = ARGS[2]; plugin = ARGS[3]; primary = ARGS[4]
versions = read(joinpath(work, "versions.txt"), String)
rk_ver, ppl_ver, rk_sha, ppl_sha = split(versions)
sha(p) = bytes2hex(open(sha256, p))
function pkg_commit(mod)
  d = pkgdir(mod)
  if isdir(joinpath(d, ".git"))
    return chomp(read(`git -C $d rev-parse HEAD`, String))
  end
  nm = string(nameof(mod))
  for info in values(Pkg.dependencies())
    if info.name == nm
      return something(info.git_revision, string(info.tree_hash), "unknown")
    end
  end
  "unknown"
end
names = ["epinow2_data", "epinow2_vg", "epinow2_trajectories",
         "online_inputs", "online_start", "carried_start", "online_step"]
manifest = JSON.parsefile(joinpath(work, "obj-online_step", "manifest.json"))
rec = Dict(
  "wasm_sha256" => sha(joinpath(out, "epinow2.wasm")),
  "wasm_bytes" => filesize(joinpath(out, "epinow2.wasm")),
  "bindings_sha256" => sha(joinpath(out, "bindings.mjs")),
  "inputs_sha256" => sha(joinpath(out, "inputs.mjs")),
  "meta_sha256" => sha(joinpath(out, "meta.mjs")),
  "driver_sha256" => sha(joinpath(out, "resumable_driver.mjs")),
  "layout_sha256" => sha(joinpath(out, "layout.mjs")),
  "rk_version" => rk_ver,
  "rkppl_version" => ppl_ver,
  "rkm_version" => string(pkgversion(ReactiveKernelMethods)),
  "prewarmuphmc_version" => string(pkgversion(PreWarmupHMC)),
  "rk_commit" => rk_sha,
  "rkm_commit" => pkg_commit(ReactiveKernelMethods),
  "prewarmuphmc_commit" => pkg_commit(PreWarmupHMC),
  "primary_jl_sha256" => sha(primary),
  "primary_jl_lines" => count(==('\''\n'\''), read(primary, String)),
  "enzyme_plugin_sha256" => sha(plugin),
  "clang" => first(split(manifest["versions"]["clang"], '\''\n'\'')),
  "simd128" => get(manifest, "simd128", nothing),
  "cpp_sizes" => Dict(nm => Dict(
    "lines" => count(==('\''\n'\''), read(joinpath(out, "$nm.cpp"), String)),
    "bytes" => filesize(joinpath(out, "$nm.cpp")),
  ) for nm in names),
  "entries" => names,
)
if ppl_sha != rk_sha
  rec["rkppl_commit"] = ppl_sha
end
open(io -> JSON.print(io, rec, 1), joinpath(out, "build.json"), "w")
println("wrote ", joinpath(out, "build.json"), " (", rec["wasm_bytes"], " bytes)")
' "$OUT" "$WORK" "$PLUGIN" "$HERE/../generated/primary.jl"
rm -rf "$WORK"
