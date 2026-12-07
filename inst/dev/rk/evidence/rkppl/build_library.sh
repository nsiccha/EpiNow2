#!/usr/bin/env bash
# One shared library of the emitted model for check_compiled.R, built with R's
# own compilers and flags, from ReactiveKernels' generated R bindings
# (bindings_r.c, which carry the entries' C declarations) and either
# export.py's portable C (CPP_DIR/export/kernel.c, the entries with the
# static-Enzyme gradient) or, without an export, the plain C++ of value-only
# entries (CPP_DIR/epinow2.cpp, emit_cpp.jl's `value/`).
# Usage: build_library.sh CPP_DIR BOOST_INCLUDE
set -euo pipefail
IN=$(cd "${1:?directory written by emit_cpp.jl}" && pwd)
BOOST=${2:?Boost include directory}
B=$IN/library
rm -rf "$B"; mkdir -p "$B"
cp "$IN/bindings_r.c" "$B/"
if [ -e "$IN/export/kernel.c" ]; then
  cp "$IN/export/kernel.c" "$B/"
  SOURCES="kernel.c bindings_r.c"
else
  cp "$IN/epinow2.cpp" "$B/"
  SOURCES="epinow2.cpp bindings_r.c"
fi
cd "$B"
PKG_CPPFLAGS="-isystem $BOOST" R CMD SHLIB -o epinow2.so $SOURCES
sha256sum epinow2.so
