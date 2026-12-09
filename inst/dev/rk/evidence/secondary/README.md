# `estimate_secondary` in the ReactiveKernelsPPL source

`epinow2_secondary` in [`primary.jl`](../../generated/primary.jl) is
upstream's `estimate_secondary.stan` (EpiNow2 main `636d4b43`, MIT
EpiForecasts) as a second program beside `epinow2`. The two share every
component:

- **Submodels.** Both programs call `bounded_parameters` (the estimated
  parameters with Stan's bounds and `params_lp`'s family priors),
  `delay_distributions` (the delay parameters, their `delays_lp` priors, the
  estimated nonparametric delays and every component's PMF) and
  `reported_counts` (`report_lp`'s negative binomial or Poisson counts).
- **Kernels.** Both call `convolved_reports` (`convolve_to_report`),
  `day_of_week_effect`, `scaled_reports` (`scale_obs`), `observed_reports`
  (`truncate_obs` and `accumulate_reports`) and the delay kernels.
  `secondary_reports` is `calculate_secondary`, which only the secondary
  model has.

To share them, the infections program's `expected_reports` kernel became
`convolved_reports`, `day_of_week_effect` and `scaled_reports`, in that
order, with the same arithmetic. Its parameter, delay and observation
statements moved into the submodels. A submodel's declared parameters keep
its call's path, so the coordinates are now named `params.params.3` and
`delays.delay_params.1` rather than `params.3` and `delay_params.1`, in the
same order. [`coordinates.jl`](../rkppl/coordinates.jl) matches a
coordinate by the segment before its entry, for `check_native.jl` and
`compiled_inputs.jl`.

## Upstream's clamp

`calculate_secondary` subtracts the convolved primary from a cumulative
series and keeps `fmax(0, remainder)`. `secondary_reports` ports it as a
branch: the remainder where it is positive, else 0. Only the branch taken
is evaluated, and its derivative is the remainder's or 0, as Stan's.

The user's standing direction `no-clamping` (bound to the BRM, RK, StanBlocks
and WarmupHMC trees, not to this one) is never to clamp a parameter-dependent
quantity that enters a log density. Whether this port keeps upstream's clamp
is the user's decision. Without it, a configuration whose departures exceed
the previous day's count would give a negative mean, which upstream's
`vector<lower = 0>` declaration refuses.

Upstream refuses another case outright: subtracting the current primary
(`primary_current_additive = 0`) makes the first day negative unless there
is no reporting delay. Stan raises an exception there; this model's
density is then not finite.

## The oracle and the points

[`reference.R`](reference.R) is an independent R oracle: from Stan's data
and a point in Stan's unconstrained order it computes the log density with
every constant and Jacobian, and the `secondary` series. It reuses the
infections model's delay and parameter oracles.
[`make_points.R`](make_points.R) captures `estimate_secondary()`'s data
builders immediately before fitting, with the installed package's Stan
model, and evaluates that model with zero chains at each configuration's
initial values and two perturbations of them. It requires the oracle to
match Stan:

- the `secondary` trajectory within 1e-10;
- Stan minus the oracle constant within each configuration (Stan's `~`
  drops constants), spread below 1e-9;
- Stan's gradient within 1e-5 scaled of the oracle's central differences.

[`points_jl.R`](points_jl.R) maps each configuration's data with the
package's `.rk_secondary_stan_data` (R/rk.R) and writes the points as
`check_native.jl` groups. Each point carries the oracle's log density as
`oracle_value`, which `check_native.jl` and `check_compiled.R` compare
within 1e-10 relative. `oracle_value` is the oracle's density less a data
constant, `form_constant` in `reference.R`, for two terms both programs
write in another form:

- Upstream scores a delay parameter's prior as `w` times a normal log
  density, `w` being 1 or the number of time points. The programs write it
  as a normal with standard deviation sd / sqrt(w), the same density up to
  a data constant.
- Upstream's day-of-week simplex has no explicit prior, so it is uniform.
  The programs declare it `Dirichlet(ones(week_effect))`, also uniform, whose
  density on the simplex is the constant Gamma(week_effect).

Before the constant was subtracted, the oracle's density differed from the
program's by exactly these terms, within 1.9e-11: 138.1403826874 where
w = 42, log(720) with a seven-day effect, 0 elsewhere.
