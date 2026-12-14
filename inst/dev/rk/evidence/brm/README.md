# `@brm` rebuild of `estimate_infections` and `estimate_secondary`

[brm_models.jl](../../generated/brm_models.jl) expresses EpiNow2's
`estimate_infections` and `estimate_secondary` models as composable, data-free
`@brm` declarations (`BRMBuilder` values assembled with `Base.merge`, no `@eval`)
on `BayesianRegressionModels.jl`'s ReactiveKernels backend (`RKBRMI`) and its
`EpiRenewal` epi layer.

## Ownership boundary

- **BayesianRegressionModels.jl** owns the statistical terms and laws:
  - `hsgp` (`:exp_quad`, `:matern12`, `:matern32`, `:matern52`, `:periodic`),
    supporting both Stan's `c = gp_L` scaling and explicit physical
    `domain = (gp_dom_lo, gp_dom_hi)` for fixed-basis next-day IS carry;
  - `rw(bp_week)` for weekly breakpoints (producing 0 coordinates and a zero
    path when `bp_n == 0`);
  - `Dirichlet(week_effect, 1.0)` for day-of-week reporting shares;
  - `censored_pmf` (with integer `shift`) for primary-censored parametric delay
    PMFs;
  - `family_by`, `restricted`, and `weighted`.
- **`EpiRenewal`** owns the plain renewal equation (`renewal(generation_pmf, R, past)`)
  and reporting delay convolution (`delay(reporting_pmf, I, past)`), including
  multi-patch (`H × P` matrix `past`) execution and `per_patch`.
- **EpiNow2** keeps its own domain helpers registered through BRM's
  `_rk_callable_source!` graph hook: delay-type composition, nonparametric
  Dirichlet-via-Gamma combining, Form-2 correlated bivariate-normal log-delay
  pushforward (`delay_params_bvn_z ~ Normal.(0, 1)`), truncation, weekly
  accumulation, converged Newton `R_to_r` (`epinow2_growth_rate`, Apache-2.0
  CDCgov provenance) and seeding (`epinow2_seeded_past`,
  `epinow2_seeded_past_patches`), `S`-denominator susceptible depletion
  (`use_pop ∈ {1, 2}`), back-calculation (`estimate_r == 0`), secondary report
  dynamics (`epinow2_secondary_reports`), and Rt / growth-rate post-processing.

## Tested pins

| Dependency | Version | Commit / source |
| --- | --- | --- |
| `BayesianRegressionModels` | `0.2.538` | `34d95be71219caa4145ddd496f7c670860a3fdb5` |
| `EpiRenewal` | `0.1.0` | `BayesianRegressionModels/examples/EpiRenewal@34d95be71` |
| `ReactiveKernels` | `0.1.636` | `4f3c3beb6cd16427810e9c258aec51a32504ea20` |
| `ReactiveKernelsPPL` | `0.1.396` | `ReactiveKernels/packages/ReactiveKernelsPPL@4f3c3beb6` |
| `StanBlocks` | `0.2.93` | `373fc62776a56adb8d45308d5a046fc65f477848` |
| `Enzyme` | `0.13.223` | `3974b26f308cc29aa979f12d0f9fcc0db44b8ac8` |
| `EpiNow2` base | — | `055a01c6ba69d22050c96f1ebbd96cdeb800df97` |

## BayesianRegressionModels 0.3.0

Version 0.3.0 reads `@brm` model code outside predictor formulas as Julia.
One law per observation is written with dots, as in
`cases .~ weighted.(Poisson.(expected_cases), weights(obs_weights))`.
Scalar priors and predictor formulas stay undotted. An empty report from
BRM's `tools/syntax_harvest.jl` does not show that a model builds: the
harvest skips the backend and cannot see the shape of a value returned by
one of EpiNow2's own functions, such as `expected_cases`. Build each
changed declaration with `RKBRMI` as well.

