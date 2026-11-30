# Bounded GP compiler/export cost comparison

PASS. Same historical EpiNow2 GP model `65f8fac82fdb575ab286a752da89aa89d10a054dc5272108f21046b5c08a7fd1`, baseline compiler `7ae408107889ecb40032862bac8bf0cc025d7ae7` versus closure-inlining compiler `6f8890384fd00987f0d50b26cf51f510434e2efb`.

Both exact existing post-AD optimized LLVM files were exported with landed LLVM-CBE binary SHA256 `f7ca46116c34a91f532dc01608858791583c442576396a8a565732e34f1d3319` (landing `05022519b071d6dae99a474ce31a94a25f34123e`). Both new C files compiled unchanged with GCC 15.2.0, `-std=c17 -O2 -fPIC -shared -lm`. Four existing native/old-CBE libraries were copied byte-for-byte. No model, AD, Stan or Julia compilation; no kernel C/IR edits, fits, or chains.

Median warm gradient time, microseconds:

| Fixture | Baseline LLVM | Baseline old CBE | Baseline new CBE | Inline LLVM | Inline old CBE | Inline new CBE |
|---|---:|---:|---:|---:|---:|---:|
| gp_off | 16.187 | 53.143 | 48.594 | 4.582 | 10.586 | 4.813 |
| default_GP_prior_settings | 26.882 | 64.760 | 56.736 | 9.174 | 17.952 | 8.901 |
| stationary_matern32 | 25.540 | 68.517 | 54.936 | 9.502 | 16.635 | 9.875 |
| more_basis | 33.442 | 73.811 | 67.239 | 13.494 | 24.431 | 13.961 |
| extended_held_forecast | 32.195 | 77.782 | 63.163 | 10.781 | 22.374 | 11.106 |

On these five small existing layouts, inlining improved native LLVM medians 2.48–3.53×. The landed bit-count fix improved already-inlined exported C 1.68–2.20×. Combined, baseline old-CBE C to inlined new-CBE C improved 5.29–11.04×. Inlined new-CBE C took 0.970–1.050× the corresponding native LLVM time; these differences are within the observed run variability, not evidence that C is consistently faster or slower.

Raw gradient parity was checked without transformation, component exclusion or derivative substitution. Old/new CBE gradients were byte-identical for each compiler on all five fixtures. Across compiler/native-C variants, tiny floating-point differences remain (maximum absolute difference 1.4211e-14); bitwise equality across all six variants is not claimed. Each variant repeated exactly and retained byte-identical gradients and values after timing. All q and bound-input bytes were checked before and after each batch; no mutation. Existing manual-R density and finite-difference diagnostics also passed unchanged.

Timing used seven randomized complete rounds across all 30 fixture/backend pairs, calibrated to approximately 50 ms per native C batch. A fixed existing q and bound data were reused per fixture. Native C loops include normal per-gradient numerical preprocessing, allocation, and checksum accumulation. Construction, loading, validation, warmup, pilots, input snapshots and reference checksum calculation are excluded. Actual total measured batch time was 11.016 s; one bounded timing-token run exited 0 in 18.49 s.

Shared host gordito: load at token grant 17.13/23.78/29.20, release 15.70/23.03/28.84, 32 logical CPUs, 16 cores, one-CPU run cap. Random interleaving reduces drift; this is a bounded workload-specific comparison on a loaded host. Per-round wall/CPU measurements, ranges and IQRs are retained. This does not measure GP basis staging or compare with Stan.

Evidence: `receipt.json` (source/tool/library hashes before and after, exact commands), `results.json` (raw gradients/bytes, checksums, input ownership and every timing), `analysis.json` (derived ratios), `benchmark.log`, and `run.log`. All six `.so` variants and both unmodified new-CBE `.c` outputs are retained here. The only authored C is thin historical-ABI data binding/batching glue adapted from `gradient-benchmark/gp-covariance-benchmark/gp_bridge.c`, with its later covariance Boolean removed and native clocks added.

Command: `kb-acquire-compute-token --here=timing --fast 600 --why "Compare unchanged GP gradients across baseline and inlined compilers with old and landed bit-count CBE exports" -- bash /home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran/inline-next/cost/run.sh`
