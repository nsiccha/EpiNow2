# The two simulations as cuts of the estimating models

Upstream runs two Stan programs to generate trajectories from supplied draws:
- `simulate_infections.stan`, which `simulate_infections()` and
  `forecast_infections()` run;
- `simulate_secondary.stan`, which `forecast_secondary()` runs.

In the RK source neither is a program. Each is a cut of its estimating program
in [`primary.jl`](../../generated/primary.jl), the same graph with some of its
values given:

- **`SIMULATE_INFECTIONS`** cuts `epinow2`.
  - Given per draw: the Rt trajectory `R`, `initial_infections`, `params`, the
    delay parameters (`delays.delay_params`), the nonparametric delay PMFs
    (`delays.delay_np_pmf_use`) and `day_of_week_simplex`.
  - Returns `infections`, upstream's simulated `reports` (the program's
    `obs_reports`), `r` and the overdispersion.
- **`SIMULATE_SECONDARY`** cuts `epinow2_secondary`.
  - Given per draw: the primary series, `params`, the delay parameters, the
    nonparametric delay PMFs and the simplex.
  - Returns `secondary` and the overdispersion.

The simulations' settings are data:
- **Infections:** the whole series is the observed window (`n_centre` is
  `n_time`), and there is no accumulation.
- **Secondary:** `predict` is `t - horizon + 1`, and there is no accumulation.
- **The initial infections:** upstream's `generate_infections` scales them by
  the growth rate when its `initial_as_scale` is set.
  - `forecast_infections()` and the estimating model set it.
  - `simulate_infections()` gives the initial infections as they are.
  - The shared `latent_infections` kernel now takes the same flag. The
    estimating model's data set it, as upstream hard-codes it.

## Not covered

`report_rng`'s draws of the counts are not covered, as the row says: a draw
cannot match Stan's random stream. The cuts return what it reads, the mean
series and the overdispersion.

## Upstream's forecasts read the data's nonparametric PMFs

Both simulation programs read the delays' `delay_np_pmf` from the fit's data,
never the posterior's `delay_np_pmf_use`:
- `forecast_infections()` passes `estimates$args`;
- `forecast_secondary()` passes `estimate$args`.

So with an estimated (Dirichlet) nonparametric delay, a forecast uses the
data's PMF in place of the posterior draws. `simulate_infections()` refuses
such delays outright.

The cuts take whichever PMFs the caller gives. Each comparison below gives
the cut the same PMFs as its reference.

## The points

[`make_points.R`](make_points.R) evaluates upstream's own programs, from the
installed package with zero chains.

**Configurations.**
- Six `estimate_infections` configurations, captured from the real
  builders:
  - Poisson, with plain delays;
  - negative binomial with scaling and a day-of-week effect;
  - population depletion on every day, with a lognormal generation time, a
    gamma reporting delay and truncation;
  - an estimated population with depletion in the forecast, the
    infectiousness growth rate, a three-day week and an estimated lognormal
    plus Dirichlet truncation;
  - estimated nonparametric delays;
  - a Weibull generation time (`delay_dist` 3 in the Stan data, since
    `gt_opts()` refuses it).
