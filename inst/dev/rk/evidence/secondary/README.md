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

The port keeps the clamp. The user's standing direction `no-clamping` is
never to clamp a parameter-dependent quantity that enters a log density. It
is bound to the BRM, RK, StanBlocks and WarmupHMC trees, not to this one,
and the user left this port's choice open (decision `0ej6yhv`, "no
preference"). Three reasons decide it:
- the port's acceptance is upstream's density, which clamps;
- no bijective transform can replace the clamp, which bounds a model mean,
  not a parameter;
- without it, a configuration whose departures exceed the previous day's
  count would give a negative mean, which upstream's `vector<lower = 0>`
  declaration refuses.

Removing the clamp would change `estimate_secondary()` itself, upstream.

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

## Results, stage 1

Stage 1 covers the secondary mean and its density: scaling, the reporting
delay, every `calculate_secondary` variant, Poisson and negative binomial
counts, `burn_in`, and missing observation times (nine configurations,
[`points-stage1.jl`](points-stage1.jl), three points each).

- **The infections program is unchanged, bit for bit.**
  [`compare_native.py`](compare_native.py) finds every one of the 354
  points of the 118 groups in [`results/native-infections.json`](results/native-infections.json)
  identical to the run before the refactor,
  [`rkppl/native/stan-points.json`](../rkppl/native/stan-points.json):
  value, gradient, trajectory differences and coordinate order
  ([`results/infections-unchanged.txt`](results/infections-unchanged.txt)).
- **Native Julia** ([`results/native-secondary-stage1.json`](results/native-secondary-stage1.json),
  `check_native.jl`), no failures:
  - Stan minus the program is constant per configuration within 1.5e-11;
  - the gradient's residual from Stan's is at most 2.5e-11, or 4.4e-12
    scaled;
  - the R oracle's density, less the form constant, within 3.7e-14 scaled;
  - the secondary series within 1.1e-14 of the oracle's.
- **Static Enzyme, native build** (`optimized.ll` through clang -O2, with
  RK's R bindings; [`results/compiled-native-stage1.json`](results/compiled-native-stage1.json),
  `check_compiled.R`):
  - Stan spread at most 1.5e-11, gradient residual at most 2.5e-11;
  - the oracle's density within 2.0e-13 scaled;
  - central differences of the value entry within 2.0e-6 scaled;
  - the native Julia values within 1.8e-13 and gradients within 1.1e-13;
  - the secondary series within 8.2e-15 of the oracle's;
  - every call repeats its bits and leaves its inputs unchanged.
  - All thirteen malformed inputs are refused, and the well-formed call
    then returns the same bits. A malformed data field reaches the density
    through the data entry's record, so its case rebuilds the inputs from
    the changed data: the entries read the observations from that record,
    not from the raw `cases` (ReactiveKernels' verdict on
    `cpp-entry-observ-031a4007`).
- **Portable C on GCC and Clang**
  ([`results/compiled-gcc-stage1.json`](results/compiled-gcc-stage1.json),
  [`results/compiled-clang-stage1.json`](results/compiled-clang-stage1.json)):
  the same `optimized.ll` through RK's current nine-patch llvm-cbe
  (`kernel.c` sha256 `60ae5c05…`), built with R's GCC and with Clang 21.
  Each build passes every check above with the same worst values and all
  thirteen refusals. [`compare_builds.R`](../rkppl/compare_builds.R) finds
  the native, GCC and Clang libraries' values, gradients and secondary
  series bit-identical at all 27 points
  ([`results/builds-stage1.txt`](results/builds-stage1.txt)). An older
  llvm-cbe build (`7066cb08`) predated RK's fix for a scalar-condition
  vector `select` and wrote C that GCC refused; ReactiveKernels' verdict on
  snag `cbe-scalar-condi-4a21c935`.

The emission: `emit_cpp.jl` at RK `ac64db57b` (0.1.575) for the secondary
program over the nine stage-1 groups, one source for each of its three
entries (`epinow2.cpp` sha256 `971c324c…`); static Enzyme with the LLVM 21
plugin dogfood `8d0630fb` (sha256 `c1f47529…`), default options, O2
(`optimized.ll` sha256 `bd83fd08…`); native library sha256 `a9111fd5…`;
llvm-cbe sha256 `2727015a…` (RK's canonical nine-patch build, upstream
`a13fcf3b`, LLVM 22.1.2).

