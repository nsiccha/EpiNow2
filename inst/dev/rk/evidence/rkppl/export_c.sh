#!/usr/bin/env bash
# Portable C of the emitted model: ReactiveKernels' maintained exporter
# (benchmark/cpp_export/export.py) compiles epinow2.cpp with clang 21, runs
# static Enzyme (the LLVM 21 plugin build_plugin.sh builds), optimises at O2
# and writes kernel.c and kernel.h with llvm-cbe. The Boost headers serve the
# Dirichlet's loggamma and Enzyme's digamma (docs/src/cpp-rkppl.md).
# Each entry's workspace owns Enzyme's memory pool, so that a sampler's
# repeated gradient calls reuse their memory (docs/src/cpp-gradient.md). GCC's
# -pedantic accepts that C from an llvm-cbe with ReactiveKernels f6361d026's
# patches.
# Usage, from the worktree root:
#   export_c.sh RK_DIR CPP_DIR PLUGIN LLVM_CBE BOOST_INCLUDE
set -euo pipefail
RK=${1:?ReactiveKernels checkout}
IN=${2:?directory holding epinow2.cpp}
PLUGIN=${3:?LLVMEnzyme-21.so}
CBE=${4:?llvm-cbe}
BOOST=${5:?Boost include directory}
OUT=$IN/export
if [ -e "$OUT" ]; then
  echo "$OUT exists; export.py needs a new directory" >&2
  exit 1
fi
sha256sum "$PLUGIN" "$CBE" "$IN/epinow2.cpp"
python3 "$RK/benchmark/cpp_export/export.py" "$IN/epinow2.cpp" "$OUT" \
  --clang /usr/lib/llvm-21/bin/clang++ --opt /usr/lib/llvm-21/bin/opt \
  --enzyme "$PLUGIN" --enzyme-option=-enzyme-pool-allocations=caller \
  --cbe "$CBE" --isystem "$BOOST"
ls -l "$OUT"
# The exported C compiles with a plain C compiler and no plugin.
cc -std=c11 -O2 -fPIC -c "$OUT/kernel.c" -o "$OUT/kernel.o"
ls -l "$OUT/kernel.o"
