# Private compiled models in EpiNow2

EpiNow2's package ships the compiled entries of three
[`@brm` declarations](../generated/brm_models.jl): `epinow2`, the model of
`estimate_infections()`, `epinow2_secondary`, that of `estimate_secondary()`,
and `epinow2_truncation`, that of `estimate_truncation()`. Each has:

- an input entry that derives the model's own data from the list the package
  passes to Stan;
- a data entry that prepares what the density needs of them once per data set,
  such as the Gaussian process's spectral inputs;
- the log density over the program's unconstrained parameters, with its
  gradient;
- an entry returning its trajectories: `R`, `infections`, `reports`,
  `obs_reports`, `R_adj`, `gen_R` and `r` for `epinow2`, `secondary` for
  `epinow2_secondary`, and `truncation_cmf`, `trunc_obs`, `recon_obs` and
  `pointwise` for `epinow2_truncation`.

The daily update's three carry entries ([daily.jl](../generated/daily.jl)) are
shipped beside them.

They are private. The package exports no new function or option, and
`estimate_infections()`, `estimate_secondary()` and `estimate_truncation()`
still fit with Stan.
Validation uses fixed points, with no fits or sampler chains, on Linux
x86_64.

## The route

[`vendor.sh`](vendor.sh) regenerates every vendored file at named commits of
ReactiveKernels (RK), BayesianRegressionModels (BRM) and their dependencies,
recording the tools' hashes:

1. [`emit_cpp.jl`](../evidence/brm/emit_cpp.jl) translates each entry once to
   portable C++ with RK's `cpp_entry`. It also writes RK's R bindings
   (`cpp_r_bindings`) and their Rcpp registration (`cpp_r_registration`).
   rstantools already defines `R_init_EpiNow2`, so the bindings are
   registered as Rcpp attributes beside the Stan modules. Sizes, the Gaussian
   process and the infections model stay run-time inputs, so one source serves
   every data set. All three programs' entries go into one translation
   unit.
2. [`export_c.sh`](../evidence/rkppl/export_c.sh) runs RK's exporter. It
   compiles the C++ with clang 21, differentiates the densities with static
   Enzyme (an LLVM 21 plugin, default options), optimises at O2 and writes
   portable C with llvm-cbe, built with RK's llvm-cbe patch stack. The patches
   let the C compile for 64-bit Windows and without the warnings CRAN's
   `-Wall -pedantic` would give.
3. RK's `benchmark/cpp_export/vendor.py` copies `kernel.c` and `kernel.h`
   unchanged to `src/rk_kernel.c` and `src/rk_kernel.h`, and the bindings to
   `src/rk_bindings.c` and `src/rk_exports.cpp`. It writes `inst/rk/`: the
   export manifest, the third-party `NOTICE`, the licence texts and
   `provenance.json`. The provenance records the commits, and the hashes of
   the tools, the plugin, the model and every vendored file.

Run from the worktree root, under the host's compute allocation:

```sh
inst/dev/rk/package/vendor.sh RK_COMMIT ENZYME_DOGFOOD_COMMIT \
  LLVMEnzyme-21.so llvm-cbe BRM_COMMIT RKPPL_COMMIT STANBLOCKS_COMMIT \
  BUILD_DIR [--verify]
inst/dev/rk/package/vendor_daily.sh BUILD_DIR/env BUILD_DIR/rk [--verify]
```

