# `@brm` rebuild of EpiNow2's models

[brm_models.jl](../../generated/brm_models.jl) expresses EpiNow2's
`estimate_infections`, `estimate_secondary` and `estimate_truncation` models as
composable, data-free `@brm` declarations (`BRMBuilder` values assembled with
`Base.merge`, no `@eval`) on `BayesianRegressionModels.jl`'s ReactiveKernels
backend (`RKBRMI`) and its `EpiRenewal` epi layer.

## Ownership boundary

- **BayesianRegressionModels.jl** owns the statistical terms and laws:
  - `hsgp` (`:exp_quad`, `:matern12`, `:matern32`, `:matern52`, `:periodic`,
    chosen from data by `cov_by` and switched off by `k = 0`), supporting both
    Stan's `c = gp_L` scaling and explicit physical
    `domain = (gp_dom_lo, gp_dom_hi)` for fixed-basis next-day IS carry;
  - `rw(bp_week)` for weekly breakpoints (producing 0 coordinates and a zero
    path when `bp_n == 0`);
  - `Dirichlet(week_effect, 1.0)` for day-of-week reporting shares;
  - `censored_pmf` (with integer `shift`) for primary-censored parametric delay
    PMFs;
  - `family_by`, `restricted`, and `weighted`.
- **`EpiRenewal`** owns the renewal equation
  (`renewal(generation_pmf, R, past; infect)`) and reporting delay convolution
  (`delay(reporting_pmf, I, past)`), including multi-patch (`H × P` matrix
  `past`) execution and `per_patch`.
- **EpiNow2** keeps its own domain helpers registered through BRM's
  `_rk_callable_source!` graph hook: delay-type composition, nonparametric
  Dirichlet-via-Gamma combining, Form-2 correlated bivariate-normal log-delay
  pushforward (`delay_params_bvn_z ~ Normal.(0, 1)`), truncation, weekly
  accumulation, converged Newton `R_to_r` (`epinow2_growth_rate`, Apache-2.0
  CDCgov provenance) and seeding (`epinow2_seeded_past`,
  `epinow2_seeded_past_patches`), the rule for susceptible depletion
  (`use_pop ∈ {1, 2}`) that it passes to `renewal` as `infect`,
  back-calculation (`estimate_r == 0`), secondary report dynamics
  (`epinow2_secondary_reports`), and Rt / growth-rate post-processing.

## Tested revisions

The vendored files and the compiled checks from R use these revisions, on
Julia 1.10.12:

| Dependency | Version | Commit |
| --- | --- | --- |
| `BayesianRegressionModels` | `0.3.46` | `7766d49b2bc70d03e3108f7595cca553db657931` |
| `ReactiveKernels` | `0.2.77` | `6685fc0cbc7f6432e2399caba7b6c2bafe50363d` |
| `ReactiveKernelsPPL` (own repository) | `0.2.65` | `73f46e89edf2caa02ee3517c409a449d29ed5da6` |
| `StanBlocks` | `0.2.112` | `c997aa5e879554ac0f606614db5f970e9d403037` |
| `Enzyme` | `0.13.224` | `589c06f925ea17a5f9ee5c70ab481e2c701b2b57` |

`EpiRenewal` comes from the BayesianRegressionModels checkout. The Stan checks
of all three programs, in Julia, from R and in WebAssembly, ran with these
revisions too, except Enzyme.jl, which was `d1fdb960`. Regenerating the
vendored files with `589c06f9` gives the same bytes.

[check_jax_and_drc.jl](check_jax_and_drc.jl) ran with `CHECK_ENZYME=1` at
these revisions, and every part passed. JAX matched native Julia for
infections, secondary and the two-zone model, and the secondary `cpp_entry`
was emitted. These declarations use the plain renewal equation, so JAX has
not run the depletion rule.

