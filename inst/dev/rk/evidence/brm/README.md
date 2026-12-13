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

## Export requirements

BRM 0.2.548 supports C++ export of the HSGP terms. Version 0.2.549 adds
the default `family_by` priors and observations. BRM 0.2.568 requires
ReactiveKernels 0.1.672 or later for the weekly random walk's nested row
indices. BRM 0.2.581 with ReactiveKernels 0.1.689 adds the data entry that
prepares the weekly walk's levels and rows. ReactiveKernels 0.1.697 adds
the matrix concatenation used by the periodic Gaussian process's data
entry. Static gradients through the weekly walk's nested rows need an
LLVM 21 Enzyme plugin built from libEnzyme `105f4496` or later.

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
  3803d923511f2a996dcd502fc6ee6f0d057bea34 \
  0b1958ee91c595a01e94d7d53bb948f3726fc9ba \
  374db1e6a9673d78cc4d88b41d261270aaa9f2eb \
  e3519030df95081ab2bd09e80cef0a46b4751244 \
  002fd1d8f9708461948286d98c96df214a236202 "$build"
```

These are ReactiveKernels 0.1.697, Enzyme.jl 0.13.223, BRM 0.2.581,
ReactiveKernelsPPL 0.1.404 and StanBlocks. To skip the package precompile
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

### C++ export diagnostics

[emit_cpp.jl](emit_cpp.jl) binds one representative of each observed
`(gp, mode)` combination and one secondary group. All 20 secondary groups
use the same declaration. Each class contributes a sampler density and
its static gradient, a data preparation entry and a trajectory entry.
The [package emitter](../rkppl/emit_cpp.jl) writes the shared C++ source,
header, R bindings, registration and Wasm bindings. `programs.tsv` lists the
class names and the reference groups used to bind them.

Run this example after resolving the environment above. Choose a fresh
output directory so a failed run cannot be mistaken for an earlier build.

```sh
evidence=inst/dev/rk/evidence
python3 "$evidence/rkppl/rkppl_points.py" "$build/points.jl"
julia --startup-file=no --project="$build/env" "$evidence/brm/emit_cpp.jl" \
  "$build/four" "$build/points.jl" epi_backcalc_exp_quad \
  epi_backcalc_matern12 epi_backcalc_matern32 epi_backcalc_matern52 \
  epinow2_secondary
```

Omit the class names to require all 17 infection classes and secondary.
The defaults cover `epi_<gp>` for renewal, `epi_depletion_<gp>` and
`epi_backcalc_<gp>` where the fixtures contain each combination.
The script stops on an unsupported entry before writing the shared unit.
It does not replace package files.

With BRM 0.2.581 and ReactiveKernels 0.1.697, all 54 entries emitted for
the 17 infection classes and secondary: the sampler density with its
gradient, the data entry and the trajectory entry of each. The renewal
data entry derives the walk's fitted levels, step count, nested rows and
observation positions from the raw inputs. On BRM 0.2.568 and
ReactiveKernels 0.1.677 the data entry had failed for all 11 renewal and
depletion classes and for periodic back-calculation.

### Complete export

All 17 infection classes and secondary compiled together as one
translation unit with the revisions in the
[environment above](#standalone-export-environment) and Julia 1.10.12.
The static gradients used a Linux x86_64 LLVM 21.1.8 Enzyme plugin built
from `nsiccha/Enzyme` `105f4496` (`LLVMEnzyme-21.so`, SHA-256
`ef2835de8c7a51034fbd5de8f2444b7cc618cc149c6e1e27efec6e674030d17c`) with
ordinary static reverse mode. The portable C came from LLVM CBE
`b1f67b811` through [export_c.sh](../rkppl/export_c.sh)'s `export.py` call.

| Output | Bytes |
| --- | --- |
| `epinow2.cpp` from `emit_cpp.jl` (54 entries) | 27,577,956 |
| `kernel.c` | 77,917,589 |
| `kernel.c` with `gzip -9n` | 6,354,517 |
| `kernel.h` | 726,050 |
| GCC 15.2.0 shared object | 4,798,296 |
| Clang 21.1.8 shared object | 7,621,568 |
| Wasm module (`--matvec loop`, wasi-sdk 34.0) | 4,527,332 |

The static export took 3.6 minutes on one CPU and printed no
`Mismatched activity` warnings. GCC and Clang compiled `kernel.c` under
`-std=c11 -O2 -Wall -pedantic -Werror -fPIC` and linked it with
`-Wl,--no-undefined -lm`. GCC prints the same one note on
`llvm_fmul_f64x4`'s 32-byte-aligned argument as for the vendored kernel.
The Wasm module has no imports.

[check_infections.jl](check_infections.jl) and
[check_secondary.jl](check_secondary.jl) write every group's reference
points in program coordinates when given an output directory. For the
renewal classes, the Stan gradient after the predicted growth-rate
correction is mapped to BRM's `log R0` and standardised breakpoint
coordinates, and the stored correction is zero. The back-calculation
classes keep Stan's coordinates and correction and omit the unused
breakpoint coordinates. Each class gets `<program>-points.json` and the
native Julia results in `<program>-native.json`.

```sh
unit=$build/full    # emit_cpp.jl output with export/, epinow2.so and wasm/
points=$build/compiled-points
julia --startup-file=no --project="$build/env" \
  "$evidence/brm/check_infections.jl" "$build/points.jl" all \
  "$points/infections.json" "$points"
julia --startup-file=no --project="$build/env" \
  "$evidence/brm/check_secondary.jl" "$points"
for program in $(cut -f1 "$unit/programs.tsv"); do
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
points and 20 secondary groups with 60 points. The native Julia checks
reused one declaration per class through `reprocess` 101 times for the
infection groups and 19 times for secondary. The compiled checker ran
seven malformed-input refusals per infection class and 13 for secondary.

| Largest difference | Julia | C from R | Wasm from Node |
| --- | --- | --- | --- |
| Stan density offset spread | 5.93e-11 | 5.85e-11 | 5.88e-11 |
| Absolute gradient residual | 5.02e-8 | 5.02e-8 | 5.02e-8 |
| Scaled gradient residual | 4.36e-8 | 2.84e-8 | 2.84e-8 |
| Trajectory cut, scaled | 1.53e-14 | 1.51e-14 | 1.55e-14 |
| Secondary oracle density, scaled | 8.73e-14 | 9.28e-14 | 8.45e-14 |

The compiled values and gradients matched the native Julia results to
1.33e-14 and 2.02e-12 (scaled), and central differences to 1.88e-6. The
recorded Stan exceptions are unchanged: a density spread of 8.68e-8 in
`periodic_lower_scale_length100` and gradient residuals up to 2.43e-3 in
the three `gradient_exception` groups.

The archive size does not pass. The kernel compresses to 6.35 MB, against
1.72 MB for the vendored kernel, whose vignette-built source archive
measured 3.93 MB of the 5 MB limit. The three renewal Matérn classes
produce the same ReactiveKernels program text, because ν reaches the
program through the `gp_noise_spectrum` input. The entries for
`epi_matern12`, `epi_matern52`, `epi_depletion_matern12`,
`epi_backcalc_matern12` and `epi_backcalc_matern52`, which repeat a
Matérn class of the same mode, account for 16.1 MB of `kernel.c`. One
program for every class needs the GP kind and the renewal, depletion or
back-calculation mode chosen from data, which BRM's `hsgp` does not yet
offer for the kind.