- The 20 `estimate_secondary` configurations of the
  [secondary model's](../secondary/README.md) stages 1 and 2.

**Draws.** Each configuration has three draws of the given values: the
estimating model's constrained values (rstan `constrain_pars`) at three
points around its initial values. The third draw replaces `R`, or the
primary, with a scenario of its own, as `forecast_infections(R = …)` and
`forecast_secondary(primary = …)` do.

**Upstream's value.**
- **`simulate_infections`:** `simulate_infections.stan`'s own deterministic
  outputs (`infections`, `reports`, `r`).
  - They come from one `Fixed_param` iteration of that program, which has no
    parameters, run as upstream runs it. No sampler moves, and `report_rng`'s
    draw is not read.
  - Each configuration runs with `initial_as_scale` 1 and 0, so 12 groups.
- **`simulate_secondary`:** this program returns only `report_rng`'s draws.
  Its upstream value is `estimate_secondary.stan`'s transformed `secondary`
  at the same values and data, with accumulation off.
  - That program carries a cumulative series from the observations through
    day `t`. So it gives the simulation's value at horizon 0, and at any
    horizon for a series that is not cumulative.
  - Each configuration runs at horizon 0 and 7, so 40 groups. Six of them,
    cumulative at horizon 7, are compared with the oracle only.

**The R oracle.** [`reference.R`](reference.R) computes every draw from the
delay, growth and secondary oracles. It agrees with upstream:
- within 6.2e-15 (scaled) on `simulate_infections.stan`'s outputs;
- within 1.4e-14 on the secondary series.

Upstream leaves `r`'s last days undefined for the infectiousness growth
rate, and the oracle leaves them undefined too.

**The Julia points.** [`points_jl.R`](points_jl.R) maps each group's data with
the package's `.rk_stan_data` or `.rk_secondary_stan_data`
([`points.jl`](points.jl)).

## Results

### Infections points unchanged

All 354 infections points are unchanged with the new `initial_as_scale`
flag: value, gradient, every trajectory and the coordinate order are
bit-identical ([`results/infections-unchanged.txt`](results/infections-unchanged.txt)).

### The cuts, native

[`check_simulations.jl`](check_simulations.jl),
[`results/check-simulations.json`](results/check-simulations.json): all 52
groups and 156 draws pass, with no failures.

- **`simulate_infections`:**
  - within 6.3e-15 (scaled) of upstream's `infections`, `reports` and `r`;
  - within 4.5e-15 of the oracle's.
- **`simulate_secondary`:**
  - within 1.2e-14 of upstream's secondary series;
  - within 1.5e-14 of the oracle's.
- **The overdispersion** equals the oracle's wherever `report_rng` reads it,
  for negative binomial observations.
- **Repeats and inputs.** Each call repeats its bits, also with another
  `eta` (below), and leaves the given values unchanged.

**What a cut takes but does not read.** Each cut is prepared once per group
by `simulation_cut`, with `ReactiveKernels.prepare(built.spec; have, want,
bound)` over the bound plan's data.
- RK requires every argument of a call the cut makes.
  `latent_infections` takes the Gaussian process noise, which it reads only
  when `estimate_r` is 0. So the infections cut also takes the process's
  weights `eta` (8 numbers in these groups), which none of its outputs
  reads. The secondary cut takes nothing it does not read.
  `check_simulations.jl`'s `SIMULATION_UNREAD` names them.
- The outputs are bit-identical with `eta` at 0 and at 0.3.
- Snag ReactiveKernels `cut-without-unco-546cd716` found that `eta`
  suffices, where the planner's message had suggested that the sampler's
  whole point was needed. The message is fixed in RK 0.1.597.

### The cuts, compiled

[`emit_cuts.jl`](emit_cuts.jl) translates each cut with `cpp_entry` over the
built spec, beside its program's data entry, and writes them as
`emit_cpp.jl` does.
- **One source per entry.** Each of the four entries gives one source over
  all of its program's groups
  ([`results/variants-cuts.txt`](results/variants-cuts.txt)): 12 for the
  infections cut, 40 for the secondary one. The secondary data entry is the
  same source as the estimating model's (`7b06fc1bcca4a0b4`,
  [`../secondary/results/variants-stage2.txt`](../secondary/results/variants-stage2.txt)).
- **The pipeline.** The secondary model's exporter and plugin, with RK's
  ten-patch llvm-cbe (`c57145d05`, which adds 64-bit Windows' 128-bit
  types), then `build_libraries.sh`: the native build from `optimized.ll`,
  and the portable C (`kernel.c` sha256 `f57bb51a…`) through R's GCC and
  through Clang 21.

[`check_cuts_compiled.R`](check_cuts_compiled.R) calls each build through
RK's generated R bindings. The data entry runs on the group's data, and its
record joins each draw's inputs. All 52 groups and 156 draws pass on every
build ([`results/compiled-cuts-native.json`](results/compiled-cuts-native.json),
[`-gcc`](results/compiled-cuts-gcc.json),
[`-clang`](results/compiled-cuts-clang.json)):
- **`simulate_infections`:**
  - within 5.2e-15 (scaled) of the native Julia cut;
  - within 5.3e-15 of upstream's;
  - within 4.8e-15 of the oracle's.
- **`simulate_secondary`:**
  - within 1.2e-14 of native Julia and of upstream;
  - within 1.4e-14 of the oracle.
- **The overdispersion** equals both references.
- **Repeats and inputs.** Each call repeats its bits with another `eta` and
  leaves its inputs unchanged.
- **Builds.** GCC's and Clang's outputs are bit-identical to the native
  build's at all 156 draws
  ([`results/builds-cuts.txt`](results/builds-cuts.txt)).
- **Malformed input.** All seven cases are refused, and the well-formed
  call then returns the same bits:
  - a given vector one element short (bounds, status 3);
  - a given value as character;
  - a given value missing;
  - for the infections cut, an `eta` one element too long (input shape,
    status 1). No output reads `eta`, so this case is recorded, not
    required.

**What the caller supplies.** The entry is a cut of `built.spec`, not of the
plan, so it needs three things beyond the documented plan-level inputs. All
three are reported as co-report `b4dff988` on the same snag. The user chose
a plan-level cut (decision `0x3xoxd`), `cpp_entry(built, plan; have, want)`,
whose entry takes the data by the model's own names. RK is building it.
- **Internal ports.** It takes each scalar datum a second time, under
  RKPPL's internal name `_rkppl_value_<name>`. These are 49 ports for the
  infections cut and 18 for the secondary one, each equal to the datum of
  that name. No data entry produces them, so `emit_cuts.jl` writes the
  plan's bound values into the inputs (`bound`), and the check passes them.
- **Output names.** The record names each output by its graph port
  (`obs_reports` for upstream's `reports`). The inputs map the cut's names
  to the ports (`outputs`).
- **The given values replace the data of the same name.** The secondary
  program's `primary` is both a datum, which its data entry reads, and the
  draw's given series.

Environment: RK `ac64db57b` (0.1.575), Julia 1.10.12, clang and opt 21,
static Enzyme plugin dogfood `8d0630fb`, llvm-cbe sha256 `5ed0064f…`.
