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
   built with RK's twelve llvm-cbe patches (RK `58fe5999`).
   `llvm-cbe-int128.patch` lets the C compile for 64-bit Windows,
   `llvm-cbe-warnings.patch` removes CRAN `-Wall -pedantic` warnings
   (including `<stdlib.h>`/`<string.h>` library declarations for Darwin and
   Windows and mark-and-sweep removal of dead cyclic PHI webs), and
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
  LLVMEnzyme-21.so llvm-cbe [--verify]
```

With `--verify`, `vendor.py` writes nothing to the package and instead
checks the regeneration against `inst/rk/provenance.json`. The current files
come from RK `0131568fe` (0.1.598), with model `primary.jl` at `ae12be83`
(`f11e54f4…`), Enzyme.jl `dogfood` `3974b26f` and the plugin from libEnzyme
`9423ee9f` (`9f20d0a8…`): `epinow2.cpp` `664e954f…`, llvm-cbe `c99405ea…`
(RK `58fe5999`, twelve patches) and `kernel.c` `f9675b12…`. Both programs'
entries passed `check_compiled.R` against Stan on native, GCC and Clang
builds before the plugin fix, and the installed package returns those
builds' bits at every developer point (Results, below). A later regeneration
needs RK 0.1.598 or later: earlier versions write the R input reader that
scans every name per input.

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
  exact results of the accepted library (the evidence's
  `compiled/library/epinow2.so`, SHA-256 `b9d7da6a…`) at all 354 developer
  points of the 118 reference groups: the density's value and gradient and
  every trajectory. [`check_installed.R`](check_installed.R) requires the
  installed package to return the same bits, to repeat them, and to leave
  its inputs unchanged. `compiled_inputs.jl` (evidence/rkppl) writes the
  groups' inputs.
- **Real configurations.** [`builder_points.R`](builder_points.R) captures
  the data of nine `estimate_infections()` configurations just before the
  fitting call. At three points each it records the package's own Stan
  model's density, gradient and transformed parameters, from zero-chain
  evaluators. [`attribute_builders.R`](attribute_builders.R) adds the R
  oracle's `R_adj`, `gen_R` and `r`, and the established difference between
  Stan's implicit-root growth gradient and the finite Newton iteration the
  program differentiates. Both read the earlier interface's data layout
  (`git show 194243bc^:R/rk.R`). Through `R/rk.R`, Stan minus the density
  must be constant per configuration (spread below 1e-9), the gradient's
  attribution residual below 5e-7 absolute and 2e-7 scaled, and the
  trajectories within 1e-10 of Stan's or the oracle's.
- **Secondary configurations.** `make_points.R` (evidence/secondary)
  captures the data of twenty `estimate_secondary()` configurations, the
  nine of stage 1 and the eleven of stage 2, and records the package's own
  Stan model's density, gradient and secondary series at three points
  each. Through `R/rk.R`, Stan minus the density must be constant per
  configuration (spread below 1e-9), the gradient within 5e-7 absolute or
  2e-7 relative of Stan's, and the secondary series within 1e-10.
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

`build_check.sh` passed at `fd703d5c` on Linux x86_64 with R 4.5.2 and
GCC 15.2, running no fits or chains:

- **Developer points.** The installed package returned the recorded bits at
  all 354 points of the 118 reference groups: the density's value and
  gradient and all seven trajectories. The record was taken from the RK
  `0131568fe` build with the `2011d7dd` plugin, whose native, GCC and Clang
  builds passed `check_compiled.R` against Stan, so neither the `9423ee9f`
  plugin fix, `ae12be83`'s delay log-CDF cap, nor twelve-patch PHI
  coalescing changed any bit. Repeat calls returned the same bits and left
  the inputs unchanged.
- **Real configurations.** All nine passed at their three points. Stan
  minus the density varied by at most 1.0e-12 within a configuration
  (`matern52`), and the gradient residuals and trajectories stayed within
  their tolerances.
- **Secondary configurations.** All twenty passed at their three points.
  Stan minus the density varied by at most 2.9e-11 within a configuration
  (`week_effect_prevalence_poisson`), and the gradient and the secondary
  series stayed within their bounds.
- **Malformed input.** All nineteen calls failed with an R error, and the
  valid call after each returned the same result.
- **Binary isolation.** The binary package installed and passed the same
  checks in a separate network namespace, with compilers and generation
  tools blocked. Its shared library has SHA-256 `371cceed…`.
- **Registration.** The loaded binary registers seventeen compiled
  routines (for `epinow2` the density, gradient, data and the seven
  trajectories; for `epinow2_secondary` the density, gradient, data and the
  secondary series; and the three daily-carry routines `coordinate_layout`,
  `daily_carry_rotation` and `daily_carry_recentre`), disables dynamic symbol
  lookup and exports nothing beginning with `.rk_`.
- **Daily carry (`src/rk_daily.*`).** Generated from `generated/daily.jl` at
  RK `22efaccbd` (0.1.614) by `vendor_daily.sh` (`DAILY_VENDOR_VERIFY_PASS 5
  files`, `src/rk_daily.cpp` `89514e0b…`, 262,661 B). Needs no derivative and
  compiles directly as C++17 with 0 `-Wall -pedantic -Werror` warnings on GCC
  15.2, Clang 21 and Clang 22. `check_installed.R` (`DAILY_CARRY_PACKAGE_PASS
  mean_log_R_diff 3.85e-17`) and `evidence/daily/check_installed_carry.R`
  (London 32-day layouts + `max_point_err = 3.50e-15`, `max_log_new_err = 0`,
  `max_p0_err = 0`) pass on the installed package and in binary isolation.
- **Reproducibility.** A fresh `vendor.sh ... --verify` run reproduced
  `kernel.c` (`f9675b12…`), `kernel.h` (`9d919cc5…`), the bindings, notices
  and licences byte-for-byte. `vendor.py --verify-against` reported a
  difference only in `export.artifacts` because `export.py` at RK `0131568fe`
  embedded the timestamped output directory path in `translation-unit.ii` and
  the three `.ll` intermediates (identical byte-for-byte once that path is
  substituted; fixed upstream in RK 0.1.616 `7b52db6d7`, snag
  `ran-epinow2-s-ve-ac5c98bb`).
- **The whole package.** `R CMD check --as-cran` on the vignette-built
  archive (`R CMD build --no-manual`, 8 built vignettes, reusing the
  `build_check.sh` install) finished with no errors, no warnings and five
  notes, with no tarball-size note. All eight moved website articles built
  under `pkgdown`. Tests and the enabled examples passed. The five notes
  cover:
  - the incoming metadata, including external URLs that answered the
    checker with 429;
  - the `.I` binding in `filter_leading_zeros()`;
  - the S3 method markup in `get_parameters_methods.Rd`;
  - Ubuntu's `-mno-omit-leaf-frame-pointer` flag;
  - the native-symbol inspection of the stripped binary, which the
    registration check above covers.

  None comes from the vendored model.

| Artefact | Bytes |
| --- | ---: |
| Source archive, with vignettes (`R CMD build --no-manual`) | 3,984,532 |
| Source archive, without vignettes (`build_check.sh`) | 3,618,199 |
| Binary archive | 7,374,603 |
| Installed package | 14,572,346 |
| Shared library | 10,609,960 |
| `src/rk_kernel.c` | 17,148,931 |
| `src/rk_daily.cpp` | 262,661 |

The vignette-built source archive is 3,984,532 bytes (3.98 MB), over 1 MB
below CRAN's 5,000,000-byte note threshold, down from 6,109,909 bytes before
PHI coalescing (todo `0g9log9`). `rk_kernel.c` shrinks from 40,938,120 to
17,148,931 bytes (1,496,211 bytes at `gzip -9`, down from 2,871,491).

Most of the C is the Enzyme gradient: the augmented forward and reverse
passes of both densities take 13.2 MB of the 17.1 MB, the primal functions
and helpers the rest. The kernel's GCC `-O2` object code is 1,126,775 bytes
of text (Clang 21: 1,384,826; Clang 22: 1,412,326).

R's compilation of `rk_kernel.c`, repeated alone, took 1 minute 26 seconds
(75.8 seconds of user CPU) and peaked at 1,269,712 kB. The whole install
took 15 minutes 35 seconds and peaked at 5,784,708 kB. `R CMD check`,
reusing that install, took 3 minutes 33 seconds. The host was shared, so
elapsed times are indicative only.

The vendored sources compile without warnings under R's flags and under
CRAN's `-std=gnu11 -fPIC -Wall -pedantic` flags: `rk_kernel.c` gives 0
warnings on GCC 15.2, Clang 21 and Clang 22 at both `-O2` and `-O0` (GCC
prints one note on `llvm_fmul_f64x4`'s 32-byte-aligned ABI). The same
twelve-patch `llvm-cbe` (`c99405ea…`) passed all 119 checks in RK's
`check_cbe_compat.sh`, including Darwin (`arm64`/`x86_64`), Windows MinGW
and Linux `aarch64` under `-Wall -pedantic -Werror`. `rk_bindings.c` gives
one warning, from R's own `R_ext/Boolean.h` under `-pedantic`.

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
