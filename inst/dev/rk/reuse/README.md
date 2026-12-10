# Reusing EpiNow2's epidemiology in another `@rkppl` program

[`../generated/primary.jl`](../generated/primary.jl) states EpiNow2's model as
one ReactiveKernelsPPL program, `epinow2`, over plain `@kernel` functions:
the delay distributions, the Gaussian process, the growth rate, the renewal
equation and the reports. A program that declares its own parameters and
priors reuses those computations by including the file into a module and
calling the kernels by qualified name. ReactiveKernelsPPL splices a
function-shaped `@kernel` from another module into the program's graph
(rkppl-use §2, "Qualified heads resolve through their module path" and "A
function-shaped ReactiveKernels `KernelSpec` composes transparently"), so
nothing is copied: the consumer's program owns its transforms and priors, and
EpiNow2's file owns the epidemiology.

## Import

```julia
module EpiNow2RK
include("/path/to/EpiNow2/inst/dev/rk/generated/primary.jl")
end

using ReactiveKernels, ReactiveKernelsPPL

model = @rkppl begin
    # ... the consumer's own declarations and priors ...
    growth = EpiNow2RK.growth_rate(R[1], gt_rev, 0.001, 100)
    # ...
end
```

- **The file is self-contained.** It loads ReactiveKernels,
  ReactiveKernelsPPL, ReactiveKernelsDistributionKernels and
  SpecialFunctions, which the consumer's environment must provide.
  [`../evidence/rkppl/setup.sh`](../evidence/rkppl/setup.sh) resolves one;
  the checks below ran with `setup.sh 6db9f61b2 f3120bd4` (RK 0.1.597, RKPPL
  0.1.389, Enzyme.jl dogfood `f3120bd4` with libEnzyme `58f5a678`), on
  Julia 1.10.12.
- **Pin it by commit.** Outside a checkout, fetch the one file at an EpiNow2
  commit,
  `https://raw.githubusercontent.com/nsiccha/EpiNow2/<commit>/inst/dev/rk/generated/primary.jl`,
  and compare its SHA-256. At `7bc12565` (last changed in `e28eeb38`) it is
  `1e305860f33a2be8304d57757bd61ef76ebf147c90d31e5ffffcb48687da9797`.
- **The module keeps the names apart.** Including also defines EpiNow2's own
  program, `epinow2`, inside `EpiNow2RK`; it is captured, not lowered, and
  is lowered only if used.
- **Arguments may be anything a definition can be:** data, literals, sampled
  parameters or values computed from them, including vector literals of
  sampled scalars (`[gt_shape, gt_rate]`). Native Enzyme reverse
  differentiates through the calls.

## The kernels and their conventions

PMFs indexed by lag start at lag 0. A *reversed* PMF of length `n` holds lag
`k` at entry `n - k`, as upstream's Stan code does.

**Delays**

- `parametric_delay_pmf(params, delay_max, dist, groups)` and
  `shifted_parametric_delay_pmf(params, delay_max, dist, groups, delay_shift)`:
  for each parametric delay `d`, the daily PMF over lags `0:delay_max[d]`, one
  delay after another. The delay is primary-censored with a uniform one-day
  primary window, optionally shifted by integer `delay_shift[d]` (0 when
  `delay_shift` is empty or shorter; entry `k` is
  `P(k - 1 <= U + X + shift < k)`, matching BRM's `censored_pmf(...; shift)`),
  and normalised over lags `0:delay_max[d]`. `parametric_delay_pmf` keeps the
  original 4-argument signature by forwarding an empty shift vector.
  `dist[d]` is 1 for the lognormal (meanlog, sdlog), 2 for the gamma (shape,
  rate) and 3 for the Weibull (shape, scale); its two parameters are
  `params[groups[d]]` and `params[groups[d] + 1]`. Any other code gives NaN.
- `delay_bvn_log_lp(delay_params, delay_params_groups, delay_params_mean,
  delay_params_sd, delay_weight, delay_prior_log, delay_prior_corr)`: Form-2
  bivariate normal log-density on `(log a, log b)` (with `-log(a) - log(b)`
  Jacobian) for 2-parameter positive delays with `delay_prior_log[d] != 0`
  (`delay_weight[d]` scales the log-scale SDs by `1 / sqrt(w)` and leaves the
  Jacobian unscaled). Returns an empty vector when `delay_prior_log` is empty
  or all 0.
- `rev_generation_pmf(pmf)`: the generation interval. Lag 0 is dropped, the
  rest renormalised and reversed, so the last entry (lag 0) is 0.
- `reporting_rev_pmf(component, n_np, np_groups, delay_max, types_groups,
  types_id, types_p, delay_id)`: delay type `delay_id`, its components
  convolved in order, reversed. `truncation_rev_cmf` (same arguments) gives
  the running sum instead, reversed; `composed_delay_pmf` the unreversed
  composition. `component = delay_component_vector(np_pmf, n_np, p_pmf)`
  joins the nonparametric PMFs (their first `n_np` entries) and the
  parametric ones. The layout is upstream's Stan data: nonparametric segment
  `i` is `np_pmf[np_groups[i]:(np_groups[i + 1] - 1)]`; type `d` has
  components `types_groups[d]:(types_groups[d + 1] - 1)`, and component `c`
  is parametric delay `types_id[c]` when `types_p[c] != 0`, else segment
  `types_id[c]`. Delay id 0 selects none (an empty vector). An incubation
  period over lags `0:14` followed by a fixed reporting PMF of length `n`:
  `np_groups = [1, n + 1]`, `delay_max = [14]`, `types_groups = [1, 3]`,
  `types_id = [1, 1]`, `types_p = [1, 0]`, `delay_id = 1`.

**Gaussian process**

- `gp_basis_table(gp_on, gp_type, M, L, w0, D)`: the basis matrix, `D` rows
  (equally spaced times rescaled to [-1, 1]) by `M` columns, `2M` for the
  periodic kernel. `gp_type` 0 (squared exponential) and 2 (Matérn) use the
  Hilbert-space eigenfunctions `sin(π j (x + L) / (2L)) / √L`; 1 (periodic)
  uses `cos` and `sin` of `j w0 x`.
- `gp_spectral_weights(gp_on, gp_type, nu, M, L, alpha, rho, D)`: the square
  roots of the spectral density, with `rho` rescaled to the basis times as
  `2 rho / (D - 1)`. The Matérn takes `nu` 0.5, 1.5 or 2.5; anything else
  gives NaN. The GP is `gp_basis_table(…) * (gp_spectral_weights(…) .* eta)`
  with `eta` standard normal.
- `gp_noise_terms(…)`: upstream's `D` for a configuration.
- `log_rt_path(R_mean, bp_effects, breakpoints, n_centre, gp_noise, gp_on,
  gp_stationary, n_time)`: log Rt over `n_time` days: `log(R_mean[1])` plus
  the breakpoint levels and the GP path, minus their mean over the first
  `n_centre` days (the GP path's mean only when it is nonstationary). A
  stationary GP's path is the noise, holding its last value; a nonstationary
  one's is its cumulated increments from 0, holding the last level.
  `R_mean` has 0 or 1 entries, and `breakpoints` is read only when
  `bp_effects` is nonempty. With `R_mean = ones(1)` the result is the centred
  path at unit mean, and its first entry is minus the centring mean.

**Growth and renewal**

- `growth_rate(R, gt_rev, tolerance, max_steps)`: the `r` with
  `R Σ_k g_k exp(-r k) = 1`, by Newton's method from
  `max((R - 1) / (R mean_gt), -1)` until a step is within `tolerance`
  (upstream: 0.001 and 100 steps).
- `latent_infections(estimate_r, gp_on, backcalc_prior, shifted_cases,
  gp_noise, initial_infections, growth, seeding_time, n_time, obs_scale,
  fraction, R, gt_rev, use_pop, future_time, population, pop_floor,
  initial_as_scale)`: `seeding_time + n_time` daily infections. With
  `estimate_r = 1` and `initial_as_scale`, as when estimating, seed day `t`
  is `exp(initial_infections[1] - growth (seeding_time - t + 1))` (divided
  by `fraction` with `obs_scale`). Without `initial_as_scale`, as
  `simulate_infections()` runs, the first seed day is
  `exp(initial_infections[1])` and each later one `exp(growth)` times the
  day before. Day `d` after seeding is
  `R[d] Σ_{k ≥ 1} I[seeding_time + d - k] g_k`. `shifted_cases`, `gp_noise`
  and `backcalc_prior` are read only for back-calculation
  (`estimate_r = 0`). `use_pop` 0 turns depletion off; 1 applies it in the
  last `future_time` days, 2 throughout.
- `initial_infections_guess(cases, window)`: `max(0, log(mean))` of the first
  `window` cases.

**Reports**

- `convolved_reports(values, rev_pmf, offset, n)`: `n` days. Day `d` is
  `Σ_lag values[offset + d - lag] p_lag`, with values before the first day
  counted as 0. An empty `rev_pmf` reports the values themselves. The
  infections program passes the infections and `seeding_time`; the
  secondary program passes the primary series and 0.
- `day_of_week_effect(reports, week_effect, week_simplex, day_of_week)`:
  each day times `week_effect * week_simplex[day_of_week[d]]` when
  `week_effect > 1`, else unchanged.
- `scaled_reports(reports, obs_scale, fraction)`: each day times `fraction`
  with `obs_scale`, else unchanged.
- `observed_reports(reports, n_centre, truncation_rev_cmf, any_accumulate,
  accumulate)`: the first `n_centre` days, right-truncated and accumulated.
- `cori_rt` and `growth_rates` compute upstream's generated quantities.

## Worked example: FlatPPL's EpiNow2 example

[`flatppl_epinow2.jl`](flatppl_epinow2.jl) states the single-region example
of the FlatPPL playground (`epinow2/epinow2.flatppl` of the FlatPPL examples
at `565f0bbd`, live.flatppl.org) with its own priors and 60 coordinates. Every
computation in it is a kernel call. Three conventions decide whether it
equals FlatPPL's density:

- FlatPPL's `truncate(D, posreals)` keeps `D`'s density without a
  normalising constant, so the program uses `restricted`; `truncated` adds
  `log 2` for each half-normal and rho's lognormal mass below 60.
- FlatPPL conditions the generation interval on lags 1 to 14: that is
  `rev_generation_pmf` of a 14-day `parametric_delay_pmf`. Its incubation
  period covers lags 0 to 14, normalised by the censored CDF at 15, as
  `parametric_delay_pmf` does.
- FlatPPL keeps its prior on day-one Rt by stating `R_mean`'s prior given the
  GP path. The program reads the path's mean from
  `log_rt_path(ones(1), …)[1]`.

## Acceptance

[`check.jl`](check.jl) evaluates the program's log density, its Enzyme
reverse gradient and its trajectories, and compares them with
[`referee.jl`](referee.jl). The referee evaluates the same model's
mathematics directly in 256-bit BigFloat: primary-censored masses from
closed-form integrals of the delay CDF, the HSGP, Newton's growth rate,
renewal, report convolution and the negative binomial. It shares no code
with the kernels or with FlatPPL. Its gradient is central differences at
`h = 1e-30`. The program samples Stan 2.37+'s simplex coordinates (RKPPL
0.1.377 and later); FlatPPL samples the weekday share's stick-breaking ones.
The referee evaluates either (`simplex = :isometric` or `:stick_breaking`),
and a point moves between them through its constrained value. Gated points
are in the program's coordinates, and the check requires the program's
coordinates of the referee's constrained point to equal the referee's.
FlatPPL's probes are in FlatPPL's coordinates and are compared with the
referee there.

```sh
julia --project=ENV inst/dev/rk/reuse/check.jl \
    DATA.json OUTPUT.json [PROBES.json]
```

`DATA.json` is the example's `epinow2/data.json` (SHA-256
`42c10b3bb8ebb7663630c1cd3c4ffe9480e865dbb89b2194bd6d8b39ed38573e`).
`PROBES.json`, if given, holds FlatPPL's own log density and gradient at
points in its coordinates. [`results.json`](results.json) holds the gated
run below.

Results at EpiNow2 `7bc12565`, RK `6db9f61b2` (RKPPL 0.1.389), with the
referee's Stan simplex transform:

- **Gated: FlatPPL's initial point and four seeded points around it** (the
  initial coordinates plus 0.5 times standard normal draws). The program's
  coordinates equal the referee's within 2.7e-16 relative to
  1 + |coordinate|, so the referee's sum-to-zero map is the program's.
  Against the referee, the log density agrees within 1.2e-13 relative
  (bound 1e-12), the Enzyme reverse gradient within 1.1e-12 relative to
  1 + |referee| (bound 1e-9), and R, the infections and the reports within
  1.9e-13 relative (bound 1e-12). The growth rate agrees within 9.0e-15, the
  incubation PMF within 2.3e-12 and the generation interval within 2.6e-10,
  all relative.