## Results, stage 2

Stage 2 adds the day-of-week effect, truncation, accumulation and each delay
kind: gamma, Weibull, fixed parametric, estimated nonparametric, and composed
without weighting (eleven configurations, [`points-stage2.jl`](points-stage2.jl),
three points each; `everything` combines them with the clamped depletion).

Upstream's `delay_opts()` refuses a Weibull delay, but
`estimate_secondary.stan` reads it (`delay_dist` 3). So the `weibull_delay`
configuration is the gamma delay's, with `delay_dist` set to 3 in the
captured Stan data. Its perturbations are seeded by configuration number, so
the four configurations after it have new points.

- **One source for both stages.** The emission over the eleven stage-2
  configurations gives the same three entry sources as over the nine of
  stage 1 ([`results/variants-stage1.txt`](results/variants-stage1.txt),
  [`results/variants-stage2.txt`](results/variants-stage2.txt)). It is the
  same `epinow2.cpp` (sha256 `971c324c…`), and the same `optimized.ll` but
  for its file name.
- **Native Julia** ([`results/native-secondary-stage2.json`](results/native-secondary-stage2.json)),
  no failures:
  - Stan spread at most 2.9e-11;
  - gradient residual at most 1.8e-10, or 2.4e-12 scaled;
  - the oracle's density within 1.2e-13 scaled;
  - the secondary series within 1.4e-14.
- **Static Enzyme, native build** ([`results/compiled-native-stage2.json`](results/compiled-native-stage2.json)):
  - Stan spread at most 2.9e-11, gradient residual at most 1.8e-10;
  - the oracle within 3.1e-13;
  - native Julia within 1.9e-13 (values) and 1.3e-13 (gradients);
  - the secondary series within 1.3e-14.
  - Central differences within 8.2e-6 scaled. The largest gap is in
    `week_effect_prevalence_poisson`: its large Poisson counts give the
    step's rounding error its largest effect. Its gradient agrees with
    Stan's within 5.5e-13.
  - The refusals are as in stage 1: all thirteen.
- **Portable C on GCC and Clang**
  ([`results/compiled-gcc-stage2.json`](results/compiled-gcc-stage2.json),
  [`results/compiled-clang-stage2.json`](results/compiled-clang-stage2.json)):
  - the same nine-patch llvm-cbe writes the same `kernel.c` as stage 1's
    (sha256 `60ae5c05…`);
  - each build passes every check above with the same worst values, and
    refuses all thirteen malformed inputs;
  - the three libraries are bit-identical at all 33 points
    ([`results/builds-stage2.txt`](results/builds-stage2.txt)).

## The package's interface

`.rk_prepare(stan_data, model = "estimate_secondary")`, `.rk_log_prob` and
`.rk_trajectories` (R/rk.R) serve both programs through one table,
`.rk_program`. [`check_interface.R`](check_interface.R) binds the entries to
the development libraries and sources R/rk.R:

- **estimate_secondary:** all 19 configurations match Stan (spread 2.9e-11,
  gradient within 2.0e-10, secondary series within 1.2e-14). Each call
  repeats its bits and leaves the prepared inputs unchanged.
- **estimate_infections:** all 27 builder points give exactly the bits of
  the interface before it covered both programs.
- **Refusals:** an unknown model, an unknown trajectory, sampled delay
  parameters for `estimate_secondary`, and a point of the wrong length are
  all refused.

`check_installed.R` checks the same against the installed package, at
`estimate_secondary()`'s own builders' points (`make_points.R`, captured by
`build_check.sh`). In the package re-vendored through the ten-patch
llvm-cbe and installed from `b7c9da96`'s source archive, all 20 of those
configurations matched the package's Stan model at their three points:
Stan minus the density varied by at most 2.9e-11 within a configuration
(bound 1e-9), and the gradient and the secondary series stayed within the
check's bounds (5e-7 absolute or 2e-7 relative, and 1e-10 scaled). Each
call repeated its bits and left the prepared inputs unchanged.
