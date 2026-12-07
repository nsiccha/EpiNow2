# Gradient benchmarks

These measurements compare full upstream Stan, historical manual C++ with
Enzyme, and RK++ with Enzyme. They run zero sampler chains. Compilation and
evaluator construction are excluded from timings. Numerical parity is checked
first; upstream's implicit growth derivative differs slightly from ordinary
AD through the finite Newton iteration.

The manual C++ model (`../manual/`) and the first RK++ density
(`../generated/density/`) that these scripts build were removed after commit
`777b13f3`, as duplicates of the current route. The recorded results stay;
replaying them needs that commit.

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

## GP covariance timing

`gp-covariance/` preserves a bounded warm-gradient benchmark of the shared
GP/Rt/delay graph with runtime covariance selection. It times the existing
ordinary-Enzyme LLVM library for the covariance source `05f5907a`, emitted by
RK `17e63f48` and called through its C ABI, against the cached full native Stan
library. The run was gated on the fresh `7ae4081078` GP acceptance in
`../evidence/gp-default/compiler-7ae408/`. The timed RK library is still the
earlier covariance build. These numbers therefore describe neither the new
compiler's output nor the portable C export.

Seven fixtures with three matched points each (21 points) were checked first.
Each backend reproduced its own accepted raw reference exactly, and inputs were
preserved bit-for-bit. Raw Stan and RK gradients still differ by up to 3.47e-3
(scaled 1.56e-5). RK differentiates finite Newton iterations, whereas upstream
uses the implicit-root gradient. No attribution or substitution enters the
timing or equality checks. Density differences, after the expected omitted
constant, are within 7.3e-12. Seven randomised rounds measured 8.0 seconds in
total. Stan was not recompiled, and no fits or chains ran.

| Fixture | RK++ LLVM (µs) | Stan native (µs) | Ratio |
|---|---:|---:|---:|
| `gp_off` | 16.5 | 4.8 | 3.41 |
| `stationary_matern32` | 31.1 | 6.5 | 4.79 |
| `default_GP_prior_settings` | 30.0 | 6.6 | 4.56 |
| `more_basis` | 42.1 | 6.4 | 6.56 |
| `SE_stationary_matern32` | 30.0 | 6.4 | 4.68 |
| `SE_one_basis_short_series` | 10.7 | 5.0 | 2.15 |
| `SE_length100_basis16` | 233.0 | 12.0 | 19.42 |

The values are medians per gradient. For an active GP, the cached Stan
constructor precomputes the basis matrix once, whereas this RK library
recomputes the sine basis on every gradient. Both paths are timed as they
execute. Scripts and receipts are byte-identical to the owner's run; the bridge
object and library are pinned by hash in `receipt.json` and are not included.

## GP basis staging timing

`gp-basis-staging/` times the current unified graph (`../evidence/gp-preprocessing/`)
on compiler `7ae4081078`, using Poisson cases. Three ordinary-Enzyme libraries
from that one graph are compared: the original model `12bdb394`, the factored
full density and the staged density that takes a prepared basis. These run
against the cached full native Stan library. The basis preparation call is timed
separately. The Stan constructor cost is whole-model and one-off, not isolated
basis timing.

All three RK libraries return exactly equal gradients at the 12 checked points.
Each backend reproduces its saved reference exactly. Raw Stan and RK gradients
still differ by up to 3.47e-3, from finite-Newton versus implicit-root
sensitivities. Measured time was 5.6 seconds, with no recompilation, fits or
chains.

| Fixture | Original (µs) | Full (µs) | Staged (µs) | Stan (µs) | Basis prep (µs) |
|---|---:|---:|---:|---:|---:|
| `gp_off` | 18.8 | 19.2 | 19.0 | 4.4 | 0.0 |
| `default_GP_prior_settings` | 29.0 | 31.1 | 26.8 | 5.9 | 0.9 |
| `more_basis` | 40.5 | 43.2 | 33.6 | 6.1 | 2.8 |
| `SE_length100_basis16` | 241.4 | 257.7 | 178.8 | 11.4 | 23.7 |

Staging removes up to 26% of the original gradient time, at length 100 with 16
basis functions. It still costs 4.3–15.7 times cached Stan. These absolute times
use the unified Poisson/NB2 graph and must not be compared with the
covariance-only library timed above.

## Compiler inlining and C export cost

`compiler-inlining/` keeps the owner's separate six-variant experiment. It
covers the baseline compiler `7ae4081078` and the closure-inlining compiler
`6f8890384f`, the final candidate `cec2f75896` being documentation-only. For
each compiler it times native LLVM and exported C from the old LLVM-CBE and
from the landed bit-count fix. All variants use the historical GP-default model
`65f8fac8` with five small fixtures. This experiment does not measure basis
staging and does not compare with Stan; see `compiler-inlining/cost/README.md`
for the full table. That README and the scripts beside it are preserved verbatim
from the original run. Where they say files are retained "here", or give
absolute paths, they refer to the owner's original workspace. This checkout
omits the compiled libraries and the generated C and LLVM IR.
`compiler-inlining/preservation.json` records their hashes and the durable
copy's location.

Inlining made native LLVM 2.48–3.53 times faster. With both changes, exported C
was 5.29–11.04 times faster than the baseline old-CBE C. The inlined C from the
new LLVM-CBE took 0.970–1.050 times the native LLVM time, within run
variability. Gradients from the old and new LLVM-CBE builds were byte-identical
for each compiler, and inputs were unchanged. `compiler-inlining/gp/` pins the
inlined compiler's fresh 23-fixture LLVM and C acceptance for that model.
`compiler-inlining/generic/` pins its 72-check generic recurrence acceptance.

## Static Enzyme activity

Timings of the current graph with static Enzyme activity are kept with their
acceptance evidence in `../evidence/gp-static-952fea/`. There, the staged
density takes 73.9 µs against 77.9 µs with runtime activity and 16.5 µs for
cached Stan, at length 100 with 16 basis functions. That run uses the inlining
compiler and a different Enzyme build, so its times are not comparable with the
staging table above.
