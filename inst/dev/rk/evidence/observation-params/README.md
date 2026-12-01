# Estimated overdispersion, day-of-week effect and reporting fraction

This increment extends the one authored model, `../../generated/primary.jl`,
with three parts of upstream `estimate_infections.stan`'s observation model.
Each is switched at run time, the same way upstream switches it. Each stage
is accepted on its own; this file records the stages accepted so far.

All checks are fixed-point evaluations. No fits, chains or sampler runs were
involved, and the cached upstream model (`.cache/rk/reference-model.rds`,
main `5f089a4d`, rstan 2.32.7 with StanHeaders 2.39.1) was evaluated with zero
chains.

## Model inputs

The new inputs follow `gp_squared_exponential`. Sizes and numeric settings,
prior parameters included, are run-time inputs.

| Input | Meaning |
|---|---|
| `params_lower`, `params_upper` | Bounds of upstream's estimated `params` vector, one entry per estimated parameter. An infinite bound selects Stan's one-sided or unbounded transform. |
| `prior_dist`, `prior_dist_params` | `params_lp`: 0 lognormal, 1 gamma (shape, rate), 2 normal; two values per parameter. Any other code gives an undefined (NaN) density, where upstream rejects. |
| `overdispersion_index` | 0 uses the fixed `reporting_overdispersion`; `k` uses estimated parameter `k`. |
| `week_effect`, `day_of_week` | Upstream's week length (1 turns the effect off) and each model day's position in the week, `1..week_effect`. |
| `obs_scale`, `fraction_observed`, `fraction_index` | Upstream's reporting-fraction switch, the fixed fraction, and 0 to use it or `k` to use estimated parameter `k`. |

The estimated parameters' unconstrained coordinates follow the GP block in
`q`, and the week coordinates follow them: `[log R_mean, initial infections,
log bp_sd, bp effects..., log alpha, rho, eta..., params..., week...]`. Each
parameter takes Stan's transform for
`vector<lower = params_lower, upper = params_upper>`, with its Jacobian, and
its `params_lp` prior. The likelihood uses `phi = 1 / dispersion^2` whether
the dispersion is fixed or estimated, as upstream does.

The `week_effect - 1` week coordinates are Stan's unconstrained
`simplex[week_effect]`. The reference's StanHeaders 2.39 transform is the
softmax of the isometric sum-to-zero transform (not the older stick-breaking
one); the model uses Stan's linear recurrence for it. Upstream gives the
simplex no explicit prior, so only the transform's Jacobian,
`sum(log x) + log(week_effect) / 2`, enters the density. After the reporting
delay, each day's expected reports are multiplied by
`week_effect * simplex[day_of_week[day]]`, as in upstream
`day_of_week_effect`; the model's `reports` include the effect, as upstream's
do.

With `obs_scale`, the seed infection is divided by the fraction, as in
upstream `generate_infections`, and the expected reports are multiplied by it
after the week effect, as in `scale_obs`. Renewal and the delay convolution
are linear in the seed, so the expected reports do not depend on the fraction;
with the fraction estimated, it enters the density only through its prior and
Jacobian. The infections trajectory is on the unscaled (all infections)
scale, as upstream's is. Only `q` is active.

## How it is checked (`stage.sh`)

1. `check_native.jl`: with every new input at its default, the current model
   is identical (`===`) to the previous accepted one (main `6e83aa7c`) at the
   30 combined NB2/GP points.
2. `emit.jl` emits the log-density cut as portable C++ with ReactiveKernels
   `b20a54ee` (0.1.444, RKDK 0.1.20), and records its ABI schema.
   `make_wrapper.py` writes the ordinary static Enzyme wrapper: `q` is
   `enzyme_dup`, every other argument `enzyme_const`, no runtime activity.
3. `build.sh`: a static Enzyme plugin for LLVM 21 with default options, then
   native LLVM. Stages 1-3 used libEnzyme `404f3acb` (plugin `4354bd1a`); the
   default is now `6290f193` (plugin `2a4a40ec`, see the rebuild below), and
   `ENZYME_PLUGIN` selects another build; portable C from the eight-patch LLVM-CBE (ReactiveKernels main
   `977826ec`, binary `7066cb08`), built with GCC 15.2 and Clang 21.1.
4. `make_reference.R` with `reference.R`: an independent R oracle (base R
   densities and transforms), fourth-order finite differences, and the cached
   Stan model. Each RK coordinate is checked to move exactly one Stan
   unconstrained coordinate by the same amount, which confirms the
   permutation and that every transform is Stan's own. Stan's absolute
   transform Jacobian (`adjust_transform` on minus off) is compared with the
   oracle's.
