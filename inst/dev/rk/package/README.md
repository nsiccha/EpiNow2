# Private compiled model in EpiNow2

EpiNow2's package ships the compiled entries of two
[ReactiveKernelsPPL programs](../generated/primary.jl): `epinow2`, the model
of `estimate_infections()`, and `epinow2_secondary`, that of
`estimate_secondary()`. Each has:

- the log density over Stan's unconstrained parameters, with its gradient;
- a data entry that prepares the data-only inputs (such as the Gaussian
  process basis) once per data set;
- its trajectories: `R`, `infections`, `reports`, `obs_reports`, `R_adj`,
  `gen_R` and `r` for `epinow2`, and `secondary` for `epinow2_secondary`.

They are private. The package exports no new function or option, and
`estimate_infections()` and `estimate_secondary()` still fit with Stan.
Validation uses fixed points, with no fits or sampler chains, on Linux
x86_64.

## The route

[`vendor.sh`](vendor.sh) regenerates every vendored file at a named
ReactiveKernels (RK) commit, recording the tools' hashes:

1. [`emit_cpp.jl`](../evidence/rkppl/emit_cpp.jl) translates each entry once
   to portable C++ with RK's `cpp_entry`. It also writes RK's R bindings
   (`cpp_r_bindings`) and their Rcpp registration (`cpp_r_registration`).
   rstantools already defines `R_init_EpiNow2`, so the bindings are
   registered as Rcpp attributes beside the Stan modules. Sizes stay
   run-time inputs, and one source serves every data set: each entry emits
   the same source from all 118 reference groups (evidence/rkppl), and each
   secondary entry from all twenty secondary configurations
   (evidence/secondary). Both programs' entries go into one translation
   unit.
2. [`export_c.sh`](../evidence/rkppl/export_c.sh) runs RK's exporter. It
   compiles the C++ with clang 21, differentiates the density with static
   Enzyme (the LLVM 21 plugin built from native libEnzyme `9423ee9f`,
   default options), optimises at O2 and writes portable C with llvm-cbe,
   built with RK's llvm-cbe patch stack (RK `cec34e1a8`, including the
   indirect-call `memcpy` warning patch for `derivative_pool_destroy`).
   `llvm-cbe-int128.patch` lets the C compile for 64-bit Windows,
   `llvm-cbe-warnings.patch` removes CRAN `-Wall -pedantic` warnings
   (including `<stdlib.h>`/`<string.h>` library declarations for Darwin and
   Windows, mark-and-sweep removal of dead cyclic PHI webs, and `memcpy`
   recovery for opaque callback pointers), and
   `llvm-cbe-phi-coalescing.patch` coalesces PHI copies across edges without
   self-assignments.
3. RK's `benchmark/cpp_export/vendor.py` copies `kernel.c` and `kernel.h`
   unchanged to `src/rk_kernel.c` and `src/rk_kernel.h`, and the bindings to
   `src/rk_bindings.c` and `src/rk_exports.cpp`. It writes `inst/rk/`: the
   export manifest, the third-party `NOTICE`, the licence texts and
   `provenance.json`. The provenance records the RK commit and the hashes of
   its tools, the plugin and every vendored file, and the model's commit.

Run from the worktree root, under the host's compute allocation:

```sh
inst/dev/rk/package/vendor.sh RK_COMMIT ENZYME_DOGFOOD_COMMIT \
  LLVMEnzyme-21.so llvm-cbe BRM_COMMIT [--verify]
```

With `--verify`, `vendor.py` writes nothing to the package and instead
checks the regeneration against `inst/rk/provenance.json`. The current files
come from RK `3f8ed2ec3` (0.1.627, RKPPL 0.1.395, RKDK 0.1.27),
BayesianRegressionModels `8d7e3015` (0.2.531, supplying `StatisticalPreparation`
HSGP basis/spectral-weight helpers and `censored_pmf`), with model `primary.jl`
at `2a6bc446` (`da605148…`), Enzyme.jl `dogfood` `3974b26f` and the plugin from
libEnzyme `9423ee9f` (`9f20d0a8…`): `epinow2.cpp` `bcf22c68…`, llvm-cbe
`fae67893…` (RK `cec34e1a8`) and `kernel.c` `a03a13d0…`. Both programs' entries
passed `check_compiled.R` against Stan on the standalone build (`epinow2.so`
`8f3df0d3…`), and the installed package returns those builds' bits at every
developer point (Results, below). A later regeneration needs RK 0.1.627 or
later and BRM 0.2.531 or later (`StatisticalPreparation` C++ translations).