- **Reported: FlatPPL's own values at two points far from the posterior**
  (growth rates of 5.2 and 17 per day, infections up to 5e37 and 7e82), in
  FlatPPL's coordinates. FlatPPL agrees with the referee within 8.7e-11
  absolute (1.4e-15 relative) in value and 1.8e-13 in gradient. The program,
  at the same constrained points, agrees with the referee within 2.0e-15
  relative in value and 2.2e-12 in gradient at the first point, and within
  1.7e-10 and 4.5e-7 at the second, for the reason below.

## Known limitations

- **Far-tail masses of short or narrow delays.**
  `parametric_delay_pmf` takes each mass, as upstream does, as an increment
  of the censored CDF. When that CDF is within rounding of 1 inside the
  window, as for a delay whose mean is a fraction of a day or a narrow one
  such as a lognormal with sdlog below about 0.15, the far-tail masses fall
  below its rounding error. At a gamma shape of 0.45 and rate of 2.5 (mean
  0.18 days) the lag-14 mass of 1.9e-16 comes out between 0 and 7e-15 as
  the shape moves by 1e-9, and every mass is within 1e-14 of the referee
  (RK `0131568fe`). Rounding can also make the log CDF fall from one day to
  the next or rise above 0. The kernel then caps it at 0 and gives that day
  no mass, as primarycensored does after 1.6.0
  ([epinowcast/primarycensored#396](https://github.com/epinowcast/primarycensored/pull/396)),
  where Stan's `log_diff_exp` in EpiNow2's vendored 1.6.0 gives NaN, and
  with it a NaN in every expected report. The tail reaches
  the density only through infections far from the posterior: at the two
  FlatPPL points it gives the infections of the last 20 and 28 days relative
  errors up to 5.7 and 7.9, and the density relative errors of 2.0e-15 and
  1.7e-10. The lognormal incubation masses stay within 1.1e-11 there.
  FlatPPL avoids the cancellation by taking second differences of
  upper-tail moments above the mean. The loss comes with the formula from
  primarycensored, where it is reported as
  [epinowcast/primarycensored#436](https://github.com/epinowcast/primarycensored/issues/436);
  the kernel would take a fix from there.
- **Enzyme needs its memset repair.** Without libEnzyme's memset repair
  (native `56290163`, Enzyme snag `reverse-memset-a-6680a30f`), native
  Enzyme reverse stops at the program's first gradient with
  `EnzymeNoTypeError` ("Cannot deduce type of memset"): at RK `cbc92f811`
  once two or more scalar priors are `truncated(…)`, and from RK 0.1.569
  with the example as written (ReactiveKernels snag
  `rkppl-truncated-bc9fa82c`). The environment above carries the repair.
  There `truncated` priors differentiate too: with all six bounded scalar
  priors `truncated` instead of `restricted`, the gradient is bit-identical
  to the example's at five points, and the log density is higher by the
  six data-only normalisers (1.3866, within 7.6e-11). From Enzyme.jl
  dogfood `89772d9f`, `Enzyme.require_dogfood_repairs(:memset_past_field)`
  refuses a build without it.
- **Simplex coordinates.** From RKPPL 0.1.377 a `Dirichlet` samples Stan
  2.37+'s coordinates: the softmax of the isometric sum-to-zero map, with
  log-Jacobian `sum(log p) + log(K) / 2` (ReactiveKernels snag
  `rkppl-simplex-co-e8d1963b`). FlatPPL samples Stan's classic
  stick-breaking ones. The two are no longer a translation of each other:
  map points by their constrained value (`unconstrain`), and compare
  densities and gradients each in its own coordinates. `u = 0` is the
  uniform simplex in both. RKPPL 0.1.376 and earlier sampled stick-breaking
  coordinates offset from FlatPPL's by `2 log(K - k)` in coordinate `k`.
