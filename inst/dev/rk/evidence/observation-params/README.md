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
do. Only `q` is active.

## How it is checked (`stage.sh`)

1. `check_native.jl`: with every new input at its default, the current model
   is identical (`===`) to the previous accepted one (main `6e83aa7c`) at the
   30 combined NB2/GP points.
2. `emit.jl` emits the log-density cut as portable C++ with ReactiveKernels
   `b20a54ee` (0.1.444, RKDK 0.1.20), and records its ABI schema.
   `make_wrapper.py` writes the ordinary static Enzyme wrapper: `q` is
   `enzyme_dup`, every other argument `enzyme_const`, no runtime activity.
3. `build.sh`: libEnzyme `404f3acb` (plugin `4354bd1a`), LLVM 21, then native
   LLVM; portable C from the six-patch LLVM-CBE `c2a0d305`, built with GCC
   15.2 and Clang 21.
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

**Portable C: blocked.** LLVM-CBE aborts on `llvm.is.fpclass.f64`
(`stage1/cbe.log`). Clang folds the guard in the reused
`gamma(shape, rate).logpdf` kernel into that intrinsic, already in the primal
IR; the earlier graph never used `gamma`. A six-line module reproduces it. This
is reported to the CBE's owner as snag
`ReactiveKernels:cran/snags/llvm-cbe-is-fpcl-9c792a3f`; the model and export
flags are unchanged.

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

**Portable C: blocked** by the same LLVM-CBE gap as stage 1 (`stage2/cbe.log`).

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
