#!/usr/bin/env bash
set -euo pipefail
cd /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/epinow2-gp-preprocessing
python3 make_wrapper.py
python3 /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/epinow2-gp-covariance/native_export.py emitted/enzyme-wrapper.cpp emitted/export --clang /usr/lib/llvm-21/bin/clang++ --opt /usr/lib/llvm-21/bin/opt --enzyme /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/cran-toolchain/enzyme-build21/Enzyme/LLVMEnzyme-21.so
/usr/lib/llvm-21/bin/clang++ -O2 -fPIC -shared emitted/export/optimized.ll -o emitted/basis-llvm.so
python3 check_compiled.py
