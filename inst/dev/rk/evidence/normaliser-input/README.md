# Prepared count-normaliser layout

The observation log-likelihood now keeps only its parameter-dependent kernel
(`logkernel`). The weighted count normaliser `-log(y!)`, which reads only data,
is its own recipe, `count_log_normaliser`, and the package generator emits it
as a third data-only cut beside `gp_basis`. The density (`gp_staged`) takes the
prepared basis and the prepared normaliser, so it no longer sums `lgamma` over
the observations on every gradient. Native Stan's sampling density drops this
constant altogether.

`stage_gate.sh` staged this layout from model `a8c18613` with RK 0.1.532
(`21238e52`), native Enzyme `9b12ed29` and the recorded LLVM-CBE, built it with
clang from the optimised IR, compiled the generated bridge and Rcpp exports
against R's and Rcpp's headers, and compiled `rk_model_abi.h` together with the
exported kernel, so a prototype that disagrees with the kernel fails (checked
with a deliberately wrong prototype). `gate_normaliser_input.py` then compared
it at the 354 retained developer points with the accepted developer reference
and with the same RK/Enzyme generation in the basis-input layout.

- **Gradients:** bit-identical to the basis-input layout at all 354 points.
  They therefore differ from the accepted developer library in the last bits
  at the same 191 points as before (maximum scaled error 8.2e-14).
- **Values:** the sum is regrouped, so values change by rounding only: 54 of
  354 are identical to the basis-input layout and the largest scaled
  difference is 5.3e-15 (tolerance 1e-13).
- **Normaliser cut:** agrees with an independent Python sum of
  `obs_weight * -lgamma(y + 1)` to 3.8e-16 scaled at every point.
- **Trajectories:** all 2,478 calls are bit-identical, in status, length and
  value, to the basis-input layout's.
- No nonzero status, repeat difference or input mutation.
- Generated C: 24,770,720 bytes (basis-input layout: 24,862,095). The clang
  build took 67 seconds at load 14-34 with 419 MB peak memory and no warnings.

## Timing

`timing/` holds the drivers and results summary. A copy of the earlier
benchmark bridge, `bench_bridge.c`, gains a `prepared` cut that calls
`count_log_normaliser` once per data set and passes the value to the density;
its full-cut symbols are now needed only for the `full` cut. Thirteen
interleaved repeats of five rounds ran at load 31-33, with every gradient
checked against the accepted results and Stan against rstan before timing.
`paired-ratios.txt` gives each configuration's median paired ratio with a
distribution-free 95% interval:

| Configuration (observations) | prepared ÷ basis-input | basis-input ÷ earlier layout (control) | prepared RK/Stan |
| --- | --- | --- | --- |
| 15 days, GP off, Poisson (12) | 0.970 (0.927-1.015) | 1.013 (0.968-1.034) | 1.81 |
| 15 days, Matérn, NB2 (12) | 1.002 (0.971-1.038) | 0.963 (0.918-1.033) | 1.50 |
| 100 days, composed delays (80) | 0.875 (0.849-0.933) | 0.992 (0.974-1.030) | 1.54 |
| 100 days, accumulated reports (11) | 0.970 (0.937-1.033) | 0.997 (0.935-1.053) | 1.61 |

The control pair has identical density code, so its intervals spanning 1 show
that separate compilation adds no resolvable bias. The prepared normaliser is
resolvably faster with 80 observations; with 11-12 observations the expected
1-3% is within this load's resolution.

Exact allocation counts per gradient (`timing/alloc.json`): `malloc` falls by
8 and `free` by 7 in every configuration (for example 244 to 236 and 359 to
352 at 100 days with composed delays); `realloc` changes by +4 or -1.

`receipt.json` records the gate summary, generated-file and tool hashes and
the run receipts. No package was installed and no fit or chain ran. The
per-point gate results, the library and the raw timings are retained on
gordito under `~/scratch/kb-agent-artifacts/EpiNow2-rk/normaliser-input/`.
