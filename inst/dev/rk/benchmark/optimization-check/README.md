Strict compiler optimization experiment, 2026-11-30
=================================================

The C source, bounded adapter, input data and mathematical expressions are
unchanged. Four new builds use GCC 15 or Clang 21 with `-O3`, with and without
link-time optimization. There is no fast-math flag. Cached native Stan and
existing GCC/Clang `-O2` C and native LLVM builds remain interleaved controls.
Compilation and R interface overhead are excluded from timed native batches.

All 16 fixed points preserve input bytes and agree with the native LLVM
gradient within 1.15e-16 scaled error. Seven randomized batches per backend
and length retain complete checksums and CPU/elapsed timings. There are no
fits, chains or Stan recompiles. `build.py`, `compare.R`, then `verify.py`
reproduce the experiment using the adjacent benchmark artifacts. The first
comparison attempt failed on a bookkeeping variable before timing; the
corrected driver produced the retained result.

Within this run, Clang `-O3` improves on its `-O2` C build by 1.09–1.25x.
The fastest C variant at each length remains 1.25–1.30x slower than native
LLVM. LTO gives inconsistent additional benefit; GCC `-O3` is slower here.
This does not justify changing portable R-package compiler flags globally.
The shared host was loaded, so compare interleaved controls within this run,
not its absolute timings against earlier runs under different load.