`BUILD_DIR` receives the checkouts and the Julia environment. With `--verify`,
nothing is written to the package: the regeneration is compared with
`inst/rk/provenance.json`. [The declarations' notes](../evidence/brm/README.md)
list the tested revisions.

Enzyme differentiates each density itself, except for five functions whose
derivative rules RK generates and registers with it: the log gamma function,
the log rising factorial, the logs of the lower and upper regularised
incomplete gamma functions, and the matrix-vector product. There is no
hand-written derivative. `inst/rk/ATTRIBUTION` names the model's sources and
these rules.

[`R/rk.R`](../../../../R/rk.R) passes the package's own Stan data, the list
each model's function gives to Stan, to the programs under their field names:

- `.rk_prepare(stan_data, delay_params_sample, model)` runs the input and data
  entries once, for `model = "estimate_infections"` (the default),
  `"estimate_secondary"` or `"estimate_truncation"`;
- `.rk_log_prob(prepared, unconstrained, gradient = FALSE)` evaluates the
  density, and its gradient, at a point in the program's coordinates;
- `.rk_trajectories(prepared, unconstrained, which)` evaluates the
  trajectories;
- `.rk_daily_carry(src, dst, unconstrained)` carries a draw of one day's model
  to a later day's.

One table, `.rk_program`, maps each model to its entries. `R/rk.R` contains no
model equation or derivative.

The programs' coordinates differ from Stan's in order and, with an Rt path, in
two places: the first day's reproduction number within its prior's bounds
replaces the mean of log Rt, and the weekly random-walk steps are divided by
their scale. [`program_points.R`](program_points.R) converts Stan's points,
densities and gradients for the checks, using Stan alone.

## Checks

[`build_check.sh`](build_check.sh) builds the source package without
vignettes, installs it with the ordinary R toolchain and runs:

- **Reference points.** [`check_compiled.R`](../evidence/rkppl/check_compiled.R)
  holds the installed entries to the 118 infection, 20 secondary and 14
  truncation reference groups that
  [the declarations' checks](../evidence/brm/README.md) write:
  Stan's density and gradient, native Julia's results, the trajectories and
  the derived inputs, and refused malformed input.
- **Real configurations.** [`builder_points.R`](builder_points.R) captures
  the data of nine `estimate_infections()` configurations just before the
  fitting call. At three points each it records the package's own Stan
  model's density, gradient and transformed parameters, from zero-chain
  evaluators. [`attribute_builders.R`](attribute_builders.R) adds the R
  oracle's `R_adj`, `gen_R` and `r`. Both read the earlier interface's data
  layout (`git show 194243bc^:R/rk.R`). Stan and the kernel differentiate the
  same Newton steps in `R_to_r()`. Through `R/rk.R`, Stan minus the density
  must be constant per configuration (spread below 1e-9), the gradient
  differences below 5e-7 absolute and 2e-7 scaled, and the trajectories within
  1e-10 of Stan's or the oracle's. Rebuild the package and recapture the
  points after changing the C++ headers.
- **Secondary configurations.** `make_points.R` (evidence/secondary)
  captures the data of twenty `estimate_secondary()` configurations and
  records the package's own Stan model's density, gradient and secondary
  series at three points each, held to the same bounds.
- **Truncation configurations.** `make_points.R` (evidence/truncation)
  does the same for the fourteen `estimate_truncation()` configurations
  [its notes](../evidence/truncation/README.md) list, with the cumulative
  delay, the expected and reconstructed snapshots and the pointwise log
  likelihood. Without a likelihood, every pointwise term must be zero.
- **Malformed input.** Malformed calls must each fail with an R error, and the
  same valid call must then return the same result. A case that replaces an
  input must name one the entry reads, since an entry ignores an input it does
  not take.
- **Daily carry.** On two configurations, one with a bounded initial-Rt prior,
  a carry to the same day changes nothing, a carry to the next day keeps the
  mean of log Rt, and its log Jacobian matches central differences.
- **Binary isolation.** RK's `benchmark/cpp_export/check_binary.py`
  installs the binary package into a fresh library with compilers, Julia,
  LLVM, llvm-cbe, the Enzyme plugin and the network blocked, and runs
  `check_installed.R` there.
- **The whole package.** `R CMD check --as-cran` reuses the install, with
  CRAN-mode test skips and fitting examples and vignettes disabled. The
  package's own tests include `test-rk.R`, which holds one data set of each
  model to Stan's density and gradient; [`test_points.R`](test_points.R)
  writes its points. [`measure_compile.py`](measure_compile.py) repeats R's
  compilation of `rk_kernel.c` to measure its time and memory.

[The daily update's notes](../evidence/daily/README.md) describe the London
check of the carry, and [`time_gradient.R`](../evidence/brm/time_gradient.R)
times the gradient beside an earlier build and Stan.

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
be lognormal, gamma, fixed, or nonparametric"). The reference points cover it.

## Results

`build_check.sh` passed on the vendored files built with ReactiveKernels
0.2.77 and BayesianRegressionModels 0.3.46, on Linux x86_64 with R 4.5.2 and
GCC 15.2, running no fits or chains. [The declarations'
notes](../evidence/brm/README.md#tested-revisions) list every revision.
`test_points.R` writes the package test's points from that run's captures, so
its first `R CMD check` failed the one test whose points were not yet written.
With them written, `test-rk.R` passed against the installed package and
`R CMD check` passed on a rebuilt archive holding them.

- **Reference points.** The installed entries passed all 118 infection, 20
  secondary and 14 truncation groups. Stan minus the density varied by at
  most `5.85e-11`, `5.82e-11` and `2.33e-10` within a group, outside the
  recorded Stan exceptions. The entries matched native Julia within
  `1.92e-13` (values) and `2.02e-12` (gradients), scaled, and refused 11, 17
  and 15 malformed inputs.
- **Real configurations.** All nine passed at their three points. Stan minus
  the density varied by at most `8.53e-13` within a configuration
  (`matern52`).
- **Secondary configurations.** All twenty passed at their three points. Stan
  minus the density varied by at most `5.82e-11` within a configuration
  (`week_effect_prevalence_poisson`).
- **Truncation configurations.** All fourteen passed at their three points.
  Stan minus the density varied by at most `2.33e-10` within a configuration
  (`lognormal_poisson`).
- **Malformed input.** All twenty-two calls failed with an R error, and the
  valid call after each returned the same result.
- **Daily carry.** Both configurations passed. The mean of log Rt moved by at
  most `1.25e-16`.
- **Binary isolation.** The binary package installed and passed the same
  checks in a separate network namespace, with compilers and generation tools
  blocked.
- **Registration.** The library registers eighteen compiled routines for
  these entries: five for each model (inputs, data, density, gradient and
  trajectories) and three for the daily carry. It disables dynamic symbol
  lookup, and the namespace exports nothing beginning with `.rk_`.
- **Regeneration.** `vendor.sh --verify` and `vendor_daily.sh --verify`, run
  again in the regeneration's build directory, reproduced all eleven model
  files and all five daily-update files byte for byte. At the same pins, a
  run from an empty build directory reproduced the kernel before the
  truncation program.
- **The whole package.** `R CMD check --as-cran` ended with no error, two
  warnings and five notes, and the package's tests passed. Both warnings are
  the missing prebuilt vignettes of a `--no-build-vignettes` archive. No note
  concerns the vendored code itself: they are the incoming metadata and
  links, `.I` in `filter_leading_zeros()`, the
  S3 usage in `get_parameters_methods.Rd`, the distribution's
  `-mno-omit-leaf-frame-pointer` flag, and the stripped library in which the
  check cannot see the registration described above.

| Artefact | Bytes |
| --- | ---: |
| Source archive, with vignettes (`R CMD build --no-manual`), estimated | 4,161,484 |
| Source archive, without vignettes (`build_check.sh`) | 3,797,101 |
| Binary archive | 7,542,762 |
| Installed package | 15,088,915 |
| Shared library | 11,085,128 |
| `src/rk_kernel.c` | 16,984,769 |
| `src/rk_daily.cpp` | 343,872 |

The archive with vignettes was not rebuilt, since building them fits the
models. With the kernel before the truncation program, the vignettes added
364,383 bytes to the archive, which puts it below CRAN's 5,000,000-byte
threshold. `src/rk_kernel.c` is 1,565,249 bytes at `gzip -9`.

R's compilation of `rk_kernel.c`, repeated alone, took 2 minutes 37 seconds
(143 seconds of user CPU) and peaked at 1,066,444 kB. The whole install took
21 minutes 6 seconds and peaked at 5,571,320 kB. `R CMD check`, reusing that
install, took 5 minutes 59 seconds. The host was shared, so elapsed times are
indicative only.

`rk_kernel.c` compiles without warnings under `-std=c11 -O2 -Wall -pedantic
-Werror` with GCC 15.2 and Clang 21, and calls no function CRAN forbids. GCC
prints one note on the ABI of `llvm_fmul_f64x4`. `rk_bindings.c` gives one
warning under `-pedantic`, from R's own `R_ext/Boolean.h`.

[The declarations' notes](../evidence/brm/README.md#speed) compare the
gradient's speed with the previous kernel and with Stan.

## The earlier generation

The package carried an earlier generation, from a hand-written kernel
(`primary_rt_delay`) before the ReactiveKernelsPPL rewrite. It was withdrawn
in `194243bc`; commit `4e276633` is the last that carries it. Its route
(`regenerate.py`, the bridge and wrapper generators, its own
`check_binary.py` and `tool_inventory.py`) and its installed results are in
this file at commit `29f385b4^`, where the historical stage scripts under
`evidence/` that call it also replay.