The declarations were checked with these revisions on Julia 1.10.12:

| Dependency | Version | Commit |
| --- | --- | --- |
| `BayesianRegressionModels`, `EpiRenewal` | `0.3.0`, `0.1.0` | `90eb261ed865e1aaf6a6177853ea8981d97fbdaf` |
| `ReactiveKernels` | `0.1.704` | `fbc66da9a453bd4165f08b5c5890e937013fa340` |
| `ReactiveKernelsPPL` (own repository) | `0.1.411` | `3ab017e69e899b2ec08d5d3f9f1621325dfbe725` |
| `StanBlocks` | `0.2.102` | `e8750dd23b1d5af5e97a75c89170a969493081cf` |
| `Enzyme` | `0.13.223` | `0b1958ee91c595a01e94d7d53bb948f3726fc9ba` |

- **Densities:** 17 models at three points each have the same value and
  gradient, bit for bit, as the undotted sources on BRM 0.2.590
  (`d9821f27`). They cover the three infection modes with the Matérn 3/2
  kernel, a fixed GP domain, every observation and prior fragment of both
  models, and the two-zone model.
- **Stan, `estimate_secondary`:** 20/20 groups pass.
- **Stan, `estimate_infections`:** 61 of the 118 groups were run and pass.
  They cover all 17 `(gp, mode)` classes and the three groups with recorded
  Stan exceptions. Outside those exceptions the worst density spread is
  `3.18e-12` and the worst absolute gradient difference `5.79e-10`.
- **`check_jax_and_drc.jl all`** passes with `CHECK_ENZYME=1`: JAX for
  infections, secondary and the two-zone model, the comparison with
  `primary.jl`, and the secondary `cpp_entry`.

The other 57 infection groups were not repeated on 0.3.0. Binding a
declaration to data took about 30 s there, because BRM's binding time doubles with
each chained assignment (snag
`BayesianRegressionModels/snags/builder-exponent-53370bcf`), and the check
binds once per group.

The pins above and the summary below describe the original 0.2.538 run.

## Verification summary (`summary.json`)

1. **Data-free `BRMBuilder` introspection** ([check_jax_and_drc.jl](check_jax_and_drc.jl)):
   `epinow2_infections_model()` (`85` columns, `3,527` `show` chars) and
   `epinow2_secondary_model()` (`65` columns, `2,169` `show` chars) inspect
   without data via `brm_columns` and `show`.
2. **Upstream Stan parity — `estimate_secondary` (20/20 groups, 60 points)**
   ([check_secondary.jl](check_secondary.jl)):
   One declaration (`epinow2_secondary_model()`) reused via `reprocess` across
   all 19 subsequent groups (`0` failures):
   - worst density spread `5.82e-11` (`< 1e-9`)
   - worst oracle diff `2.26e-14` (`<= 1e-10`)
   - worst gradient abs `1.75e-10` (`< 5e-7`), rel `4.44e-12` (`< 2e-7`)
   - worst trajectory cut `1.53e-14` (`<= 1e-10`)
3. **Upstream Stan parity — `estimate_infections` (118/118 groups, 354 points)**
   ([check_infections.jl](check_infections.jl)):
   All 17 `(gp, mode)` structural classes, `reprocess` reused `101/101` times
   (`0` fallbacks, `0` failures):
   - worst non-excepted density spread `5.98e-11` (`< 1e-9`)
   - worst non-excepted gradient abs `5.02e-8` (`< 5e-7`), rel `4.36e-8` (`< 2e-7`)
   - worst trajectory cuts: `gen_R` `2.95e-16`, `r` `1.77e-15`, `R_adj`
     `3.83e-16`, `infections` `7.60e-15`, `gp_noise` `1.03e-17` (all `<= 1e-10`)
   - recorded upstream Stan exceptions preserved: `excepted_spread = 8.68e-8`
     (`periodic_lower_scale_length100` Stan Bessel exception) and
     `excepted_grad_abs = 2.43e-3` (3 upstream `gradient_exception` groups).
   - in `backcalc_breakpoints_nb2_matern32` (`estimate_r == 0 && bp_n > 0`), the
     `:backcalc` declaration intentionally omits Stan's unused `bp_sd` /
     `bp_effects` nuisance coordinates; exact value/gradient equivalence after
     subtracting Stan's dead `bp_sd` Jacobian is verified (`spread = 2.13e-14`,
     `g_abs = 1.11e-15`, `cut = 4.43e-16`).
