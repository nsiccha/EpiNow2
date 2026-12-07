#!/usr/bin/env bash
# Build the LLVM 21 static Enzyme plugin (LLVMEnzyme-21.so) from Enzyme's
# native dogfood line, as enzyme-use prescribes for C and C++ consumers, into
# .cache/rk/rkppl/enzyme-native. RK's portable C++ needs libEnzyme cb5597b1 or
# later at -O2 (ReactiveKernels docs/src/cpp-gradient.md).
# Usage, from the worktree root: build_plugin.sh NATIVE_COMMIT
set -euo pipefail
SHA=${1:?native Enzyme commit}
W=$(git rev-parse --show-toplevel)
D=$W/.cache/rk/rkppl/enzyme-native
if [ ! -e "$D/src" ]; then
  git clone -q --no-checkout --branch dogfood \
    https://github.com/nsiccha/Enzyme "$D/src"
fi
git -C "$D/src" checkout -q --detach "$SHA"
test "$(git -C "$D/src" rev-parse HEAD)" = \
  "$(git -C "$D/src" rev-parse "$SHA^{commit}")"
cmake -G Ninja -S "$D/src/enzyme" -B "$D/build21" \
  -DLLVM_DIR=/usr/lib/llvm-21/lib/cmake/llvm -DCMAKE_BUILD_TYPE=Release \
  -DENZYME_CLANG=OFF -DENZYME_EXTERNAL_SHARED_LIB=OFF \
  -DENZYME_ENABLE_BENCHMARKS=OFF
cmake --build "$D/build21" --target LLVMEnzyme-21
mkdir -p "$D/plugin"
cp "$D/build21/Enzyme/LLVMEnzyme-21.so" "$D/plugin/LLVMEnzyme-21.so"
git -C "$D/src" rev-parse HEAD > "$D/plugin/commit"
sha256sum "$D/plugin/LLVMEnzyme-21.so" | tee "$D/plugin/sha256"
