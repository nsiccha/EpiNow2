# Later increments: delays, population, back-calculation, priors

This increment replaces the shared model's two fixed PMFs
(`generation_pmf`, `reporting_pmf`) with upstream `estimate_infections`'s
delay data: nonparametric components in one ragged vector, combined per
delay type by `get_delay_rev_pmf`. The model is the one authored graph,
`../../generated/primary.jl`. Each stage is accepted on its own; this file
records the stages accepted so far. Parametric delays (`delay_types_p`)
followed in four further stages, all accepted: lognormal, gamma, Weibull,
then mixed with everything else ("Parametric stage 1" to "Parametric stage
4"). Population adjustment (upstream's `use_pop`, susceptible depletion in the
renewal equation) came next ("Population stage 1"), then back-calculation
(upstream's `estimate_r = 0`, "Back-calculation stage"), then both with every
earlier component ("Combined stage"), then the GP's alpha and rho through
upstream's generic parameters ("GP prior stage 1"), the R0 prior on R[1]
("R0 prior stage") and the Matérn 1/2 and 5/2 kernels ("Matérn stage"), then
those with everything earlier ("Second combined stage"), with the same
drivers.

All checks are fixed-point evaluations. No fits, chains or sampler runs were
involved, and the cached upstream model (`.cache/rk/reference-model.rds`,
main `5f089a4d`, rstan 2.32.7 with StanHeaders 2.39.1) was evaluated with zero
chains.

The [fixed-header periodic comparison](periodic-bessel-fixed/README.md)
subsequently verifies all 33 periodic points with the published Stan Math
Bessel repair. Its reference passes without the Bessel exception; the
historical references using the original installed header retain it.

## Model inputs

Six inputs replace `generation_pmf` and `reporting_pmf`, with upstream's names
and meanings. Sizes are run-time inputs.

| Input | Meaning |
|---|---|
| `delay_np_pmf`, `delay_np_pmf_groups` | All nonparametric components in one vector; component `k` is `delay_np_pmf[groups[k]:(groups[k + 1] - 1)]`. |
| `delay_types_groups`, `delay_types_id` | Delay type `d` is the list of components `delay_types_groups[d]:(delay_types_groups[d + 1] - 1)`; entry `c` of that list names segment `delay_types_id[c]`. A segment may appear in several types, or twice in one. |
| `delay_id_generation_time` | The generation time's delay type. |
| `delay_id_reporting` | The reporting delay's type; 0 means no reporting delay. As upstream, any nonzero value selects a type. |
| `delay_id_truncation` | The truncation delay's type (stage 3); 0 means none. As upstream, any nonzero value selects a type. |
| `any_accumulate`, `accumulate` | Accumulated reporting (stage 4), upstream's names: with `any_accumulate`, a nonzero `accumulate[i]` adds day `i`'s observed reports to day `i + 1`. |
| `delay_np_est_groups`, `delay_np_est_alpha`, `delay_np_est_pos` | Estimated nonparametric delays (stage 2). Estimated delay `i` has the raw values `groups[i]:(groups[i + 1] - 1)`, each with gamma shape `alpha[j]`, written to `delay_np_pmf` at position `pos[j]`. `[1]`, empty and empty switch them off. |
| `delay_types_p` | Per component: nonzero makes `delay_types_id[c]` a parametric delay instead of a segment. All zeros switch parametric delays off. |
| `delay_max`, `delay_dist` | Per parametric delay: its maximum (the PMF has `delay_max + 1` entries) and family (1 lognormal, 2 gamma, 3 Weibull). |
| `delay_params_lower`, `delay_params_mean`, `delay_params_sd`, `delay_params_groups`, `delay_weight` | Parametric delay `d` owns parameters `groups[d]:(groups[d + 1] - 1)`, each with a lower bound and a normal prior (mean, sd; sd 0 leaves it out), weighted by `delay_weight[d]`, as upstream's `delays_lp`. Empty, empty, empty, `[1]` and empty switch them off. |
| `use_pop` | Population adjustment (population stage 1), upstream's name: 0 none, 1 on the last `future_time` days, 2 on every day. 0 switches it off. |
| `pop`, `pop_index` | The population: the fixed value `pop`, or the estimated parameter `params[pop_index]` when `pop_index` > 0, as `fraction_observed` and `fraction_index`. |
| `pop_floor`, `future_time` | Upstream's names: the floor of the susceptibles, and with `use_pop = 1` the number of final days on which depletion applies. |
| `estimate_r` | Upstream's name: 1 estimates Rt and runs the renewal equation, 0 back-calculates the infections. 1 switches back-calculation off. |
| `backcalc_prior`, `shifted_cases` | Back-calculation, upstream's names: 0 the noise alone, 1 the shifted cases times the noise, 2 a random walk from the first shifted case; `shifted_cases` has one entry per day, seeding included. |
| `rt_half_window`, `growth_method`, `delay_params_sample` | Generated quantities only: `gen_R`'s smoothing half-window, the growth rate's method (0 infections, 1 infectiousness), and the delay parameters upstream draws for `gen_R`'s generation time. |
| `alpha_estimated`, `alpha_value`, `alpha_lower`, `alpha_upper`, `alpha_prior_dist` | The GP magnitude as upstream's `get_param`: estimated, with Stan's bound transform and a prior family (0 lognormal, 1 gamma, 2 normal) whose two parameters are `alpha_prior_mean` and `alpha_prior_sd` in upstream's order, or fixed at `alpha_value` with no coordinate and no prior. `true`, -, 0, `Inf` and 2 (half-normal) are the earlier behaviour. |
| `rho_estimated`, `rho_value`, `rho_prior_dist` | The same for the length scale, with the existing `rho_lower`, `rho_upper` and `rho_prior_meanlog`, `rho_prior_sdlog` as bounds and prior parameters. `true`, - and 0 (lognormal) are the earlier behaviour. |
| `rt_prior_dist`, `rt_prior_lower`, `rt_prior_upper` | Upstream's R0 prior on `R[1]` (`init_priors_lp`): the family, with `rt_meanlog` and `rt_sdlog` as its two parameters, truncated to the bounds. 0, 0 and `Inf` are the earlier behaviour. |
| `gp_type`, `nu` | Upstream's kernel selection, replacing `gp_squared_exponential` (Matérn stage): 0 the squared exponential, 2 the Matérn of order `nu` (0.5, 1.5 or 2.5); anything else gives a NaN density. Earlier data map `gp_squared_exponential = true` to 0 and `false` to 2 with `nu = 1.5`. |

A child kernel, `composed_delay_pmf`, convolves one type's components in
order, starting from the first, as upstream `get_delay_rev_pmf` does. The
model calls it for the generation time and for the reporting delay, and RK
splices its graph into the model's at each call. The generation time is then
left-truncated, renormalised and reversed, and the reporting delay reversed,
as before.

Estimated delays follow upstream's `combine_np_pmf` and `delays_np_lp`. Each
raw value has one unconstrained coordinate, appended to `q` after the week
coordinates: `raw = exp(q[k])`, with the log transform's Jacobian and a
`gamma(alpha, 1)` prior. Within each estimated delay the raw values are
normalised to sum to one (a Dirichlet draw) and replace `delay_np_pmf` at their
positions. Every other entry, structural zeros included, stays fixed. The
combined vector then feeds the composition above, so an estimated component can
be convolved with fixed ones or used in both delay types.

Truncation follows upstream's `truncate_obs`. The observed window is the
first `n_centre` days of the expected reports (upstream's `ot`; later days are
the forecast). The truncation type's composed PMF is cumulatively summed and
reversed, and the window's last `min(n_centre, length)` days are multiplied by
its last entries. This happens after the week effect and scaling, as upstream
orders it. The likelihood reads these observed reports (`obs_reports`), as
upstream's `report_lp` does. Without truncation they equal the first
`n_centre` expected reports, so a case time past `n_centre` is out of range, as
upstream's is.

Accumulation follows upstream's `accumulate_reports`, after truncation. For
each day `i` of the observed window but the last, in order, a nonzero
`accumulate[i]` adds day `i`'s observed reports to day `i + 1`, so runs of
accumulated days chain into the next reported day.

Parametric delays follow upstream's `discretised_pmf`: the delay is
censored by a uniform primary window of one day
(`primarycensored_sone_pmf_vectorized` with `L = 0`, `D = delay_max + 1`),
from the closed-form terms of each family (`primarycensored_*_uniform_terms`),
combined with Stan's `log_sum_exp` and `log_diff_exp` edge cases, and
renormalised at `delay_max + 1`. The lognormal terms keep upstream's
`lognormal_lcdf_underflows` guard. The gamma terms use the gamma law's log CDF
and, as upstream, `log P(shape + 1, rate t)` as the `log_diff_exp` of
`log P(shape, rate t)` and the log of `(rate t)^shape e^(-rate t) /
Gamma(shape + 1)`, with RKDK's `loggamma` (its derivative binds `digamma` to
R's through `rmath-bridge.c`). The Weibull terms use the Weibull law's log
CDF and upstream's `log_weibull_g`, `log P(1 + 1/shape, (t/scale)^shape) +
lgamma(1 + 1/shape)`, with that `log P` as the rate-one gamma law's log CDF.
An unknown family gives a NaN PMF. Each
parameter has one coordinate appended to `q` after the estimated-delay
coordinates: `delay_params = lower + exp(q[k])` with its log Jacobian, or the
coordinate itself when the lower bound is `-Inf`, as Stan's lower-bound
transform. The parametric PMFs follow the nonparametric segments in the one
vector `composed_delay_pmf` reads, whose nonparametric part ends where
`delay_np_pmf_groups` says.

Population adjustment follows upstream's `renewal_infections`
(`inst/include/epinow2/renewal_infections.hpp`, which has a hand-written
adjoint). The infections scan carries the cumulative infections so far, seeds
included. On a day `t` with depletion (every day with `use_pop = 2`, and with
`use_pop = 1` the days after `n_time - future_time`), the susceptibles are
`S = fmax(pop_floor, pop - cumulative)` and the new infections are
`S * fmax(0, 1 - exp(-R_t * infectiousness / S))`. Each `fmax` takes its second
argument, with its gradient, when that is at least the first, as upstream's
adjoint does. With valid data (`pop_floor` >= 0) `S` is never negative, so
the second `fmax` always passes `1 - exp(-a)` through. The seed is divided by
the fraction observed before the renewal, as upstream's `generate_infections`
does; depletion makes the renewal nonlinear in the seed, so the order matters.
The recipe `R_adj` is upstream's generated quantity of the same name,
`calculate_Rt(infections, seeding_time, gt_rev_pmf, 0)`: each day's infections
over `1e-5` plus its infectiousness, the lag-zero term included. It is a WANT
cut of the same graph and does not enter the density.

Back-calculation follows upstream's `estimate_r = 0` path. `q` has no
`R_mean` and `initial_infections` coordinates; breakpoint effects, if any,
keep their coordinates and `bp_sd` its Jacobian but no prior, since upstream
skips `rt_lp`, and there is no initial-Rt prior. The GP noise covers every day
including seeding (upstream's `setup_noise`), and the infections are
`deconvolve_infections`': `1e-5` plus `shifted_cases` without the GP
(upstream's `fixed`), and otherwise `1e-5` plus the noise's exponential, times
`shifted_cases` for `backcalc_prior = 1`, or for `backcalc_prior = 2` a random
walk that multiplies the previous day by it. The same infections scan carries
both paths. The reports, week effect, scaling, truncation and accumulation are
unchanged, and the generation time no longer enters the density.

Three further WANT cuts are upstream's generated quantities. `gen_R` is
`calculate_Rt` with the `rt_half_window` smoothing, over a generation time
rebuilt from `delay_params_sample` (upstream draws these with
`normal_lb_rng`); it exists only with back-calculation, through a lazy arm, so
the Rt path never reads `delay_params_sample`. `r` is `calculate_growth` over
the Rt path's generation time or that rebuilt one: the log differences of the
infections (`growth_method = 0`), or of `1e-5` plus the log infectiousness,
shifted back by the mean generation time rounded half away from zero, with NaN
for the last days (`growth_method = 1`). The parametric PMF, the
generation-time reversal and `calculate_Rt` are child kernels
(`parametric_delay_pmf`, `rev_generation_pmf`, `cori_rt`), each called where
the model needs it, so the density's computations are unchanged.

Earlier data map to one component per type: `delay_np_pmf = [generation_pmf;
reporting_pmf]`, two segments and two types (one type and
`delay_id_reporting = 0` when `reporting_pmf` is empty). The model computes
exactly the same numbers from that layout as before.

## How it is checked (`stage.sh`)

1. `check_native.jl`: every earlier accepted point gives values and
   gradients identical (`===`) to the previous stage's model, with the new
   inputs switched off. Points in the earlier inputs are first mapped to the
   one-component layout. Stage 1 compares with `4137bc5f` (the last commit with
   model `cdb0adb9`) at the 30 combined NB2/GP points and the 57 observation
   points; stage 2 compares with `18931e90` (stage 1) at those and the 18
   stage-1 points; stage 3 compares with `cbc90c46` (stage 2) at those and the
   33 stage-2 points; stage 4 compares with `713a75a8` (stage 3) at those and
   the 51 stage-3 points. Parametric stage 1 compares with `f02c6489` (the
   GP coefficients formed once, `../gp-coefficients/`) at those and the 63
   stage-4 points; parametric stage 2 compares with `75a6fc1d` (stage 1) at
   those and the 15 lognormal points (165 in all); parametric stage 3 compares
   with `20c99af4` (stage 2) at those and the 15 gamma points (180 in all);
   parametric stage 4 compares with `dc01db3c` (stage 3) at those and the 15
   Weibull points (195 in all); population stage 1 compares with `b897c62d`
   (parametric stage 4) at those and the 15 mixed points (210 in all); the
   back-calculation stage compares with `60fa919f` (population stage 1) at
   those and the 15 population points (225 in all); GP prior stage 1 compares
   with `284ef909` (the combined stage, landed as `7e697fa3`) at those and the
   36 back-calculation and combined points (261 in all); the R0 prior stage
   compares with `c9c4483e` (GP prior stage 1) at those and the 18 GP prior
   points (279 in all), within 1e-15 (scaled), as that stage says why; the
   Matérn stage compares with `a40e5838` (the R0 prior stage) at those and
   the 15 R0 prior points (294 in all), with earlier data's
   `gp_squared_exponential` mapped to `gp_type` and `nu`; the second combined
   stage compares with `78609e9e` (the Matérn stage) at those and the 15
   Matérn points (309 in all).
2. Emission, the static Enzyme wrapper and the builds reuse
   `../observation-params/` (`emit.jl`, `make_wrapper.py`, `build.sh`):
   ReactiveKernels `b20a54ee` (0.1.444, RKDK 0.1.20), libEnzyme `6290f193`
   (plugin `2a4a40ec`) with default options, native LLVM, and portable C from
   the eight-patch LLVM-CBE (`7066cb08`) built with GCC 15.2 and Clang 21.1.
   The parametric, population and back-calculation stages use
   ReactiveKernels `06c4172c` (0.1.469, RKDK 0.1.23) and libEnzyme `71799732`
   (plugin `c455823b`).
3. `make_reference.R` with `reference.R`: an independent R oracle composes the
   components with its own convolution and then evaluates the observation
   oracle (`../observation-params/reference.R`). The cached Stan model
   receives the ragged delay data unchanged and composes it itself, so
   upstream's own `get_delay_rev_pmf` is what is compared. The RK-to-Stan
   coordinate permutation and transforms are checked by perturbation, as
   before. From population stage 1 the base oracle
   (`../gp-covariance/reference.R`) applies the depletion and the seed's
   division by the fraction itself, and computes `1 - exp(-a)` as
   `-expm1(-a)`: the same function without the cancellation at small `a` that
   made step-1e-4 differences noisy for a population of 4e4. The base oracle
   also has the back-calculation branch: its own deconvolution (the random
   walk as cumulative products), no Rt, and the priors upstream keeps. The
   Stan data for back-calculation registers no initial-value prior, as
   upstream's `rt = NULL` does, and the attribution is zero there, since its
   density has no growth rate.
4. Population and back-calculation stages, `check_cuts.jl`: native WANT cuts
   against the oracle's at every point that records them: `R_adj` and
   `infections` with depletion, `r` and `infections` in the back-calculation
   stage, and `gen_R` with back-calculation. The oracle's `calculate_Rt` and
   `calculate_growth` (`reference.R`) follow upstream's Stan source, NaN tail
   included; Stan's generated quantities are not run.
5. `check_compiled.py`: density against the oracle, gradient against
   fourth-order finite differences and against Stan after attributing Stan's
   implicit-root growth derivative (except in a configuration the reference
   marks with `stan_gradient_exception`, where Stan's gradient is known to be
   wrong; there the Stan residual is recorded, not asserted); three repeats
   with unchanged input bytes;
   malformed inputs; recovery; and every earlier accepted point against its
   saved native outputs bit for bit.

Upstream `R_to_r` (`inst/include/epinow2/R_to_r.hpp`) differentiates the
growth rate implicitly in both of its inputs, `dr/dR = S0 / (R S1)` and
`dr/dp_k = exp(-r k) / S1`. RK differentiates the finite Newton iteration
instead. The attribution compares the two growth gradients over all of `q`:
through `log R`, and from stage 2, through the generation-time PMF too.
Central differences of the oracle's growth give the finite iteration's
gradient. Stan's gradient minus RK's must equal the target's derivative in the
growth rate times that difference, within 5e-7 absolute and 2e-7 scaled.

Malformed delay layouts return a nonzero status without writing, and the
next call recovers. The cases are:

- a short `delay_np_pmf`;
- a component naming a segment past the last;
- a generation-time type of 0 or past the last;
- a reporting type of -1 or past the last;
- a segment offset of 0;
- a decreasing segment offset (status 2, the negative-size allocation guard);
- a type offset of 0;
- a component of 0;
- with estimated delays, a short `delay_np_est_alpha` or `delay_np_est_pos`,
  a position of 0 or past `delay_np_pmf`, and a group end past the raw values;
- a truncation type of -1 or past the last, and a case time past the observed
  window;
- with accumulation, an `accumulate` vector shorter than the window;
- with parametric delays, a short `delay_types_p`, `delay_params_lower` or
  `delay_weight`, a component naming a parametric delay past the last, and a
  `delay_max` of -2 (status 2);
- with population adjustment, a `pop_index` past the estimated parameters;
- with back-calculation, a short `shifted_cases` where every entry is read
  (without the GP, or with `backcalc_prior = 1`), in place of the short
  `breakpoints`, which back-calculation reads at most over the observed
  window. With `backcalc_prior` 0 the shifted cases are not read and with 2
  only the first, so a shorter vector is not refused there.

An unknown `delay_dist` is not a bounds error; upstream rejects it. Its PMF is
NaN, and so are the expected reports it reaches, so the density is never
finite: -Inf with NB2 observations, whose law rejects a NaN mean, and NaN
with Poisson observations, whose log density carries it through
(`undefined_inputs` in the results). With back-calculation the generation time
does not enter the density, so an unknown family there leaves it finite, as
upstream's: its `delays_lp` ignores the family, and only its generated
quantities would reject it.

A delay type with no components is within bounds. It composes to a zero PMF,
as upstream's does. As the generation time or reporting delay it makes
infections or expected reports after seeding zero; upstream's likelihood then
rejects the draw, or gives -Inf for Poisson. The model gives -Inf (NaN for an
empty generation time with Poisson observations). As the truncation it zeroes
the last observed day's expected reports before accumulation, so the density
is -Inf when that day has a positive count and nothing accumulates into it,
and finite otherwise. Both are checked in every configuration with
observations (`empty_delay_types` in the results). With back-calculation an
empty generation-time type leaves the density finite and unchanged; a type
past the last is still refused, as upstream refuses it when sizing the
generation time.

## Stage 1: composed fixed delays

Six configurations, three points each (`stage1/reference.json`, 18 points):

- generation time and reporting delay of two components each, with NB2 and a
  Matérn GP;
- a three-component reporting delay, Poisson, GP off;
- a two-component generation time and no reporting delay, squared-exponential
  GP;
- one segment used twice in the reporting delay, nonstationary held forecast;
- the generation time as type 2 and the reporting delay as type 1, with a unit
  first component, 12 basis functions;
- composed delays with estimated overdispersion, a 7-day week and an
  estimated reporting fraction over 100 days with 16 basis functions.

**Native LLVM: pass** (`stage1/llvm-results.json`, `stage1/receipt.json`).

- References: Stan minus oracle is constant within each configuration (spread
  at most 2.3e-13), and Stan's transform Jacobian equals the oracle's within
  7.9e-14.
- Density within 2.3e-12 of the oracle; gradient within 2.4e-8 (scaled) of
  finite differences. Raw Stan gradient differences reach 1.2e-3; the growth
  attribution explains them to 1.2e-8 absolute (7.2e-11 scaled).
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration.
- The 87 earlier points (30 combined, saved library `e2f6c84e`; 57
  observation, saved library `99aa5266`) reproduce their saved values and
  gradients bit for bit, and native Julia agrees exactly
  (`stage1/native-check.log`).

**Portable C: pass** (`stage1/observation-c-gcc-results.json`,
`stage1/observation-c-clang-results.json`). Both builds pass the same checks
and are bit-identical to native LLVM at all 18 points; the regression is
bit-identical at all 87. The CBE lowers the whole cut (`stage1/cbe.log` is
empty). GCC prints the two known `-Wstringop-overflow` warnings in Enzyme's
cache-growth code (`stage1/gcc-build.log`; snag `packed-cache-gro-086964ef`).
Clang's warnings are generated-code style only
(`stage1/clang-build-summary.txt`).

## Stage 2: estimated nonparametric delays

Five configurations, three points each, added to the stage-1 ones
(`stage2/reference.json`, 33 points in 11 configurations):

- an estimated generation time (its three nonzero entries; the structural zero
  stays fixed), NB2 and a Matérn GP;
- an estimated reporting delay, Poisson, GP off;
- an estimated entry in each delay type, each composed with a fixed component,
  squared-exponential GP;
- two of a reporting component's three entries estimated, with the third a
  structural zero, and that component used twice in the reporting delay,
  nonstationary held forecast;
- both estimated delays with estimated overdispersion, a 7-day week and an
  estimated reporting fraction over 100 days with 16 basis functions (36
  coordinates).

**Native LLVM: pass** (`stage2/llvm-results.json`, `stage2/receipt.json`).

- References: Stan minus oracle is constant within each configuration (spread
  at most 3.4e-12), and Stan's transform Jacobian, the delay coordinates' log
  transform included, equals the oracle's within 1.2e-13. The perturbation
  check confirms that each delay coordinate is Stan's own
  `delay_np_est_raw` coordinate.
- The new points: density within 4.6e-13 of the oracle; gradient within 1.4e-8
  (scaled) of finite differences. Raw Stan gradient differences reach 1.2e-3;
  the two-input growth attribution explains them to 3.5e-8 absolute (3.1e-8
  scaled). Without the generation-time route the 100-day configuration left
  9.8e-7, so that route is real and is upstream's implicit derivative.
- The stage-1 points are re-accepted on the new model with the same checks.
- Repeats, input preservation, malformed-input refusal (five more cases with
  estimated delays) and recovery pass in every configuration.
- With the estimated-delay inputs off, the 105 earlier points (30 combined, 57
  observation, 18 stage-1 delay points, saved library `cf75c96a`) reproduce
  their saved values and gradients bit for bit, and native Julia agrees
  exactly with the stage 1 model (`stage2/native-check.log`).

**Portable C: pass** (`stage2/observation-c-gcc-results.json`,
`stage2/observation-c-clang-results.json`), bit-identical to native LLVM at all
33 points, with the regression bit-identical at all 105. The CBE lowers the
whole cut. GCC prints the known Enzyme `-Wstringop-overflow` warning at four
cache sites now (`stage2/gcc-build.log`); libEnzyme `a7119af7` removes it
(snag `packed-cache-gro-086964ef`).

## Stage 3: truncation

Six configurations, three points each, added to the earlier ones
(`stage3/reference.json`, 51 points in 17 configurations):

- a three-day truncation with NB2 and a Matérn GP;
- a truncation composed of two components, Poisson, GP off;
- truncation without a reporting delay, squared-exponential GP;
- a four-day truncation longer than a two-day observed window (one GP basis
  function), so only its last two entries apply;
- an estimated truncation delay, nonstationary held forecast;
- truncation with both estimated delays, estimated overdispersion, a 7-day
  week and an estimated reporting fraction over 100 days with 16 basis
  functions (80 observed days and 20 forecast).

**Native LLVM: pass** (`stage3/llvm-results.json`, `stage3/receipt.json`).

- References: Stan minus oracle is constant within each configuration (spread
  at most 3.0e-12 in the new ones), and Stan's transform Jacobian equals the
  oracle's within 1.2e-13. Upstream receives `delay_id_truncation` and composes
  and applies the truncation itself.
- The new points: density within 4.6e-13 of the oracle; gradient within 1.6e-8
  (scaled) of finite differences; raw Stan gradient differences up to 1.2e-3,
  explained by the growth attribution to 3.5e-8 absolute.
- The earlier points are re-accepted on the new model with the same checks.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration. An empty truncation type gives -Inf.
- With truncation off, the 120 earlier points (30 combined, 57 observation, 33
  delay points of stage 2) reproduce their saved values and gradients bit for
  bit, and native Julia agrees exactly with the stage 2 model
  (`stage3/native-check.log`).

**Portable C: pass**, bit-identical to native LLVM at all 51 points, with the
regression bit-identical at all 120. GCC prints the known Enzyme
`-Wstringop-overflow` warning at five cache sites (`stage3/gcc-build.log`).

## Stage 4: accumulated reporting

Four configurations, three points each, added to the earlier ones
(`stage4/reference.json`, 63 points in 21 configurations). In each, cases are
observed every few days and each unobserved day's reports accumulate into the
next, as EpiNow2's R side sets up data with missing days:

- every 3 days, NB2 and a Matérn GP;
- every 2 days with truncation, Poisson, GP off;
- every 4 days with a 7-day week and an estimated reporting delay,
  squared-exponential GP;
- weekly with truncation, both estimated delays, estimated overdispersion, a
  7-day week and an estimated reporting fraction over 100 days with 16 basis
  functions.

**Native LLVM: pass** (`stage4/llvm-results.json`, `stage4/receipt.json`).

- References: Stan minus oracle is constant within each configuration (spread
  at most 2.2e-12), and Stan's transform Jacobian equals the oracle's within
  1.2e-13. Upstream receives `any_accumulate` and `accumulate` and accumulates
  itself.
- The new points: density within 1.9e-12 of the oracle; gradient within 4.7e-9
  (scaled) of finite differences; raw Stan gradient differences up to 3.2e-4,
  explained by the growth attribution to 9.4e-9 absolute.
- All earlier points are re-accepted on the new model with the same checks;
  repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration.
- With accumulation off, the 138 earlier points (30 combined, 57 observation,
  51 delay points of stage 3) reproduce their saved values and gradients bit for
  bit, and native Julia agrees exactly with the stage 3 model
  (`stage4/native-check.log`).
- The first run of this stage stopped at my check's expectation for an empty
  truncation type, not at the model. With accumulation into the last observed
  day, the zeroed day is refilled and the density is finite, as upstream's
  would be. The check now expects -Inf only when nothing accumulates into a
  positive last observed day. That run's log is in the durable copy.

**Portable C: pass**, bit-identical to native LLVM at all 63 points, with the
regression bit-identical at all 138. GCC prints the known Enzyme
`-Wstringop-overflow` warning at five cache sites (`stage4/gcc-build.log`).

## Rebuild with libEnzyme 71799732

`stage4-enzyme-71799732/` builds the same stage-4 emission (C++ `9c9308e1`)
with libEnzyme `71799732` (LLVM 21.1.8 plugin `c455823b`, built by the Enzyme
lane from a clean checkout). That commit carries the bounded cache growth that
removes the GCC warning (Enzyme snag `packed-cache-gro-086964ef`) and makes the
derivative IR deterministic (Enzyme snags `enzyme-plugin-de-611083fc` and
`static-enzyme-pl-f03e0cba`).

- Native LLVM, Clang C and GCC C are bit-identical to the accepted stage-4
  results at 63 of 63 points, with the regression bit-identical at 138 of 138
  (`stage4-enzyme-71799732/comparison-with-stage4.txt`), and pass the same gate.
- GCC prints no warnings (`stage4-enzyme-71799732/gcc-build.log`). Clang's
  `-Wparentheses-equality` count rises to 695, one per new null check in the
  cache-growth code.
- Two builds of the emission (`stage4-enzyme-71799732/two-builds.txt`) give
  byte-identical `kernel.c`. Their `primal.ll`, `enzyme.ll` and `optimized.ll`
  differ only in the two lines that name the build directory (`ModuleID`,
  `source_filename`) and are byte-identical with that name masked. With
  `6290f193` the derivative IR differed between runs. A rebuild can now be
  compared by hash again, provided it builds at the same path.

## Parametric stage 1: lognormal

Five configurations, three points each, added to the earlier ones
(`parametric1/reference.json`, 78 points in 26 configurations). Each has one
lognormal delay with `meanlog` unbounded and `sdlog > 0`:

- the reporting delay, NB2 and a Matérn GP;
- the generation time, Poisson, GP off;
- the truncation delay, NB2 and a squared-exponential GP;
- the reporting delay with `sdlog` fixed (prior sd 0) and prior weight 2, NB2
  and a non-stationary GP with a held forecast;
- the reporting delay composed with truncation, an estimated generation time,
  estimated overdispersion, a 7-day week, an estimated reporting fraction and
  weekly accumulation over 100 days with 16 basis functions.

The oracle (`reference.R`) computes each parametric PMF from the closed form
`d F(d) - (d - 1) F(d - 1) - (G(d) - G(d - 1))` with R's distribution
functions, checked against numerical integration of the family's CDF over
each day for every configuration (within 1e-9, asserted in
`make_reference.R`).

**Native LLVM: pass** (`parametric1/llvm-results.json`,
`parametric1/receipt.json`). C++ `791408aa`, 1007761 bytes; no runtime
activity.

- References: Stan minus oracle is constant within each lognormal
  configuration (spread at most 2.5e-12), and Stan's transform Jacobian equals
  the oracle's within 8.6e-14.
- The new points: density within 1.8e-12 of the oracle; gradient within 5.6e-9
  (scaled) of finite differences; raw Stan gradient differences up to 3.2e-4,
  explained by the growth attribution to 9.2e-9 absolute.
- All earlier points are re-accepted on the new model with the same checks;
  repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration, and an unknown `delay_dist` is never finite.
- With the parametric inputs off, native Julia agrees exactly (`===`) with the
  GP-coefficient model `f02c6489` at the 150 earlier points
  (`parametric1/native-check.log`). Compiled, the two native LLVM libraries
  are bit-identical in value and gradient at the same 150 points
  (`parametric1/comparison-with-gp-coefficients.txt`, from
  `compare_libraries.py`). Against the saved outputs, all 150 values and the
  63 stage-4 points are bit-identical; 72 gradients of the combined and
  observation points differ by up to 7.0e-15 (scaled). Those were saved before
  `f02c6489`, which moved them by up to 7.5e-15 (`../gp-coefficients/`).
- Two earlier runs stopped in the compiled checks. In the first, a
  `delay_np_pmf` one entry short of its groups was evaluated instead of
  refused: the nonparametric part of the combined component vector was sized
  from `delay_np_pmf`, so the last segment read the first parametric entry. It
  is now sized from `delay_np_pmf_groups`. In the second, the check expected a
  NaN density for an unknown family where the likelihood gives -Inf; it now
  requires a non-finite density. A third run passed and was repeated once the
  regression summary recorded each saved set. The logs are in the durable copy
  (`earlier-runs/`).

**Portable C: pass**, bit-identical to native LLVM at all 78 points. GCC
prints no warnings (`parametric1/gcc-build.log`); Clang prints 979
`-Wparentheses-equality` and 2 `-Wincompatible-library-redeclaration`
(`parametric1/clang-build-summary.txt`).

## Parametric stage 2: gamma

Five configurations, three points each (`parametric2/reference.json`, 93
points in 31 configurations), with one gamma delay (shape and rate, both
`> 0`):

- the reporting delay, NB2 and a Matérn GP;
- the generation time, Poisson, GP off;
- the truncation delay, NB2 and a squared-exponential GP;
- a shape below one (0.7) with the rate fixed (prior sd 0) and prior weight 2,
  NB2 and a non-stationary GP with a held forecast;
- a large shape (19.5) for the reporting delay, with everything else of the
  last lognormal configuration.

**Native LLVM: pass** (`parametric2/llvm-results.json`,
`parametric2/receipt.json`). C++ `5da402a9`, 1059580 bytes; no runtime
activity.

- References: Stan minus oracle is constant within each gamma configuration
  (spread at most 2.5e-12), and Stan's transform Jacobian equals the oracle's
  within 8.6e-14.
- The new points: density within 1.8e-12 of the oracle; gradient within 4.8e-9
  (scaled) of finite differences; raw Stan gradient differences up to 3.2e-4,
  explained by the growth attribution to 9.2e-9 absolute.
- Stan's gamma shape derivative comes from a series that stops near 1e-10
  (`grad_reg_lower_inc_gamma`). Where the gamma delay is the reporting or
  truncation delay, Stan and RK agree at the shape coordinate within 5.8e-12
  to 1.4e-10 absolute, and at the rate coordinate within 6e-13. For the
  generation time, the difference there (5.0e-7) runs through Stan's implicit
  growth derivative and is explained by the attribution like every other
  coordinate.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration; an unknown `delay_dist` is never finite.
- With the gamma unused, native Julia agrees exactly (`===`) with stage 1
  (`75a6fc1d`) at all 165 earlier points (`parametric2/native-check.log`),
  and the two native LLVM libraries are bit-identical in value and gradient at
  all 165 (`parametric2/comparison-with-parametric1.txt`). Against the saved
  outputs, the 78 stage-1 points are bit-identical; the combined and
  observation points compare as in stage 1.

**Portable C: pass**, bit-identical to native LLVM at all 93 points. GCC
prints no warnings; Clang prints 1150 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration`
(`parametric2/clang-build-summary.txt`).

## Parametric stage 3: Weibull

Five configurations, three points each (`parametric3/reference.json`, 108
points in 36 configurations), with one Weibull delay (shape and scale, both
`> 0`):

- the reporting delay, NB2 and a Matérn GP;
- the generation time with shape 2 (so `1 + 1/shape` is a half-integer),
  Poisson, GP off;
- the truncation delay, NB2 and a squared-exponential GP;
- shape 0.5 (`1 + 1/shape` = 3) with the scale fixed and prior weight 2, NB2
  and a non-stationary GP with a held forecast;
- shape 5.8 for the reporting delay, with everything else of the last
  lognormal configuration.

**Native LLVM: pass** (`parametric3/llvm-results.json`,
`parametric3/receipt.json`). C++ `63dee06f`, 1111221 bytes; no runtime
activity.

- References: Stan minus oracle is constant within each Weibull configuration
  (spread at most 2.8e-12), and Stan's transform Jacobian equals the oracle's
  within 8.6e-14.
- The new points: density within 1.5e-12 of the oracle and gradient within
  4.9e-9 (scaled) of finite differences, in all five configurations.
- Against Stan, the first four are explained by the growth attribution to
  7.2e-10 absolute (raw differences up to 1.6e-2 for the generation time).
- **Shape 5.8: Stan's gradient is wrong, RK's is right.** Stan's value agrees
  with the oracle, but its gradient differs from RK's and from the finite
  differences by up to 2.4e-3. Stan Math's reverse-mode `gamma_p`
  (`stan/math/rev/fun/gamma_p.hpp`, StanHeaders 2.39.1) returns a zero
  derivative for both arguments whenever `x / a > 10`, on the stated premise
  that `gamma_p` is flat to machine precision there. Upstream's
  `log_weibull_g` calls `gamma_p(1 + 1/shape, (t/scale)^shape)`. At t = 12,
  `a` = 1.17 and `x` = 19.4 (x / a = 16.6) while `1 - P` = 6.7e-9, so Stan
  drops a derivative of about 4e-7. The tail's PMF increments are tiny (day
  12 has mass 1.3e-6), which amplifies that into a gradient error of 4.3 in
  `log pmf[12]`. The probes are in `parametric3/stan-gamma-p/`:
  - `terms.R`: each term alone at t = 1, 4, 7, 10, 13;
  - `lcdf.R`: the censored log CDF and its terms at days 10 to 13, which shows
    the zero derivative at d = 12;
  - `pmf.R`: upstream's own `discretised_pmf`, entry by entry;
  - `fd-stability.R`: finite differences over four steps, from the closed form
    and from numerical integration;
  - `upstream-fix.R`: the same PMF with primarycensored's fix applied, and
    `log P(a, x)` written both ways (`log-p.stan`).

  The reference marks this configuration (`stan_gradient_exception`). Its
  points are held to the oracle and finite differences, and the Stan residual
  (2.4e-3) is recorded, not asserted.

  Upstream knows the defect, so nothing is reported from here. As read on
  2026-12-01:
  - Stan Math: issue 2006 (https://github.com/stan-dev/math/issues/2006, open
    since 2020) names the cutoff. Pull request 3408
    (https://github.com/stan-dev/math/pull/3408, open, head `8e50c47c`)
    removes it from all three overloads. `develop` at `3d16e8f1` (5.4.0)
    still has it.
  - primarycensored: issue 364, fixed by pull request 365
    (https://github.com/epinowcast/primarycensored/pull/365, merged
    2026-09-30). `log_weibull_g` there calls `gamma_lcdf(x | a, 1)`, whose
    gradient has no cutoff. Only the development version has the fix. CRAN has
    1.6.0, which this repository and upstream EpiNow2 (`ec2d892d`) vendor.
  - With that one line changed, Stan's gradient of `log pmf[j]` agrees with
    finite differences within 3.5e-9 for shape 2.2, scale 1.4 (stage 4), and
    for shape 5.8 within 3.2e-9 up to day 10 and 7.9e-8 at day 11. At day 12
    (mass 1.3e-6) it is within 1.4e-5, where the vendored code is off by 8.3
    (`upstream-fix.log`).

  Once the vendored functions are newer than primarycensored 1.6.0, the two
  marked configurations can be compared against Stan like the others, and the
  mark can go.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration; an unknown `delay_dist` is never finite.
- With the Weibull unused, native Julia agrees exactly (`===`) with stage 2
  (`20c99af4`) at all 180 earlier points, and the two native LLVM libraries
  are bit-identical in value and gradient at all 180
  (`parametric3/comparison-with-parametric2.txt`). Against the saved outputs,
  the 93 stage-2 points are bit-identical.
- The first run of this stage stopped at the shape-5.8 Stan comparison; its
  log is in the durable copy (`earlier-runs/`).

**Portable C: pass**, bit-identical to native LLVM at all 108 points. GCC
prints no warnings; Clang prints 1293 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration`
(`parametric3/clang-build-summary.txt`).

## Parametric stage 4: mixed

No model change: the model and its C++ (`63dee06f`) are stage 3's. Five
configurations, three points each (`parametric4/reference.json`, 123 points
in 41 configurations), that combine the pieces:

- all three families in one model: the generation time a nonparametric
  component convolved with a lognormal, the reporting delay a gamma convolved
  with a nonparametric component, the truncation a Weibull; NB2 and a Matérn
  GP;
- one gamma used twice in the reporting delay and again as the truncation,
  Poisson, GP off;
- an estimated nonparametric component next to a lognormal (fixed `sdlog`,
  prior weight 2) in the reporting delay, and a Weibull convolved into the
  generation time; NB2 and a non-stationary GP with a held forecast;
- no breakpoints (`bp_n = 0`), a gamma generation time and a lognormal in the
  reporting delay, NB2;
- everything at once over 100 days with 16 basis functions: three families,
  the Weibull shared by the reporting delay and the truncation, an estimated
  nonparametric generation-time component, estimated overdispersion, a 7-day
  week, an estimated reporting fraction and weekly accumulation.

All but the fourth source fixture carry two breakpoints.

**Native LLVM: pass** (`parametric4/llvm-results.json`,
`parametric4/receipt.json`).

- References: Stan minus oracle is constant within each configuration (spread
  at most 2.5e-12), and Stan's transform Jacobian equals the oracle's within
  4.3e-14.
- The new points: density within 1.4e-12 of the oracle and gradient within
  1.9e-9 (scaled) of finite differences, in all five configurations.
- Against Stan, four are explained by the growth attribution to 3.8e-9
  absolute (raw differences up to 1.3e-4).
- The third is Stan's `gamma_p` cutoff again, this time with an ordinary
  Weibull: shape 2.2, scale 1.4 and a maximum of 4 days reach `x` = 16.4 with
  `a` = 1.45 (x / a = 11.3) on the last day. Stan differs from RK and from
  the finite differences only at the Weibull's two coordinates, by up to
  1.7e-3; after the attribution every other coordinate agrees within 3.9e-10.
  The configuration is marked like the shape-5.8 one.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration; an unknown `delay_dist` is never finite.
- Native Julia agrees exactly (`===`) with stage 3 (`dc01db3c`) at all 195
  earlier points, and the 108 stage-3 points reproduce their saved outputs
  bit for bit.
- Two earlier runs stopped in the compiled checks. The first stopped at the
  third configuration's Stan comparison, before it was marked. In the second,
  the check's "component past the last segment" case changed the first
  component; in the configuration whose first component is parametric that
  named a valid parametric delay. The case now changes the first
  nonparametric component. Their logs are in the durable copy
  (`earlier-runs/`).

**Portable C: pass**, bit-identical to native LLVM at all 123 points. GCC
prints no warnings.

## Population stage 1: susceptible depletion

Model `97b51ecc`, C++ `61d81128` (1116774 bytes). Five configurations, three
points each (`population1/reference.json`, 138 points in 46 configurations):

- `use_pop = 2` with a fixed population of 600, Poisson, GP off;
- `use_pop = 1` with `future_time = 8`, so depletion starts on day 8 of 15,
  inside the observed window (with `future_time` no longer than the forecast
  horizon the density would not depend on it); population 400, NB2;
- an estimated population (lognormal prior around 500, `pop_index = 1`),
  `use_pop = 2`, NB2 and a squared-exponential GP;
- a population of 150 with a floor of 20, `use_pop = 2`, NB2 and a
  non-stationary GP with a held forecast: at every point 8 depleting days are
  above the floor and 7 at it, so both selections of the first `fmax` are
  exercised;
- 100 days with 16 basis functions, estimated overdispersion, fraction and
  population (lognormal prior around 40000), a 7-day week and `use_pop = 2`.
  Depletion with an estimated fraction checks that the seed is divided before
  the renewal.

**Native LLVM: pass** (`population1/llvm-results.json`,
`population1/receipt.json`). No runtime activity.

- References: Stan minus oracle is constant within each configuration (spread
  at most 6.0e-11, in the 100-day one, whose densities are about -1000), and
  Stan's transform Jacobian equals the oracle's within 1.8e-13.
- The new points: density within 4.4e-11 of the oracle and gradient within
  1.5e-8 (scaled) of finite differences. Against Stan, the gradient is
  explained by the growth attribution to 2.5e-10 absolute in the 15-day
  configurations and 4.3e-8 in the 100-day one (raw differences up to 1.1e-3).
  Upstream's hand-written renewal adjoint therefore agrees with Enzyme's
  gradient of the authored recurrence; nothing is attributed to Stan.
- Ties: the closest any depleting day comes to the floor's tie is
  `|pop - cumulative - pop_floor|` = 0.0054 of the population (0.8 people), in
  the floor configuration's second point; in the others it is at least 0.27.
  The finite-difference steps move the cumulative infections far less than
  that, so no difference straddles a tie.
- `check_cuts.jl`: the native `R_adj` and `infections` cuts agree with the
  oracle within 2.4e-16 and 2.7e-15 (scaled) at all 15 points
  (`population1/cuts-check.log`).
- Repeats, input preservation, malformed-input refusal (a `pop_index` past
  the parameters included) and recovery pass in every configuration.
- With depletion off, native Julia agrees exactly (`===`) with parametric
  stage 4 (`b897c62d`) at all 210 earlier points, and the 123 parametric-stage
  points reproduce their saved outputs bit for bit; the combined and
  observation sets keep the same bit-identical values and gradients within
  7.0e-15 as at parametric stage 4.

**Portable C: pass**, bit-identical to native LLVM at all 138 points. GCC
prints no warnings; Clang prints 1295 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration`
(`population1/clang-build-summary.txt`).

## Back-calculation stage

Model `0548e5f4`, C++ `7fcc94d3` (1135560 bytes). Seven configurations, three
points each (`backcalc1/reference.json`, 159 points in 53 configurations). The
`shifted_cases` are data: a smooth positive series around the mean count over
every day, seeding included. Six back-calculate (`estimate_r = 0`) without
breakpoints unless stated, as upstream's `rt = NULL` does:

- without the GP (upstream's `fixed`), so the shifted cases themselves, with
  estimated overdispersion as the only coordinate;
- `backcalc_prior = 0` (noise only), NB2, a Matérn 3/2 GP, `gen_R` smoothed
  over 3 days;
- `backcalc_prior = 1` (shifted cases times the noise), NB2, a
  squared-exponential GP, a 7-day `gen_R` window and the infectiousness
  growth rate;
- `backcalc_prior = 2` (a random walk), Poisson, a Matérn GP with more basis
  functions;
- `backcalc_prior = 1` with two breakpoint effects kept, which then have no
  prior and `bp_sd` only its Jacobian, as in upstream's Stan model;
- 100 days with 16 basis functions (103 GP points, seeding included),
  estimated overdispersion and fraction, a 7-day week, and a gamma generation
  time with estimated parameters whose drawn values (`delay_params_sample`,
  shape 3.2 and rate 1.15) rebuild `gen_R`'s generation time.

The seventh keeps the Rt path and checks the growth-rate cut's infectiousness
method on its generation time.

**Native LLVM: pass** (`backcalc1/llvm-results.json`,
`backcalc1/receipt.json`). No runtime activity.

- References: Stan minus oracle is constant within each configuration (spread
  at most 1.1e-12), and Stan's transform Jacobian equals the oracle's within
  9.9e-14.
- The new points: density within 4.5e-13 of the oracle and gradient within
  2.1e-9 (scaled) of finite differences. Back-calculation's density has no
  growth rate, so Stan's gradient is compared directly: within 8.8e-12 of
  RK's at every back-calculation point. On the Rt-path configuration the
  growth attribution leaves 2.1e-10.
- `check_cuts.jl` (`backcalc1/cuts-check.log`): `gen_R` within 8.8e-16 of the
  oracle at the 18 back-calculation points, `r` within 1.7e-15 and the
  infections within 4.4e-16 at all 21, NaN entries of the infectiousness
  method included, and the population stage's `R_adj` unchanged.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration. A generation-time type past the last is still refused
  with back-calculation; an empty one, or an unknown family for the
  parametric generation time, leaves the density finite and unchanged.
- With back-calculation off, native Julia agrees exactly (`===`) with
  population stage 1 (`60fa919f`) at all 225 earlier points, and every value
  reproduces its saved output bit for bit. Gradients are bit-identical at
  128 of the 138 population-stage points and 3 of the 30 combined NB2/GP
  points (4 before). The other 11 moved by at most 1.3e-15 (scaled): the
  restructured model (the coordinate offsets, back-calculation's branches
  and the child kernels) reorders some of the gradient's floating-point
  sums. The remaining combined and observation points keep the gradients
  within 7.0e-15 they have had since `f02c6489`.
- The first two runs stopped in checks, not in the model: the WANT check read
  a single cut's vector as a tuple, and the compiled check could not read the
  gradients of a one-coordinate configuration, which the reference writes as
  numbers. Their logs are in the durable copy (`earlier-runs/`).

**Portable C: pass**, bit-identical to native LLVM at all 159 points. GCC
prints no warnings; Clang prints 1311 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration` (`backcalc1/clang-build-summary.txt`).

## Combined stage: population adjustment and back-calculation with everything

No model change: the model and its C++ (`7fcc94d3`) are the back-calculation
stage's. Five configurations, three points each (`combined1/reference.json`,
174 points in 58 configurations), each with nonparametric and parametric
components mixed in its delay types, an estimated nonparametric component,
truncation and accumulated reporting:

- population adjustment (`use_pop = 2`, population 500) with the three
  families of parametric stage 4 (generation time nonparametric plus
  lognormal, reporting gamma plus nonparametric with its estimated segment,
  Weibull truncation), NB2, a Matérn GP and accumulation every 3 days;
- `use_pop = 1` with `future_time = 8`, one gamma delay shared by the
  reporting and truncation types, Poisson, GP off, accumulation every 2 days;
- an estimated population (around 40000) with parametric stage 4's 100-day
  configuration: three families, the Weibull shared by reporting and
  truncation, estimated overdispersion and fraction, a 7-day week and weekly
  accumulation;
- back-calculation with the shifted cases times the noise and the first
  configuration's delays, a 3-day `gen_R` window, the infectiousness growth
  rate, and drawn values for all six delay parameters;
- back-calculation as a random walk with the 100-day configuration's delays
  and observation components, a 7-day `gen_R` window.

**Native LLVM: pass** (`combined1/llvm-results.json`,
`combined1/receipt.json`). No runtime activity.

- References: Stan minus oracle is constant within each configuration (spread
  at most 4.8e-11, in the 100-day population one), and Stan's transform
  Jacobian equals the oracle's within 3.2e-14.
- The new points: density within 3.6e-11 of the oracle and gradient within
  2.7e-9 (scaled) of finite differences. Against Stan, the population
  configurations are explained by the growth attribution to 4.0e-9 absolute
  (raw differences up to 1.3e-4); the back-calculation ones agree directly,
  within 2.0e-11.
- The closest a depleting day comes to the floor's tie is 0.36 of the
  population.
- `check_cuts.jl` (`combined1/cuts-check.log`): `R_adj`, `r`, `gen_R` and the
  infections within 3.5e-15 of the oracle at every point that records them.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration. An unknown family for the first parametric delay
  makes the density non-finite where it reaches it, and leaves it finite in
  the back-calculation configurations, where that delay is only in the
  generation time.
- Native Julia agrees exactly (`===`) with the back-calculation stage
  (`3669744a`) at all 246 earlier points, and the 159 back-calculation-stage
  points reproduce their saved outputs bit for bit, gradients included.

**Portable C: pass**, bit-identical to native LLVM at all 174 points. GCC
prints no warnings; Clang prints 1311 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration` (`combined1/clang-build-summary.txt`).

## GP prior stage 1: alpha and rho through upstream's generic parameters

Model `a566f79c`, C++ `332feaeb` (1204680 bytes). The GP magnitude and length
scale now take their value the way upstream's `get_param` does: estimated,
with their bounds and one of upstream's prior families, or fixed. Three child
kernels hold the shared pieces, and the observation parameters use the same
ones: `bounded_parameter` and `bounded_log_jacobian` (Stan's bound transform
and its Jacobian), and `prior_log_density` (upstream's three families). With
the new inputs at their earlier settings the model is unchanged.
RKDK's lognormal `logpdf` equals the earlier `normal` of the log minus the log
bit for bit (2000 of 2000 probed points), so the length scale's lognormal
prior moved to the shared family without changing a value.

Six configurations, three points each (`gpprior1/reference.json`, 192 points
in 64 configurations):

- alpha with a gamma prior (shape 2, rate 10) and rho with a normal prior
  bounded to [1, 20], NB2, a Matérn GP;
- alpha with a lognormal prior bounded to [0, 0.5] and rho with a gamma prior
  above 0, NB2, a squared-exponential GP;
- alpha fixed at 0.12, rho lognormal as before, NB2, the increment form of the
  GP with a held forecast;
- rho fixed at 6, alpha half-normal as before, Poisson, more basis functions;
- both fixed (alpha 0.15, rho 5), so the GP has only its coefficients;
- 100 days with 16 basis functions, alpha gamma (shape 3, rate 150), rho
  lognormal bounded to [2, 60], estimated overdispersion and fraction and a
  7-day week.

In upstream's data the fixed ones go to `params_value` and the estimated ones
are entries of `params` with their bounds, families and prior parameters. The
mapping from RK's coordinates is again checked by perturbation.

**Native LLVM: pass** (`gpprior1/llvm-results.json`,
`gpprior1/receipt.json`). No runtime activity.

- References: Stan minus oracle is constant within each configuration (spread
  at most 7.3e-12), and Stan's transform Jacobian equals the oracle's within
  1.1e-13.
- The new points: density within 3.2e-12 of the oracle and gradient within
  1.8e-8 (scaled) of finite differences. Against Stan they are explained by
  the growth attribution to 3.3e-8 absolute (raw differences up to 5.2e-3).
- `check_cuts.jl`: the earlier stages' cuts are unchanged.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration.
- With the new inputs at their earlier settings, native Julia agrees exactly
  (`===`) with `284ef909` at all 261 earlier points, and every value
  reproduces its saved output bit for bit. Gradients are bit-identical at 152
  of the combined stage's 174 points; the other 22 moved by at most 3.7e-16
  (scaled), as the shared child kernels reorder some of the gradient's sums.
- My first references disagreed with Stan wherever alpha was fixed. The cause
  was the Stan data mapping, not the model: the observation parameters' ids
  continued from the number of estimated GP parameters, so a fixed alpha gave
  the overdispersion rho's id. They now continue from the GP's registered ids.

**Portable C: pass**, bit-identical to native LLVM at all 192 points. GCC
prints no warnings; Clang prints 1320 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration` (`gpprior1/clang-build-summary.txt`).

## R0 prior stage: the initial Rt prior through upstream's init_priors_lp

Model `76668dd2`, C++ `f95c6fe4` (1227797 bytes). The prior on `R[1]` is now
upstream's `init_priors_lp`: `apply_prior_lp` with the family
`rt_prior_dist`, whose two parameters are `rt_meanlog` and `rt_sdlog`,
truncated to `[rt_prior_lower, rt_prior_upper]`. A value outside gives -Inf,
as Stan's truncated prior does; the truncation's normalising constant depends
on data only, so it is left out. The family goes through the shared
`prior_log_density`, and the change of variables `log R[1] - log R_mean` is
as before.

The earlier form evaluated the lognormal on `log R[1]` (the normal density of
`log R[1]` minus `log R[1]`); it is now evaluated on `R[1]`, as upstream's
`lognormal_lpdf(R[1])` is. The two are the same function, but
`log(exp(log R[1]))` can differ from `log R[1]` by one ulp. With the new
inputs at their earlier settings, 275 of 279 earlier values are identical
(`===`) and the other 4 within 1.7e-16 (scaled), so this stage's native check
runs with `--tolerance=1e-15`.

Five configurations, three points each (`rtprior1/reference.json`, 207 points
in 69 configurations):

- a gamma R0 prior (shape 8, rate 7), NB2, a Matérn GP;
- a normal R0 prior truncated to [0, 3], NB2, a squared-exponential GP;
- a lognormal R0 prior truncated to [0.5, 2], Poisson, GP off;
- a normal R0 prior bounded below at 0.9 only, NB2, the increment form of the
  GP with a held forecast;
- 100 days with 16 basis functions, a gamma R0 prior truncated to [0, 5], and
  the observation components.

**Native LLVM: pass** (`rtprior1/llvm-results.json`,
`rtprior1/receipt.json`). No runtime activity.

- References: Stan minus oracle is constant within each configuration (spread
  at most 3.9e-12), and Stan's transform Jacobian equals the oracle's within
  7.8e-14.
- The new points: density within 1.4e-12 of the oracle and gradient within
  9.2e-9 (scaled) of finite differences. Against Stan they are explained by
  the growth attribution to 5.0e-8 absolute (raw differences up to 1.3e-3).
- In every configuration on the Rt path, an upper bound below `R[1]` gives a
  density of -Inf with status 0, as upstream's truncated prior does.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration, and the earlier cuts are unchanged.
- Against the saved outputs every earlier value is within 1.6e-16 (scaled)
  and every gradient within 7.5e-15, all from evaluating the R0 prior's
  lognormal on `R[1]`.

**Portable C: pass**, bit-identical to native LLVM at all 207 points. GCC
prints no warnings; Clang prints 1324 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration` (`rtprior1/clang-build-summary.txt`).

## Matérn stage: the Matérn 1/2 and 5/2 kernels

Model `0b4575cb`, C++ `0975b895` (1239936 bytes). The kernel is now chosen
the way upstream's `update_gp` chooses it, with `gp_type` and `nu` in place
of `gp_squared_exponential`. Type 0 is `diagSPD_EQ`; type 2 is
`diagSPD_Matern12`, `diagSPD_Matern32` or `diagSPD_Matern52` by `nu` of
0.5, 1.5 or 2.5. Upstream rejects any other combination, so the spectral
weights, and with them the density, are NaN. Type 1 is added in the periodic
stage below, using RK's scaled modified Bessel function.

Earlier data carry `gp_squared_exponential`. `check_native.jl`,
`check_compiled.py` and the oracle's defaults map `true` to type 0 and
`false` to type 2 with `nu = 1.5`, which is what the earlier model computed.

Five configurations, three points each (`matern1/reference.json`, 222 points
in 74 configurations), each order with both forms of the GP:

- Matérn 1/2, the stationary GP, NB2;
- Matérn 5/2, the stationary GP, Poisson, more basis functions;
- Matérn 1/2, the increment form with a held forecast, NB2;
- Matérn 5/2, the increment form without breakpoints, NB2;
- Matérn 5/2 over 100 days with 16 basis functions and the observation
  components.

**Native LLVM: pass** (`matern1/llvm-results.json`, `matern1/receipt.json`).
No runtime activity.

- References: Stan minus oracle is constant within each configuration (spread
  at most 5.7e-12), and Stan's transform Jacobian equals the oracle's within
  7.8e-14.
- The new points: density within 3.9e-12 of the oracle and gradient within
  8.0e-9 (scaled) of finite differences. Against Stan they are explained by
  the growth attribution to 3.8e-8 absolute (raw differences up to 9.4e-4).
- In every configuration with the GP, the periodic type and a Matérn order of
  1.0 give a NaN density with status 0 (`undefined_inputs`).
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration, and the earlier cuts are unchanged.
- Native Julia agrees exactly (`===`) with `a40e5838` at all 294 earlier
  points, and the 207 R0-prior-stage points reproduce their saved outputs bit
  for bit, gradients included.

**Portable C: pass**, bit-identical to native LLVM at all 222 points. GCC
prints no warnings; Clang prints 1345 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration` (`matern1/clang-build-summary.txt`).

## Second combined stage: priors and kernels with everything earlier

No model change: the model and its C++ (`0975b895`) are the Matérn stage's.
Four configurations, three points each (`combined2/reference.json`, 234
points in 78 configurations), each with the generic GP priors or a fixed
hyperparameter, a non-default kernel, mixed parametric and nonparametric
delays with an estimated component, truncation and accumulation:

- population adjustment (`use_pop = 2`, population 500), a Matérn 1/2 GP with
  alpha gamma and rho normal bounded to [1, 20], a gamma R0 prior, NB2;
- 100 days with 16 basis functions: `use_pop = 1` with `future_time = 30`
  (depletion from day 71, inside the observed window) and an estimated
  population. The squared-exponential GP has alpha fixed and rho lognormal
  bounded to [2, 60], with a normal R0 prior truncated to [0, 3] and the
  observation components;
- 100 days: back-calculation as a random walk with a Matérn 5/2 GP, alpha
  lognormal bounded to [0, 0.5], rho gamma, the observation components and
  drawn delay parameters for `gen_R`;
- back-calculation with the shifted cases times the noise, a Matérn 1/2 GP
  with rho fixed at 6, NB2.

**Native LLVM: pass** (`combined2/llvm-results.json`,
`combined2/receipt.json`). No runtime activity.

- References: Stan minus oracle is constant within each configuration (spread
  at most 2.6e-12), and Stan's transform Jacobian equals the oracle's within
  4.4e-14.
- The new points: density within 1.4e-12 of the oracle and gradient within
  2.6e-9 (scaled) of finite differences. Against Stan, the population
  configurations are explained by the growth attribution to 3.7e-9 absolute;
  the back-calculation ones agree directly, within 2.0e-11.
- `check_cuts.jl` (`combined2/cuts-check.log`): `R_adj`, `r`, `gen_R` and the
  infections within 3.9e-15 of the oracle at every point that records them.
- Repeats, input preservation, malformed-input refusal and recovery pass in
  every configuration, as do the R0 bound and unsupported-kernel cases.
- Native Julia agrees exactly (`===`) with `78609e9e` at all 309 earlier
  points, and the 222 Matérn-stage points reproduce their saved outputs bit
  for bit, gradients included.

**Portable C: pass**, bit-identical to native LLVM at all 234 points. GCC
prints no warnings; Clang prints 1345 `-Wparentheses-equality` and 2
`-Wincompatible-library-redeclaration` (`combined2/clang-build-summary.txt`).

## After merging main's stable depletion

While these stages were accepted, main gained `fa554974` from another lane.
It computes upstream's `1 - exp(-a)` in the depletion step as `-expm1(-a)`,
in `inst/include/epinow2/renewal_infections.hpp` and in this model alike,
with its own evidence in `../depletion/`. The lane merged main as `94bc2663`.
The merged model (`b4addd0d`, C++ `d1a8e4c4`) is the second combined stage's
with that one line changed. Stage `merge1` re-runs every point on it
(`merge1/`).

- Native Julia agrees exactly (`===`) with the pre-merge model (`d45b33df`)
  at all 321 earlier points.
- All 234 points pass against the oracle, finite differences and Stan as
  before, and native LLVM, GCC C and Clang C are bit-identical.
- Against the second combined stage's saved outputs, every configuration
  without depletion is bit-identical. The 10 configurations with depletion
  moved by at most 6.6e-14 in value and 1.3e-11 in gradient (scaled), from
  the more accurate arithmetic. `check_compiled.py` keeps the 1e-12 gradient
  bound for every other configuration. For this stage only, it allows the
  configurations with depletion up to 1e-10
  (`--depletion-gradient-tolerance`) and records their largest difference
  separately.
- The other lane's own checks pass on the merged model
  (`merge1/depletion-checks.log`). All 57 native infection assertions pass,
  with tiny infections within 4.4e-16 relative. Its 14 small-infection and
  control points and the 174 combined points pass, and native LLVM and both
  portable C builds agree exactly. Its `check_native.jl` now maps earlier
  data's `gp_squared_exponential` the way `delays/check_native.jl` does, since
  it would otherwise have run its squared-exponential configurations as
  Matérn 3/2 after the Matérn stage.
- Two earlier runs stopped without a model finding. The first hit the 1e-12
  bound before the allowance existed. The second ran past the fast lane's 600
  seconds under load. Their logs are in the durable copy (`earlier-runs/`).

## Periodic stage: cosine and sine basis and scaled Bessel weights

Model `ef7fd337`, C++ `955bdbde` (1381774 bytes), emitted with RK 0.1.479
(`6b92d19e`) and differentiated with static Enzyme `71799732`. The shared
model accepts `gp_type = 1`, runtime frequency `w0` and `2M` coefficients.
The basis is cosine followed by sine, and each set has weights
`alpha * sqrt(2 * besselix(k, 1 / rho^2))`, with the existing length-scale
rescaling. A lazy zero arm handles underflow before taking the square root.
All sizes and numeric settings remain inputs; no derivative rule is supplied.

Seven configurations, three points each, cover stationary and increment
processes, forecast holding, Poisson and NB2 observations, fixed and estimated
hyperparameters, `M = 1` to `128`, and length scales `0.25` to `58`.
The longest-scale configuration contains exactly zero spectral weights.

- Density agrees with the independent R oracle within `6.9e-13`, and ordinary
  Enzyme gradients with fourth-order finite differences within `1.9e-8`
  scaled. Native LLVM, GCC C and Clang C are bit-identical at all 21 points.
- Native `gp_spectral` and `gp_noise` cuts agree with R within `2.7e-17` and
  `3.5e-18` scaled. Repeated calls preserve inputs, malformed inputs are
  refused, and subsequent valid calls recover the original result.
- Native Julia is exactly equal to the preceding model at all 321 earlier
  points. The 234 most recent compiled points are bit-identical; the older
  87 retain their already-recorded differences, at most `7e-15` scaled in
  gradients and zero in values.
- Eighteen points pass the Stan comparison with the established growth
  derivative attribution: residual at most `1.9e-10`, density offset spread
  `2e-13`. The three shortest-scale points have a measured **Stan Bessel
  accuracy limitation**, described below. They pass the independent oracle
  and finite differences; they are not reported as agreeing with Stan.

At rescaled Bessel argument about `38416`, StanHeaders 2.39.1's
`log_modified_bessel_first_kind` loses accuracy for higher harmonics. Across
the three points and orders 1 to 16, R's scaled `besselI` agrees with 60-digit
mpmath values within `1.3e-15` relative, while Stan's reconstructed scaled
values differ by up to `8.8e-8`. The density offset varies by `8.7e-8`, and
the gradient residual reaches `3.5e-6`. The first-harmonic configuration
passes; the comment about derivatives in the order is not the observed issue.

`periodic-bessel/` builds a scalar probe of the installed Stan header and
substitutes those scalar values into an isolated copy of the R oracle.
This explains the density discrepancy to `5.1e-12`. The model is unchanged
by that diagnostic. The point-level results and 60-digit references are in
`periodic1/bessel-*.json`; Stan Math snag `log-bessel-large-b616a456` carries
the reproducer. Only this named configuration has `stan_value_exception`
and `stan_gradient_exception`; its raw discrepancies remain recorded.
The diagnostic still asserts the original `1e-9` bound after attribution.
No tolerance has been widened.

The first run stopped at the original Stan value assertion, after successful
builds and native regression. The resumed run re-used those binaries and
completed the references, scalar diagnostic, native cuts and compiled checks.
Both logs are retained with the full outputs. GCC emitted no warnings; the
Clang warning classes are recorded in `periodic1/clang-build-summary.txt`.
No fits or sampler chains were run.

## Combined periodic stage

The model is unchanged from the first periodic stage. Four configurations
reuse the second combined stage's mixed settings, changing only the kernel
and frequency: full population depletion, forecast-only depletion with an
estimated population, random-walk back-calculation and shifted-case
back-calculation with fixed length scale. These include mixed parametric and
estimated nonparametric delays, generic GP and initial-Rt priors, weekly
effects, reporting fractions, estimated dispersion, truncation and
accumulated observations.

`periodic2/` records 33 points: the first stage's 21 plus 12 combined points.
Native LLVM, GCC C and Clang C are bit-identical throughout. Density agrees
with the independent oracle within `8.6e-13`, and gradients with finite
differences within `1.9e-8` scaled. The 30 points outside the known Bessel
exception agree with Stan after growth attribution within `4.7e-9` absolute
and `3.4e-9` scaled; their density offset spread is at most `2.9e-12`.
The three exception points reproduce the first stage's discrepancy.

The native GP, population and back-calculation cuts agree with R within
`4.2e-15` scaled. Native Julia matches the preceding model exactly at all
342 earlier points. The compiled regression preserves all 255 most recent
points bit for bit; the older 87 keep their previously recorded differences.
Malformed-input refusal, input preservation, repeated calls and recovery
pass for every configuration. The complete run exited zero in 384 seconds
on one CPU; there were no fits, chains or runtime-activity overrides.

## Reproduce

From the repository root, under a compute token:

```sh
bash inst/dev/rk/evidence/delays/stage.sh stage4 .cache/rk/delays/stage4
python3 inst/dev/rk/evidence/observation-params/write_receipt.py \
  .cache/rk/delays/stage4 inst/dev/rk/evidence/delays/stage4 stage4
```

`stage1` to `stage3` reproduce the earlier stages with the models of
`18931e90`, `cbc90c46` and `713a75a8`. `parametric1` to `parametric4` reproduce
the lognormal, gamma, Weibull and mixed stages, `population1` the population
stage, `backcalc1` the back-calculation stage, `combined1` the combined stage,
`gpprior1` the first GP prior stage, `rtprior1` the R0 prior stage,
`matern1` the Matérn stage, `combined2` the second combined stage and `merge1`
the second combined stage after merging main's stable depletion; they
need the RK 0.1.469 environment `.cache/rk/rk0469/env` (ReactiveKernels
`06c4172c` and its RKDK, resolved by the repository resolver).

`periodic1` and `periodic2` use `.cache/rk/periodic/env`, resolved with RK
`6b92d19e`,
RKDK 0.1.23 and SpecialFunctions. Its scalar diagnostic also needs the
installed StanHeaders/RcppEigen/BH/RcppParallel headers and Python mpmath.

Enzyme's output text varies between runs (snag `enzyme-plugin-de-611083fc`),
so compare a rebuild by its outputs, not by library hashes. The full stage
output, including the emitted C++, IR, `kernel.c` and libraries, is in the
durable copies `~/scratch/kb-agent-artifacts/EpiNow2-rk/delays/stage1` to
`stage4`, `parametric1` to `parametric4`, `population1`, `backcalc1`,
`combined1`, `gpprior1`, `rtprior1`, `matern1`, `combined2`, `merge1` and
`periodic1` and `periodic2`. The latter also preserves the environment setup
script, resolver log, Project.toml and Manifest.toml under `environment/`.

The earlier increments' drivers (`../observation-params/` and before) take
the previous inputs. Run them against the model of their own commit
(`git show 4137bc5f:inst/dev/rk/generated/primary.jl`).