4. **DRC Form-2 BVN + shifted-gamma parity vs `primary.jl`**
   ([check_jax_and_drc.jl](check_jax_and_drc.jl), `part2_bvn`):
   3-point exact value and full 26-coordinate Enzyme gradient parity against
   `generated/primary.jl` (including Form-2 BVN Cholesky pushforward, negative
   `shift = -6`, `rw(bp_week)`, `hsgp` Matérn 3/2, `Dirichlet(7, 1)` DoW,
   weekly `accumulate`, and `EpiRenewal.renewal`/`delay`):
   - 3-point value spread `1.42e-14`
   - all-26-coordinate max gradient error `2.84e-14`
5. **Standalone Python/JAX (`jax_source` + CPU `kb-jax-python`, `jax.jit` +
   `jax.grad` + central-FD + 4-chain `jax.vmap`)**
   ([check_jax_and_drc.jl](check_jax_and_drc.jl)):
   - DRC infections with fixed `domain = (-20, 120)` (`T = 28`): `dim = 26`,
     `453,208` bytes, `val_rel = 0.0`, `fd_rel = 1.09e-8`, `vmap = true`;
     `reprocess` from `T = 28 -> 29` preserves the exact 26-coordinate layout.
   - `estimate_secondary` (`everything`, `obs_family = :negbin, prior_dispatch = :split`):
     `dim = 15`, `391,695` bytes, `val_rel = 5.48e-16`, `fd_rel = 1.06e-7`,
     `vmap = true`.
   - 2-zone pooled DRC (`(1 | zone)` + `hsgp(day; domain=(-15, 60), cov=:matern32, by=zone)`
     + shared Form-2 BVN shifted-gamma SI + `double_interval_censored` line-list
     reporting delay + `EpiRenewal.renewal`/`delay` patches): `dim = 25`,
     `395,047` bytes, native primal `-356.0724693` vs JAX `-356.0724693009565`,
     `fd_rel = 2.08e-7`, `vmap = true`.
6. **C++ emission (`cpp_entry`)**:
   - `epinow2_secondary_model(; obs_family = :negbin, prior_dispatch = :split)`
     emits `cpp_entry(...; gradient = :unconstrained)` cleanly (`585,742` bytes).
   - Note: items 2 and 3 ran immediately before the mathematically equivalent
     JAX-hoisting (`for`-loop Newton, top-level shape recipes) and
     `1.0 * obs[i - 1]` C++ type-unification edits; items 1, 4, 5, and 6 ran on
     the final committed `brm_models.jl`.

## Scope boundary and follow-up

This increment adds the `@brm` declarations and verification receipts under
`inst/dev/rk/` only. It does **not** alter `generated/primary.jl`, the vendored
C kernel (`src/epinow2.c`, `package/vendor.sh`), or any exported R API.
Re-vendoring EpiNow2's compiled C kernel from `brm_models.jl` (and checking the
4-GP shared-TU CRAN archive size against the 5 MB ceiling) is tracked as a
separate follow-up waiting on three upstream BRM `cpp_entry` snags:

- `BayesianRegressionModels/snags/rkbrmi-hsgp-cpp-0e2a48e0`
- `BayesianRegressionModels/snags/rkbrmi-rw-cpp-en-cdf08b45`
- `BayesianRegressionModels/snags/rkbrmi-family-by-81276f59`