5. `check_compiled.py`: density against the oracle, gradient against finite
   differences and against Stan after attributing Stan's implicit-root growth
   derivative (as in `../combined-nb2-gp/`); three repeated calls with
   unchanged input bytes; malformed inputs (short `q`, breakpoints, bounds or
   prior values, an index past the parameters) return a nonzero status
   without writing, and the next call recovers. With every new input off, the
   30 combined points are compared bit for bit with their saved native
   outputs.

## Stage 1: estimated overdispersion

Eight configurations, three points each (`stage1/reference.json`): lower-bounded
with half-normal, lognormal and gamma priors; two-sided, upper-only and
unbounded transforms; GP on (Matérn 3/2, squared exponential, nonstationary
held forecast, 12 basis functions with weight 0.4) and off; empty observations;
and 100 days with 16 basis functions.

**Native LLVM: pass** (`stage1/llvm-results.json`, `stage1/receipt.json`).

- References: Stan minus oracle is constant within each configuration (spread
  at most 2.7e-12), and Stan's transform Jacobian equals the oracle's within
  9.7e-14.
- Density within 1.4e-12 of the oracle; gradient within 1.4e-8 (scaled) of
  finite differences. Raw Stan gradient differences reach 1.3e-3; the growth
  attribution explains them to 2.9e-9 absolute (6.2e-11 scaled).
- Repeats, input preservation and malformed-input recovery pass in every
  configuration.
- With the new inputs off, all 30 combined NB2/GP points reproduce their saved
  native values and gradients bit for bit (saved library `e2f6c84e`), and
  native Julia agrees exactly (`stage1/native-check.log`).
- Enzyme prints only the known mismatched-activity warnings for constant array
  lengths (`stage1/enzyme.log`; Enzyme todo `0rcdcjo`).

**Portable C: covered by stage 3.** The six-patch LLVM-CBE `c2a0d305` used
for this stage aborted on `llvm.is.fpclass.f64` (`stage1/cbe.log`): Clang
folds the guard in the reused `gamma(shape, rate).logpdf` kernel into that
intrinsic, already in the primal IR. The eight-patch CBE lowers it (snag
`ReactiveKernels:cran/snags/llvm-cbe-is-fpcl-9c792a3f`), and the stage 3 run
checks these points as portable C; the model and export flags are unchanged.

**Emission naming.** The evidence comes from a fresh-process `stage.sh` run.
An earlier emission of the same model inside a long-lived Julia session
differed only in four generated local names (numbered from the process's
earlier compilations); its library gave bit-identical values and gradients at
all 24 points. Both are in the durable copy.

## Stage 2: day-of-week effect

Five configurations, three points each, added to the stage-1 ones
(`stage2/reference.json`, 39 points in 13 configurations): weeks of 7, 3
and 2 days, with shifted day patterns; NB2 with fixed dispersion and Poisson;
GP on (Matérn 3/2, nonstationary held forecast, squared exponential over 100
days with 16 basis functions) and off; and empty observations.

**Native LLVM: pass** (`stage2/llvm-results.json`, `stage2/receipt.json`).

- References: in the week configurations Stan minus oracle has a spread of at
  most 4.5e-12, and Stan's absolute transform Jacobian equals the oracle's
  within 1.2e-13, which confirms the simplex constant `log(week_effect) / 2`.
  The perturbation check confirms the week coordinates are Stan's own.
- All 39 points: density within 1.4e-12 of the oracle, gradient within
  1.6e-8 (scaled) of finite differences, Stan attribution residual at most
  2.9e-9 absolute; the stage-1 points are re-accepted on the new model.
- Malformed inputs now also include a short `day_of_week` and a day past the
  week; each returns a nonzero status without writing, and the next call
  recovers.
- With every new input off, the 30 combined points stay bit-identical to their
  saved native outputs, and native Julia is identical to the previous model.