Enzyme differentiates each density itself, except for six functions whose
derivative rules RK generates and registers with it: the log gamma function,
the log rising factorial, the logs of the lower and upper regularised
incomplete gamma functions, `log(1 + exp(x))` and a bounded affine logistic
map. There is no hand-written derivative. `inst/rk/ATTRIBUTION` names the
model's sources and these rules.

[`R/rk.R`](../../../../R/rk.R) maps the package's own Stan data, the list
`estimate_infections()` passes to Stan, to the program's inputs:

- `.rk_prepare(stan_data, delay_params_sample, model)` runs the data entry
  once, for `model = "estimate_infections"` (the default) or
  `"estimate_secondary"`;
- `.rk_log_prob(prepared, upars, gradient = FALSE)` evaluates the density at
  Stan's unconstrained parameters, and its gradient in the same order;
- `.rk_trajectories(prepared, upars)` evaluates the trajectories.

One table, `.rk_program`, maps each model to its entries.

Parameters keep Stan's order, apart from the day-of-week simplex, which the
program takes first. `R/rk.R` contains no model equation or derivative.

## Checks

[`build_check.sh`](build_check.sh) builds the source package without
vignettes, installs it with the ordinary R toolchain and runs:

- **Developer points.** [`developer_bits.R`](developer_bits.R) records the
  exact results of the accepted library (standalone `epinow2.so`, SHA-256
  `8f3df0d3…`) at all 354 developer points of the 118 reference groups: the
  density's value and gradient and every trajectory. [`check_installed.R`](check_installed.R)
  requires the installed package to return the same bits, to repeat them, and
  to leave its inputs unchanged. `compiled_inputs.jl` (evidence/rkppl) writes
  the groups' inputs.
- **Real configurations.** [`builder_points.R`](builder_points.R) captures
  the data of nine `estimate_infections()` configurations just before the
  fitting call. At three points each it records the package's own Stan
  model's density, gradient and transformed parameters, from zero-chain
  evaluators. [`attribute_builders.R`](attribute_builders.R) adds the R
  oracle's `R_adj`, `gen_R` and `r`. Both read the earlier interface's data
  layout (`git show 194243bc^:R/rk.R`). Stan and RK differentiate the same
  Newton steps in `R_to_r()`, so compare their gradients directly in Stan
  order. Rebuild the package and recapture the points after changing the
  C++ headers. Through `R/rk.R`, Stan minus the density must be constant per
  configuration (spread below 1e-9), the gradient differences below 5e-7
  absolute and 2e-7 scaled, and the trajectories within 1e-10 of Stan's
  or the oracle's.
- **Secondary configurations.** `make_points.R` (evidence/secondary)
  captures the data of twenty `estimate_secondary()` configurations, the
  nine of stage 1 and the eleven of stage 2, and records the package's own
  Stan model's density, gradient and secondary series at three points
  each. Through `R/rk.R`, Stan minus the density must be constant per
  configuration (spread below 1e-9), the gradient within 5e-7 absolute and
  2e-7 scaled of Stan's, and the secondary series within 1e-10.
- **Malformed input.** Nineteen malformed calls must each fail with an R
  error: for example a wrong parameter length, an empty basis, an
  unsupported prior family, an unknown model or trajectory, and sampled
  delay parameters for `estimate_secondary`. A case that replaces an input
  must name one the data entry prepared, since an entry ignores an input it
  does not take. The same valid call must then return the same result.
- **Binary isolation.** RK's `benchmark/cpp_export/check_binary.py`
  installs the binary package into a fresh library with compilers, Julia,
  LLVM, llvm-cbe, the Enzyme plugin and the network blocked, and runs
  `check_installed.R` there.
- **The whole package.** `R CMD check --as-cran` reuses the install, with
  CRAN-mode test skips and fitting examples and vignettes disabled.
  [`measure_compile.py`](measure_compile.py) repeats R's compilation of
  `rk_kernel.c` to measure its time and memory.