Its comparison with `primary.jl` (`part2_bvn`) needs Enzyme.jl `589c06f9` or
later, which loads libEnzyme `9e85705d`. [setup.sh](../rkppl/setup.sh)
requires that repair, `reverse_only_array_shadows`, and so refuses an older
commit. On Julia 1.10 an older one can lose the derivative of a parameter
that is read behind a branch, as in `id > 0 ? params[id] : value`, and then
used in a matrix product. With it `prepare_ad_pullback` returned zero for the
derivative of `delta_rt_1` in the Gaussian process's magnitude, which the
comparison needs. With the repair the values agree to 1.4e-14 and the
gradients to 2.1e-14.

The compiled models read their optional parameters this way, so the defect
could also affect an ordinary gradient in Julia. The comparisons with Stan's
gradient, which ran with `d1fdb960`, cover it: the groups estimate each
optional parameter at least once, and the magnitude and lengthscale under
every kernel. The vendored C kernel cannot carry the defect. The static
plugin's libEnzyme applies the faulty rule only with `-enzyme-julia-addr-load`
and to Julia's tracked pointers, and the export uses neither.

BRM 0.3 reads `@brm` model code outside predictor formulas as Julia. One law
per observation is written with dots, as in
`cases .~ weighted.(Poisson.(expected_cases), weights(obs_weights))`. Scalar
priors and predictor formulas stay undotted. An empty report from BRM's
`tools/syntax_harvest.jl` does not show that a model builds: the harvest skips
the backend and cannot see the shape of a value returned by one of EpiNow2's
own functions, such as `expected_cases`. Build each changed declaration with
`RKBRMI` as well.

## Original verification (`summary.json`)