**Portable C: covered by stage 3**, as for stage 1 (`stage2/cbe.log` is the
six-patch CBE's abort).

## Stage 3: reporting fraction, and all three together

Six configurations, three points each, added to the earlier ones
(`stage3/reference.json`, 57 points in 19 configurations):

- a fixed fraction of 0.4 with Poisson observations and the GP on;
- an estimated fraction on (0, 1) with a normal prior (NB2, squared
  exponential GP) and with a lognormal prior (GP off);
- all three components together with the GP, breakpoints, reporting delay and
  NB2: estimated dispersion and fraction plus a 7-day week, in both orders of
  the two estimated parameters (one with gamma and lognormal priors and a
  shifted week), and over 100 days with 16 basis functions.

**Native LLVM: pass** (`stage3/llvm-results.json`, `stage3/receipt.json`).

- References: Stan minus oracle has a spread of at most 3.2e-12 in the new
  configurations, and the transform Jacobians agree within 7.8e-14.
- All 57 points: density within 1.4e-12 of the oracle, gradient within 1.6e-8
  (scaled) of finite differences, Stan attribution residual at most 2.9e-9
  absolute (9.1e-11 scaled); stages 1 and 2 are re-accepted on the final model.
- Malformed inputs now also include a fraction index past the parameters;
  each returns a nonzero status without writing, and the next call recovers.
- With every new input off, the 30 combined points stay bit-identical to their
  saved native outputs, and native Julia is identical to the previous model.

**Portable C: pass** (`stage3/observation-c-gcc-results.json`,
`stage3/observation-c-clang-results.json`). The eight-patch CBE lowers the
whole cut (`stage3/cbe.log` is empty).

- GCC 15.2 and Clang 21.1 give values and gradients equal to native LLVM bit
  for bit at all 57 points, so every stage-1 and stage-2 point is now also
  checked as portable C. Each build also passes the repeats, input
  preservation, malformed-input recovery and the 30-point bit-identical
  regression.
- GCC prints no warnings (one note on a vector parameter ABI,
  `stage3/gcc-build.log`). Clang prints 396: 394 `-Wparentheses-equality` on
  the CBE's doubled parentheses and 2 `-Wincompatible-library-redeclaration`
  for its `memset` and `memcpy` declarations
  (`stage3/clang-build-summary.txt`; the full log is in the durable copy).
- Largest stack frame: 14,880 bytes with GCC (`augmented_epinow2_observation`),
  5,640 with Clang.

**Generated IR differs between runs.** The static Enzyme pass gives a
different `enzyme.ll` on each run from the same `primal.ll`, so this run's
`enzyme.ll`, optimised IR and native library hashes (`receipt.json`) differ
from the stage's first run (`enzyme.ll` `1308c456`, library `967a87cf`), while
the values and gradients are bit-identical. With address randomisation off,
two runs are identical, so the output order follows heap addresses. This is
reported to Enzyme as snag `static-enzyme-pl-f03e0cba`, with the reproduction
in `/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/obs-params/enzyme-determinism`.

Final model: `primary.jl` `cdb0adb9`, emitted C++ `a4c19e4f`.

## Rebuild with libEnzyme 6290f193

`stage3-enzyme-6290f193/` builds the same emission (`a4c19e4f`, ReactiveKernels
`b20a54ee`) with libEnzyme `6290f193` at default options. That build packs
reverse caches for loops without a trip count (Enzyme decision `18xkjgn`).
Everything else is as for stage 3.

**Pass.** Values and gradients equal the landed stage 3 results bit for bit at
all 57 points, natively and as GCC and Clang C, and the 30-point regression
stays bit-identical (`stage3-enzyme-6290f193/comparison-with-stage3.txt`).
Enzyme's output text differs between runs (snags `enzyme-plugin-de-611083fc`
and `static-enzyme-pl-f03e0cba`), so the rebuild is compared with the accepted
build by its outputs, not by IR or library hash.

- `realloc` calls per gradient fall from 2,847 to 402 at 100 days with 16
  basis functions, and from 384 to 241 at 15 days with the GP off. The warm
  gradient is 0.55 to 0.86 times as long as with `404f3acb`
  (`benchmark/README.md`).
- GCC now prints two `-Wstringop-overflow` warnings, on the `memcpy` of the new
  cache-growth code (`stage3-enzyme-6290f193/gcc-build.log`). Clang's warnings
  are unchanged.

## Not covered

Uncertain delays, truncation, accumulated reporting, population adjustment,
back-calculation, further GP kernels and the `rkgpeval` package update are
outside this increment. An estimated dispersion has a derivative only through
`q`, which now includes it; no other data input is active.

## Files

Scripts are in this directory; each stage directory keeps the emission and
build receipts, the logs (`stage.log` is the driver's output), the references
and the results. `write_receipt.py` writes each stage's `receipt.json`. The emitted C++,
the IR and the libraries are not kept here; `receipt.json` pins them by hash,
and the full run is in
`/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/obs-params/<stage>`.
`julia_inputs.py` converts reference points into a Julia include file for the
native check. `rmath-bridge.c` binds Enzyme's `digamma` call to R, as in
`../combined-nb2-gp/`.
