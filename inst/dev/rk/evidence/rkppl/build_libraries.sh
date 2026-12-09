#!/usr/bin/env bash
# Three shared libraries of export_c.sh's statically differentiated entries,
# each with ReactiveKernels' generated R bindings, for check_compiled.R:
#   native/  the optimised LLVM IR (export/optimized.ll) through LLVM's own
#            code generator, as clang -O2 compiles it;
#   gcc/     the portable C (export/kernel.c) through R CMD SHLIB with R's
#            compiler, GCC, and its flags;
#   clang/   the same portable C and flags with Clang as R's C compiler.
# The bindings are compiled by R's flags in each. Their checksums follow.
# Usage: build_libraries.sh CPP_DIR [BUILD...]
# BUILD is any of native, gcc and clang (all three by default).
set -euo pipefail
IN=$(cd "${1:?directory written by emit_cpp.jl and export_c.sh}" && pwd)
shift
builds=("$@")
[ ${#builds[@]} -gt 0 ] || builds=(native gcc clang)
CLANG=/usr/lib/llvm-21/bin/clang
test -e "$IN/export/kernel.c" && test -e "$IN/export/optimized.ll"
for build in "${builds[@]}"; do
  B=$IN/library-$build
  rm -rf "$B"
  mkdir -p "$B"
  cp "$IN/bindings_r.c" "$B/"
  case $build in
    native)
      "$CLANG" -O2 -fPIC -c "$IN/export/optimized.ll" -o "$B/kernel.o"
      (cd "$B" && R CMD SHLIB -o epinow2.so bindings_r.c kernel.o) ;;
    gcc)
      cp "$IN/export/kernel.c" "$B/"
      (cd "$B" && R CMD SHLIB -o epinow2.so kernel.c bindings_r.c) ;;
    clang)
      cp "$IN/export/kernel.c" "$B/"
      printf 'CC = %s\n' "$CLANG" > "$B/Makevars"
      (cd "$B" && R_MAKEVARS_USER="$B/Makevars" \
        R CMD SHLIB -o epinow2.so kernel.c bindings_r.c) ;;
    *) echo "unknown build: $build" >&2; exit 64 ;;
  esac
done
for build in "${builds[@]}"; do sha256sum "$IN/library-$build/epinow2.so"; done
