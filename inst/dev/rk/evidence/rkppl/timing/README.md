# Timing the package's compiled gradient against native Stan

The warm gradient of the installed package's compiled density
(`epinow2_lp_gradient`, the RK 0.1.575 / static Enzyme `8d0630fb` emission
vendored in `src/`) timed against native Stan and against the earlier
generated kernel, at the four configurations every earlier timing used. No
fits, chains or Stan compilation: the timing bridge is the only thing
compiled.

The scripts here read the interface of that kernel, which the package no longer
ships: rerun them at commit `d89cef75`.
[`time_gradient.R`](../../brm/time_gradient.R) times the current one.

## How

- `bench_bridge.c` includes the package's generated R bindings
  (`src/rk_bindings.c`) for their input reader, so the input record is built
  exactly as the package builds it. It is linked against the installed
  `EpiNow2.so`, and `benchmark.R` loads the package first, so the timed code
  is the shipped binary (SHA-256 `5b01bf7b…`, the library the installed
  checks of `inst/dev/rk/package/README.md` passed).
- Backends, in randomised interleaved rounds of calibrated ~20 ms batches:
  - `RK_package`: `epinow2_lp_gradient` in a C loop, the input record read
    once per batch, as an emitted sampler calls it;
  - `RK_package_call`: one call of the package's R binding
    `.rk_epinow2_lp_gradient` per gradient, as an R caller pays;
  - `RK_earlier`: the earlier generated kernel's last build (model
    `a8c18613`, RK 0.1.541, static Enzyme `d446e665`, prepared normaliser)
    through its own bridge (`../../normaliser-input/timing/bench_bridge.c`);
  - `Stan_native`: the cached native Stan harness (`log_prob_grad<true,
    true>`, compiled by `Rcpp::sourceCpp` with R's default flags) in a C++
    loop;
  - `Stan_call`: the same harness, one R call per gradient.
- Before timing, every configuration's package value and gradient bits must
  equal the installed check's record (`developer-bits.json`), Stan must
  equal rstan's recorded gradient within 1e-9, and every batch's checksum
  must equal the one the recorded gradients give.
- `run_timing.sh OUT [REPEATS]` builds the bridge and runs REPEATS
  processes of five rounds each, then counts allocation calls per gradient
  with an `LD_PRELOAD` interposer (3,000 gradients, two repeats must
  agree). `run_binding.sh OUT [REPEATS]` splits `RK_package_call` into its
  parts (below). `pool.py OUT` pools the paired per-round ratios with
  distribution-free 95% intervals for the median and writes `pooled.json`.
  `paths.sh` holds the inputs both drivers use.

## Run

Gordito, 9 December 2026, worktree `e4881de7` (the tree landed as
`636d4b43`), R 4.5.2, gcc 15.2, rstan 2.32.7 with StanHeaders 2.39.1. Thirteen
timing repeats (65 paired rounds per configuration) at a 1-minute load of
44–55 on 32 CPUs, then three binding repeats at load 52–54. Every check
passed in every process: the package bit-identical to its record, Stan equal
to rstan, the earlier kernel within 2.5e-13 scaled of the package. The load
was above the CPU count throughout, so absolute microseconds are inflated;
only the paired ratios are comparable across runs. `results/pooled.json` and
`results/alloc.json` are this run's; every process's `results.json` and
`binding.json`, the log and the bridge are on gordito under
`~/scratch/kb-agent-artifacts/EpiNow2-rk/rkppl-timing-20261209/`. The 13
repeats ran from `run_timing.sh` before its inputs moved to `paths.sh`, with
the same commands; one repeat of the current driver passed every check
afterwards.

## Results

Median of the 65 paired per-round ratios, with its 95% interval:

| Configuration (parameters) | package ÷ Stan | earlier ÷ Stan | package ÷ earlier | package µs | Stan µs |
| --- | --- | --- | --- | --- | --- |
| 15 days, GP off, Poisson (5) | 1.55 (1.48–1.59) | 1.44 (1.41–1.52) | 1.06 (1.02–1.09) | 11.1 | 7.3 |
| 15 days, Matérn 3/2, NB2 (11) | 1.43 (1.37–1.51) | 1.23 (1.14–1.30) | 1.14 (1.05–1.20) | 14.6 | 10.4 |
| 100 days, composed delays (31) | 1.33 (1.26–1.39) | 1.50 (1.45–1.58) | 0.87 (0.81–0.93) | 36.5 | 27.3 |
| 100 days, accumulated reports (36) | 1.25 (1.20–1.32) | 1.55 (1.49–1.64) | 0.82 (0.78–0.84) | 30.4 | 24.4 |

- **The compiled gradient** costs 1.25–1.55 times native Stan's. Against
  the earlier hand-written kernel, the single `@rkppl` program is 13–18%
  faster at 100 days and 6–14% slower at 15 days.
- **Allocation calls per gradient** (`results/alloc.json`, exact): the
  package makes 166, 237, 250 and 302 `malloc` and 6, 6, 66 and 49
  `realloc` (the earlier kernel: 133, 146, 209 and 251 `malloc`; 68, 68,
  152 and 133 `realloc`). The fewer `realloc`s are libEnzyme's later
  packed caches; the extra `malloc`s are the program's own arrays. Adopting
  libEnzyme's caller-owned pool is ReactiveKernels:cran todo `0kzgefq`.

## The R binding's per-call cost

One call of the package's R binding costs 53–68 µs more than the gradient
in the C loop: `RK_package_call ÷ Stan_call` is 3.2–5.6, against 1.25–1.55
for the compiled loops. `run_binding.sh` timed its parts, in the same
interleaved rounds (median µs per call, 15 rounds each):

| Configuration | gradient | reader | empty R call | rest | binding call |
| --- | --- | --- | --- | --- | --- |
| 15 days, GP off, Poisson | 9.9 | 44.1 | 1.1 | 8.0 | 60.3 |
| 15 days, Matérn 3/2, NB2 | 14.2 | 44.5 | 1.2 | 5.2 | 62.4 |
| 100 days, composed delays | 30.2 | 45.6 | 1.4 | 15.9 | 94.8 |
| 100 days, accumulated reports | 27.1 | 44.9 | 1.2 | 15.8 | 88.6 |

- **reader** (`RK_read`): the generated input reader alone, in a C loop.
  It finds each of the entry's 95 inputs by a linear `strcmp` scan of the
  input list's names and copies every integer input into an `int64_t`
  buffer, on every call.
- **empty R call** (`R_call_floor`): a `.Call` taking the same list and
  returning a result shaped like the binding's.
- **rest**: the binding call less the other three, within each round.

Almost all of the reader's time is the name lookup. `read_split.R` reads
the same inputs as an unnamed list in the entry's order, which RK's binding
documentation also accepts: 2.8 µs instead of 36.9 µs at 15 days, 6.8 µs
instead of 44.3 µs at 100 days (seven interleaved rounds of 20,000 reads,
load about 52). The entry's input order is written only into the generated
C, so the package cannot build that list without restating it.

The reader, not the gradient, dominates an R caller's cost. The package's
R glue (`R/rk.R`) holds the prepared inputs as an R list and passes them on
every call, as RK's generated bindings require.
