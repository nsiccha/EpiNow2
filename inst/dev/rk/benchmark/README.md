# Gradient benchmarks

These measurements compare full upstream Stan, historical manual C++ with
Enzyme, and RK++ with Enzyme. They run zero sampler chains. Compilation and
evaluator construction are excluded from timings. Numerical parity is checked
first; upstream's implicit growth derivative differs slightly from ordinary
AD through the finite Newton iteration.

`results.json` records seven randomised batches of warm calls from R.
`results-native.json` records repeated native gradient calls for all three
implementations, excluding R overhead per gradient. `results-initial.json`
retains the first measurement; `cpu.json` describes the measured host.

Native median microseconds per gradient on the measured Linux host:

| Time points | Full Stan | Manual C++ / Enzyme | RK++ / Enzyme |
| ---: | ---: | ---: | ---: |
| 15 | 3.76 | 0.600 | 9.07 |
| 100 | 7.41 | 3.28 | 41.9 |
| 365 | 19.2 | 12.3 | 141 |
| 1000 | 48.7 | 33.9 | 403 |

The current RK++ artifact is slower than Stan in this configuration. Generic
reverse-mode allocation costs are under investigation by the RK owner.
These results do not establish performance for other model configurations.

From this directory, run `bash run.sh /absolute/path/reference-model.rds`
to rebuild the C libraries and repeat the R-call benchmark. The reference
cache is produced by `../check_reference.R`; it contains the full upstream
model. To repeat native timings, run:

```sh
Rscript build_native_stan.R /absolute/path/reference-model.rds
Rscript benchmark_native.R
```

The native harness extracts the numerical C++ from the cached reference and
removes only the RStan services umbrella include. It uses
`stan::model::log_prob_grad<true, true>`. Header provenance is recorded without
committing another copy of the large generated Stan header. Cached references
retain absolute helper-header paths and must be rebuilt when moved to a host
where those paths differ.

The original measurements came from ReactiveKernels:cran. Preservation changed
only host paths and the optional cached-model argument in the benchmark drivers;
the numerical C bridge and recorded results are unchanged.

## Compiler and C-export attribution

Two subsequent runs are preserved separately in `compiler-comparison-rpackage/`
and `native-llvm-sameabi/`. Their scripts and JSON receipts are unchanged and
refer to the original maintainer workspace, optimised LLVM IR and cached Stan
library. Binaries and caches are not included. These are archival measurements,
not additional self-contained replay commands for this checkout.

The latter run uses the same bounded adapter and exact optimised LLVM IR for
direct native compilation and the C-export path. At 1,000 time points it
measured 210.98 microseconds for native LLVM, 318.18 for Clang-built exported C,
341.52 for GCC-built exported C and 39.18 for cached native Stan. Thus the
C roundtrip cost 1.508 times the native LLVM time with Clang, while native LLVM
still cost 5.385 times Stan. All sixteen densities agreed exactly; the maximum
scaled native/C gradient difference was 1.15e-16. Inputs were preserved
bit-for-bit. Seven randomised batches ran with no fits, chains or Stan rebuilds.

The compiler-only comparison found a smaller GCC/Clang difference. Its own
receipts and timing distribution remain separate from both the earlier table
and the LLVM comparison; shared-host timings must not be mixed across runs.

`profile-summary.json` preserves the owner's allocation/inlining diagnosis.
Inlining was faster in that experiment, but C export encountered an unsupported
LLVM `freeze` instruction. It is not a delivered optimisation.

`optimization-check/` preserves a further strict-maths compiler experiment:
unchanged C and adapter built with GCC/Clang `-O3`, with and without LTO.
Sixteen fixed points and 224 randomised native batches retain scaled gradient
agreement within 1.15e-16, unchanged input bytes and full checksums. Clang `-O3`
improved by 1.09–1.25 times over its interleaved `-O2` control. The fastest C
variant remained 1.25–1.30 times the native LLVM time. LTO's benefit varied and
GCC `-O3` was slower. No default package compiler flags changed. Original
scripts, receipts and compiler logs are preserved without compiled libraries;
their replay dependencies are the recorded maintainer workspace and caches.