[`check_dependencies.R`](check_dependencies.R) prepares a run-owned library
holding the current release of every package in the strong dependency
closure of DESCRIPTION.

| Configuration | Main components exercised |
| --- | --- |
| `no_gp` | Disabled GP and breakpoints, no reporting delay, Poisson observations |
| `matern32` | Estimated GP magnitude and length scale, breakpoints, fixed nonparametric delays |
| `se` | Estimated nonparametric generation and reporting delays, fixed NB2 dispersion and reporting fraction |
| `matern12` | Gamma magnitude and initial-Rt priors, fixed length scale and population, mixed parametric/composed delays, bounded reporting fraction |
| `matern52` | Fixed magnitude, Gamma length-scale and bounded Normal initial-Rt priors, estimated population and NB2 dispersion, parametric/estimated nonparametric truncation, three-day weekly effects, infectiousness-based growth |
| `periodic` | Lognormal magnitude and bounded Normal length-scale priors, GP on initial Rt, fixed future GP, accumulated/missing reports, observation weighting |
| `backcalc_reports` | Reports prior, periodic GP, mixed generation-time components and estimated reporting delay |
| `backcalc_infections` | Infections prior, squared-exponential GP and NB2 observations |
| `backcalc_none` | Back-calculation without a GP or incidence prior |