This run used BRM 0.2.538 (`34d95be7`), ReactiveKernels 0.1.636 (`4f3c3beb6`)
with its ReactiveKernelsPPL 0.1.396, StanBlocks 0.2.93 (`373fc627`) and
Enzyme.jl `3974b26f`, on EpiNow2 `055a01c6`. The current Stan results are under
[One program for every data set](#one-program-for-every-data-set).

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

## Export requirements

BRM 0.2.548 supports C++ export of the HSGP terms. Version 0.2.549 adds
the default `family_by` priors and observations. BRM 0.2.568 requires
ReactiveKernels 0.1.672 or later for the weekly random walk's nested row
indices. BRM 0.2.581 with ReactiveKernels 0.1.689 adds the data entry that
prepares the weekly walk's levels and rows. ReactiveKernels 0.1.697 adds
the matrix concatenation used by the periodic Gaussian process's data
entry. Static gradients through the weekly walk's nested rows need an
LLVM 21 Enzyme plugin built from libEnzyme `105f4496` or later. BRM 0.2.589
with ReactiveKernels 0.1.704 adds `cov_by` and `k = 0`, which the default
declaration needs. The declarations are written for BRM 0.3. BRM 0.3.7 adds
the data entry that takes only the declaration's data and derives BRM's own
inputs from it, such as the length of each parameter block and the Gaussian
process's settings, which [emit_cpp.jl](emit_cpp.jl) uses. From
ReactiveKernelsPPL 0.2.61 the data entry also prepares what submodels derive
from data alone, such as the Gaussian process's basis. Before it, the
gradient rebuilt them at every call, which made it 1.4 to 3.6 times as slow
as the hand-written kernel's with a Gaussian process. The `infect` rule
needs BRM 0.3.44.

### Standalone export environment

The six-argument form of [setup.sh](../rkppl/setup.sh) resolves a separate
build directory for the BRM declarations. It needs Python 3.11 or later,
the local package mirrors and the Julia resolver used for the package
build. Run from the repository root with a fresh directory per set of
commits. The arguments select ReactiveKernels, Enzyme.jl, BRM, the
standalone ReactiveKernelsPPL package and StanBlocks, in that order.

```sh
build=$(mktemp -d)
bash inst/dev/rk/evidence/rkppl/setup.sh \
  6685fc0cbc7f6432e2399caba7b6c2bafe50363d \
  589c06f925ea17a5f9ee5c70ab481e2c701b2b57 \
  7766d49b2bc70d03e3108f7595cca553db657931 \
  73f46e89edf2caa02ee3517c409a449d29ed5da6 \
  c997aa5e879554ac0f606614db5f970e9d403037 "$build"
```

These are the [tested revisions](#tested-revisions). To skip the package precompile
workloads, write a `LocalPreferences.toml` with `precompile_workload = false`
under `[ReactiveKernels]`, `[ReactiveKernelsPPL]` and
`[ReactiveKernelsDistributionKernels]` into `$build/env` before running the
script. The workloads do not change the emitted code.

Use `--project="$build/env"` for Julia. The distribution kernels come
from the ReactiveKernels checkout and EpiRenewal comes from BRM. The
consumer project pins Distributions, SpecialFunctions and StatsFuns so
both model layers use the same numerical libraries. The three-argument
form of the script retains the environment for the vendored build.

The results above cover the stated revisions and entry points. The
[package checks](../../package/README.md) cover the vendored C kernel
in `src/rk_kernel.c`. The browser module has its own
[runtime checks](../../browser/README.md).

## One program for every data set

`epinow2_infections_model()` is one declaration whose data choose the Gaussian
process (`gp_on`, `gp_type`, `nu`, `gp_M`) and the infections model
(`estimate_r`, `use_pop`), as in upstream's Stan model. The paths a data set
does not use are empty vectors. `gp` and `mode` still fix a choice in the
declaration.

[check_infections.jl](check_infections.jl) binds the declaration once and moves
it to the other 117 groups with `reprocess`. All 118 groups (354 points) pass.
With `fixed` as its fifth argument it checks the declarations that fix the GP
and the mode instead. Eight groups covering 7 of the 17 `(gp, mode)`
combinations passed that way: renewal with Matérn 3/2, periodic and no GP,
depletion with Matérn 3/2 and no GP, and back-calculation with Matérn 3/2 and
squared exponential.

Only 25 of the 118 groups have trajectories in the Stan reference. The other 93
are compared with Stan in value and gradient, and the compiled checks only
require their trajectories to evaluate.

Building the first model from the declaration took 263 seconds on a busy host,
and a second one in the same session 16 seconds. `reprocess` repeats neither.

[check_truncation.jl](check_truncation.jl) does the same for
`epinow2_truncation_model()` across 14 groups, which
[its notes](../truncation/README.md) describe.

Upstream's data reach all three programs through kernels in
[brm_models.jl](../../generated/brm_models.jl) that derive the declarations'
data. Julia uses them when it binds a declaration, and the export compiles them
as one more entry, so R and the browser need no copy of the derivation.

### Export

[emit_cpp.jl](emit_cpp.jl) emits three programs, `epinow2`,
`epinow2_secondary` and `epinow2_truncation`, as one translation unit. Each has
an entry deriving the declaration's data from upstream's, BRM's data entry for
everything the other entries need beyond it, the sampler density with its
static gradient and one entry returning every trajectory. The
[package emitter](../rkppl/emit_cpp.jl) writes the shared C++
source, header, R bindings, registration and Wasm bindings, and `programs.tsv`
names the reference group that bound each program. Choose a fresh output
directory. The script does not replace package files.

The static gradients used a Linux x86_64 LLVM 21.1.8 Enzyme plugin built
from `nsiccha/Enzyme` `105f4496` (`LLVMEnzyme-21.so`, SHA-256
`ef2835de8c7a51034fbd5de8f2444b7cc618cc149c6e1e27efec6e674030d17c`) with
ordinary static reverse mode. The portable C came from LLVM CBE `a13fcf3b`
with ReactiveKernels' patches (SHA-256 `b4bb4b80…`),
through [export_c.sh](../rkppl/export_c.sh)'s `export.py` call, on Julia
1.10.12 and the [environment above](#standalone-export-environment).

| Output | One program | Three modes | 17 combinations |
| --- | --- | --- | --- |
| `epinow2.cpp` | 6,178,172 | 6,596,249 | 27,577,956 |
| `kernel.c` | 16,984,769 | 27,351,190 | 77,917,589 |
| `kernel.c` with `gzip -9n` | 1,565,249 | 2,203,475 | 6,354,517 |
| `kernel.h` | 229,995 | 155,609 | 726,050 |
| GCC 15.2.0 shared object | 1,798,744 | 2,334,976 | 4,798,296 |
| Clang 21.1.8 shared object | 1,923,808 | 2,617,160 | 7,621,568 |
| Wasm module (`--matvec loop`, wasi-sdk 34.0) | 1,362,445 | not built | 4,527,332 |

Sizes are in bytes and every unit includes secondary. The one-program unit is
the vendored one. Only it includes truncation, has the input entries and
prepares the submodels' arrays once. Without truncation it was 13,603,641
bytes of C, 1,265,110 compressed. The truncation program adds its own entries
(1.7 MB of C) and Enzyme's derivatives of the functions it shares with the
others (2.0 MB). The three-mode unit takes
the GP from data and fixes the mode. It was built for its size only, from the
declaration before `epinow2_sampled_generation_pmf` skipped absent delay
samples. The 17-combination unit came from BRM 0.2.581 and ReactiveKernels
0.1.697. The kernel vendored before, from `primary.jl`, was 19,755,662 bytes
and 1,723,504 compressed. [The package's notes](../../package/README.md) give
the size of the source archive.

Enzyme's log (`export/enzyme.log`) holds 8 `Mismatched activity` warnings.
Each is at a pointer that can refer to memory Enzyme takes as constant or empty,
whose derivative it then assumes to be zero. No warning shows whether that
assumption holds,
so the evidence for the gradient is its agreement with Stan and with central
differences at every group below. GCC and Clang compiled
`kernel.c` under `-std=c11 -O2 -Wall -pedantic -Werror -fPIC` and linked it with
`-Wl,--no-undefined -lm`. The Wasm module has no imports.

### Speed

Time a new export before running the checks below: a correct kernel that is
slower than the one the package ships is not a candidate.
[time_gradient.R](time_gradient.R) compares two builds of the package's
compiled kernel, each driven by its own commit's `R/rk.R`, with Stan on the
same data and at the same point.

```sh
Rscript --vanilla "$evidence/brm/time_gradient.R" \
  shipped.so shipped-rk.R new.so R/rk.R builder-attributed-program.rds \
  timing.json
```

`package/build_check.sh` writes the points file. Each library holds one
commit's `src/rk_kernel.c` and `src/rk_bindings.c`.

The vendored kernel, with the truncation program, against the one it replaces
(`ceaa91dd`) and against Stan, on `estimate_infections()`'s gradient, as the
median of 41 paired rounds with a 95 % bootstrap interval, at a load of 38 to
52 on 32 CPUs. Below 1 the vendored kernel is faster:

| Configuration | Vendored / replaced | Vendored / Stan |
| --- | --- | --- |
| `matern32` (the package's default) | 1.03 (0.95 to 1.09) | 0.95 (0.83 to 1.04) |
| `no_gp` | 0.97 (0.92 to 1.05) | 0.77 (0.73 to 0.83) |
| `backcalc_infections` | 1.02 (1.00 to 1.05) | 0.90 (0.81 to 0.93) |
| `backcalc_none` | 1.05 (1.00 to 1.09) | 0.80 (0.72 to 0.87) |
| `se` | 1.03 (0.99 to 1.09) | 0.92 (0.86 to 1.00) |
| `backcalc_reports` | 1.08 (0.97 to 1.15) | 0.89 (0.78 to 0.97) |
| `matern12` | 1.02 (0.95 to 1.08) | 0.82 (0.76 to 0.89) |
| `periodic` | 1.02 (0.93 to 1.09) | 0.64 (0.58 to 0.69) |
| `matern52` | 1.00 (0.96 to 1.10) | 0.86 (0.83 to 0.92) |

Seven of the nine intervals contain 1, and the other two, both
back-calculation, start at 1.00. The kernel it replaces was between 0.64 and
1.02 times the time of the hand-written kernel before it on the same
configurations.

This needs R bindings from ReactiveKernels 0.2.77 or later, which remember
where a named list's inputs are. Earlier ones search the list's 203 names on
every call: with the same kernel, they made `matern32` 1.28 times as slow as the
hand-written kernel. A caller that alternates between lists with different
names still pays for the search.

### Compiled checks

[check_infections.jl](check_infections.jl),
[check_secondary.jl](check_secondary.jl) and
[check_truncation.jl](check_truncation.jl) write every group's reference points
in program coordinates when given an output directory. With an Rt path, the Stan
gradient after the predicted growth-rate correction is mapped to BRM's `log R0`
and standardised breakpoint coordinates, and the stored correction is zero.
Back-calculation keeps Stan's coordinates and correction and omits the unused
breakpoint coordinates.

```sh
evidence=inst/dev/rk/evidence
unit=$build/unit
points=$build/compiled-points
python3 "$evidence/rkppl/rkppl_points.py" "$build/points.jl"
julia --startup-file=no --project="$build/env" "$evidence/brm/emit_cpp.jl" \
  "$unit" "$build/points.jl"
# Here export "$unit" to C and Wasm and build "$unit/epinow2.so", as below.
julia --startup-file=no --project="$build/env" \
  "$evidence/brm/check_infections.jl" "$build/points.jl" all \
  "$points/infections.json" "$points"
julia --startup-file=no --project="$build/env" \
  "$evidence/brm/check_secondary.jl" "$points"
julia --startup-file=no --project="$build/env" \
  "$evidence/brm/check_truncation.jl" "$points"
for program in epinow2 epinow2_secondary epinow2_truncation; do
  Rscript --vanilla "$evidence/rkppl/check_compiled.R" "$unit/epinow2.so" \
    "$points/$program-points.json" "$points/$program-native.json" \
    "$points/$program-compiled.json" "$program"
  node "$evidence/brm/check_wasm.mjs" "$unit" \
    "$points/$program-points.json" "$program"
done
```

`epinow2.so` links the GCC object with the generated R bindings
(`R CMD SHLIB -o epinow2.so gcc.o bindings_r.c -lm`, R 4.5.2). The Wasm
module links the generated Wasm bindings with `export.py`'s
`--target wasm32-wasip1` route. Node 26.14.0 ran
[check_wasm.mjs](check_wasm.mjs).

All three runtimes passed every group: 118 infection groups with 354
points, 20 secondary groups with 60 points and 14 truncation groups with 42
points. The inputs the compiled entry derives from upstream's data equal
Julia's in every field. The compiled checker also ran 11 malformed-input
refusals for infections, 17 for secondary and 15 for truncation.

| Largest difference | Julia | C from R | Wasm from Node |
| --- | --- | --- | --- |
| Stan density offset spread | 5.93e-11 | 5.85e-11 | 5.88e-11 |
| Absolute gradient residual | 5.02e-8 | 5.02e-8 | 5.02e-8 |
| Scaled gradient residual | 4.36e-8 | 2.84e-8 | 2.84e-8 |
| Trajectory cut, scaled | 1.53e-14 | 1.51e-14 | 1.55e-14 |
| Secondary oracle density, scaled | 8.73e-14 | 9.28e-14 | 8.45e-14 |
| Truncation: Stan density offset spread | 2.33e-10 | 2.33e-10 | 2.33e-10 |
| Truncation: absolute gradient residual | 2.20e-8 | 2.20e-8 | 2.20e-8 |
| Truncation: scaled gradient residual | 1.22e-10 | 1.22e-10 | 1.22e-10 |
| Truncation: trajectory cut, scaled | 2.04e-12 | 2.19e-12 | 2.39e-12 |
| Truncation: oracle density, scaled | 3.34e-13 | 2.42e-13 | 3.49e-13 |

The compiled values and gradients matched the native Julia results to
1.92e-13 and 2.02e-12 (scaled), and central differences to 7.24e-6, within the
checker's 1e-5. Truncation has the largest value and central differences, and
infections and secondary stay at 1.33e-14 and 1.88e-6. The recorded Stan
exceptions are unchanged: a density spread of 8.68e-8 in
`periodic_lower_scale_length100` and gradient residuals up to 2.43e-3 in
the three `gradient_exception` groups.