Together they cover a disabled GP and all five GP kernels, estimated and
fixed priors, breakpoints, day-of-week effects, observation scaling and
dispersion, parametric and nonparametric composed delays, truncation,
population depletion, accumulated reports and back-calculation. The program's
Weibull delay is the one component no configuration reaches: the package's
builders refuse Weibull delays ("Distributions passed to the model need to
be lognormal, gamma, fixed, or nonparametric"). The developer points still
cover it.

## Results

`build_check.sh` passed on the BRM 0.2.531 / RK 0.1.627 re-vendor (`primary.jl`
at `2a6bc446`) on Linux x86_64 with R 4.5.2 and GCC 15.2, running no fits or
chains:

- **Developer points.** The installed package returned the recorded bits at
  all 354 points of the 118 reference groups (`DEVELOPER_BIT_IDENTITY_PASS`),
  matching the standalone `epinow2.so` (`8f3df0d3…`) that passed
  `check_compiled.R` on all 118 groups against Stan (`stan_minus_model_spread`
  <= `5.94e-11`, `native_value_scaled` <= `4.14e-15`, `native_gradient_scaled`
  <= `2.22e-12`, and all 16 refusals). Repeat calls returned the same bits and
  left the inputs unchanged.
- **Real configurations.** All nine passed at their three points. Stan
  minus the density varied by at most `9.66e-13` within a configuration
  (`matern52`), and the gradient residuals and trajectories stayed within
  their tolerances.
- **Secondary configurations.** All twenty passed at their three points.
  Stan minus the density varied by at most `2.91e-11` within a configuration
  (`week_effect_prevalence_poisson`), and the gradient and the secondary
  series stayed within their bounds.
- **Malformed input.** All nineteen calls failed with an R error
  (`BOUNDARY_RECOVERY_PASS 19 cases; fits 0 chains 0`), and the valid call
  after each returned the same result.
- **Binary isolation.** The binary package installed and passed the same
  checks in a separate network namespace, with compilers and generation
  tools blocked (`BINARY_ISOLATION_PASS 72016d39…`).
- **Registration.** The loaded binary registers seventeen compiled
  routines (for `epinow2` the density, gradient, data and the seven
  trajectories; for `epinow2_secondary` the density, gradient, data and the
  secondary series; and the three daily-carry routines `coordinate_layout`,
  `daily_carry_rotation` and `daily_carry_recentre`), disables dynamic symbol
  lookup and exports nothing beginning with `.rk_`.
- **Daily carry (`src/rk_daily.*`).** Generated from `generated/daily.jl` at
  RK `3f8ed2ec3` (0.1.627) by `vendor_daily.sh` (`DAILY_VENDOR_VERIFY_PASS 5
  files`, `src/rk_daily.cpp` `783b82fb…`, 288,427 B). Needs no derivative and
  compiles directly as C++17 with 0 `-Wall -pedantic -Werror` warnings and 0
  CRAN-forbidden symbols (`nm -u`) on GCC 15.2 (with and without
  `-fno-exceptions`), Clang 21 (with and without `-fno-exceptions`) and
  Clang 22. `check_installed.R` (`DAILY_CARRY_PACKAGE_PASS mean_log_R_diff
  6.09e-17`) and `evidence/daily/check_installed_carry.R` (London 32-day
  layouts + `max_point_err = 3.50e-15`, `max_log_new_err = 0`, `max_p0_err =
  0`) pass on the installed package and in binary isolation.
- **Reproducibility.** A fresh `vendor.sh ... --verify` run passed with
  `VENDOR_VERIFY_PASS 9 files`, reproducing `kernel.c` (`a03a13d0…`),
  `kernel.h` (`f856a79e…`), the bindings, notices, licences and export
  intermediates byte-for-byte.
- **The whole package.** `build_check.sh` (`R CMD check --as-cran
  --no-vignettes --no-build-vignettes`, reusing the install) passed tests and
  examples with 0 errors, 0 RK warnings (the two warnings are the missing
  prebuilt `inst/doc` vignettes from `--no-build-vignettes`), and the same
  pre-existing notes (incoming metadata, `.I` in `filter_leading_zeros()`,
  `get_parameters_methods.Rd` S3 usage, `-mno-omit-leaf-frame-pointer`, and
  stripped binary `nm` output covered by the registration check above). A
  separate `R CMD build --no-manual` with vignettes built produced a
  4,217,733-byte (4.02 MB) source archive, below CRAN's 5 MB threshold.

| Artefact | Bytes |
| --- | ---: |
| Source archive, with vignettes (`R CMD build --no-manual`) | 4,217,733 |
| Source archive, without vignettes (`build_check.sh`) | 3,849,611 |
| Binary archive | 7,463,938 |
| Installed package | 14,787,256 |
| Shared library | 10,823,048 |
| `src/rk_kernel.c` | 19,755,662 |
| `src/rk_daily.cpp` | 288,427 |

The vignette-built source archive is 4,217,733 bytes (4.02 MB), below CRAN's
5,000,000-byte note threshold. `src/rk_kernel.c` is 19,755,662 bytes
(1,723,516 bytes at `gzip -9`).

R's compilation of `rk_kernel.c`, repeated alone, took 1 minute 26.5 seconds
(81.1 seconds of user CPU) and peaked at 1,594,532 kB. The whole install took
15 minutes 7.5 seconds (807.8 seconds of user CPU) and peaked at 5,782,608 kB.
`R CMD check`, reusing that install, took 4 minutes 53.1 seconds. The host was
shared, so elapsed times are indicative only.

The vendored sources compile without warnings under R's flags and under
CRAN's `-std=c11 -O2 -Wall -pedantic -Werror` flags: `rk_kernel.c` gives 0
warnings and 0 CRAN-forbidden symbols (`nm -u`) on GCC 15.2, Clang 21 and
Clang 22 (GCC prints one note on `llvm_fmul_f64x4`'s 32-byte-aligned ABI).
`rk_bindings.c` gives one warning, from R's own `R_ext/Boolean.h` under
`-pedantic`.

An R call of `.rk_epinow2_lp_gradient`, which `.rk_log_prob(gradient =
TRUE)` reaches, costs 0.30 to 0.52 times what it cost with the previous
vendor (RK `ac64db57b`). RK 0.1.598's reader reads the input list in one
pass. These are median µs per call over five interleaved rounds, at a
1-minute load near 53 on 32 CPUs, with values bit-identical between the
two:

| Configuration | Previous vendor | This vendor |
| --- | ---: | ---: |
| 15 days, Poisson | 64.5 | 19.0 |
| 15 days, NB2, Matérn 3/2 | 74.7 | 26.4 |
| 100 days, composed delays | 102.8 | 53.4 |
| 100 days, accumulated reports | 90.2 | 43.3 |

## The earlier generation

The package carried an earlier generation, from a hand-written kernel
(`primary_rt_delay`) before the ReactiveKernelsPPL rewrite. It was withdrawn
in `194243bc`; commit `4e276633` is the last that carries it. Its route
(`regenerate.py`, the bridge and wrapper generators, its own
`check_binary.py` and `tool_inventory.py`) and its installed results are in
this file at commit `29f385b4^`, where the historical stage scripts under
`evidence/` that call it also replay.
