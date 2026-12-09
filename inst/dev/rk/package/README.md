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
   Enzyme (the LLVM 21 plugin of Enzyme.jl's `dogfood` `8d0630fb`, default
   options), optimises at O2 and writes portable C with llvm-cbe, built
   with RK's ten llvm-cbe patches (RK `c57145d05`). The tenth,
   `llvm-cbe-int128.patch`, lets the C compile for 64-bit Windows, checked
   by a syntax-only cross-compile.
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
come from RK `ac64db57b` (0.1.575), with model `primary.jl` at `e28eeb38`:
`epinow2.cpp` `d0634953…`, llvm-cbe `5ed0064f…` and `kernel.c`
`015a8a4a…`. The infections entries return exactly the bits of the library
the [evidence](../evidence/rkppl/README.md) accepted (Checks, below). A later
regeneration needs RK 0.1.582 or later: RK 0.1.578 to 0.1.581 cannot emit
`R_adj`.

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

`build_check.sh` passed at `b7c9da96` on Linux x86_64 with R 4.5.2 and
GCC 15.2, running no fits or chains:

- **Developer points.** The installed package returned the accepted
  library's bits at all 354 points: the density's value and gradient and
  all seven trajectories. Repeat calls returned the same bits and left the
  inputs unchanged.
- **Real configurations.** All nine passed at their three points. Stan
  minus the density varied by at most 8.5e-13 within a configuration
  (`matern52`), and the gradient residuals and trajectories stayed within
  their tolerances.
- **Secondary configurations.** All twenty passed at their three points.
  Stan minus the density varied by at most 2.9e-11 within a configuration
  (`week_effect_prevalence_poisson`), and the gradient and the secondary
  series stayed within their bounds. Each call repeated its bits and left
  the prepared inputs unchanged.
- **Malformed input.** All nineteen calls failed with an R error, and the
  valid call after each returned the same result.
- **Binary isolation.** The binary package installed and passed the same
  checks in a separate network namespace, with sixteen compilers and
  generation tools blocked. Its shared library has SHA-256 `3251e4e6…`.
- **Registration.** The loaded binary registers the fourteen compiled
  routines (for `epinow2` the density, gradient, data and the seven
  trajectories; for `epinow2_secondary` the density, gradient, data and the
  secondary series), disables dynamic
  symbol lookup and exports nothing beginning with `.rk_`.
- **The whole package.** `R CMD check --as-cran` finished with no errors,
  two warnings and six notes. Tests and the enabled examples passed. Both
  warnings concern the vignettes, which were not built to avoid fitting.
  The notes cover:
  - the incoming metadata, including the source archive's size and an
    external URL that answered the checker with 429;
  - future file timestamps, which the checker could not verify ("unable to
    verify current time");
  - the `.I` binding in `filter_leading_zeros()`;
  - the S3 method markup in `get_parameters_methods.Rd`;
  - Ubuntu's `-mno-omit-leaf-frame-pointer` flag;
  - the native-symbol inspection of the stripped binary, which the
    registration check above covers.

  Only one item in them comes from the vendored model: the archive's size.
- **The archive CRAN would receive.** Built with its vignettes at
  `90cd32e4` (the package as at `b7c9da96`), the source archive is
  6,109,909 bytes. `R CMD check --as-cran` on it, reusing the same install,
  finished with no errors, no warnings and the six notes above, among them
  its size. pkgdown builds the eight website articles.

| Artefact | Bytes |
| --- | ---: |
| Source archive, vignettes built | 6,109,909 |
| Source archive, without vignettes (`build_check.sh`) | 5,741,479 |
| Binary archive | 7,472,387 |
| Installed package | 14,954,507 |
| Shared library | 11,011,336 |
| `src/rk_kernel.c` | 59,591,202 |

The source archive is over the 5 MB at which `R CMD check --as-cran` notes
its size. The vendored C makes the difference: `rk_kernel.c` takes
3,677,053 bytes at gzip's highest level, where the infections program's
alone took 2,168,839. Repacked at that level, the archive with its
vignettes built is 6,132,490 bytes; with the infections-only kernel in
place of this one it would be 4,626,162, and with no kernel 2,453,738. Under
5 MB therefore needs the kernel below about 2.55 MB compressed.

Most of the C is the Enzyme gradient: the augmented forward and reverse
passes of the infections density take 30.1 MB, and those of the secondary
density 24.9 MB, about 45 to 60 times their primal functions. llvm-cbe
writes every PHI node as one copy per incoming edge, and those copies were
80% of the infections-only C. Coalescing them in llvm-cbe is ReactiveKernels
todo `1l7bo2l`. The kernel's object code is 1,573,437 bytes of text.

R's compilation of `rk_kernel.c`, repeated alone, took 2 minutes 4 seconds
(119 seconds of CPU) and peaked at 3,256,092 kB. The whole install took
15 minutes 11 seconds and peaked at 5,784,208 kB. `R CMD check`, reusing
that install, took 4 minutes 3 seconds. The host was shared, so elapsed
times are indicative only.

The vendored sources compile without warnings under R's flags. GCC prints
two notes on `rk_kernel.c`: one on its ABI change for 128-byte-aligned
vector arguments, and one that a gradient function exceeds the
variable-tracking size limit, so it retries without. These flags are
Ubuntu's defaults, without `-Wall` or `-pedantic`; with those flags the
vendored C still warns, which RK 0.1.598's llvm-cbe patch fixes (todo
`0ekq94a` re-vendors with it).

The infections-only C was 33 MB, and the generation before it 58 MB.

## The earlier generation

The package carried an earlier generation, from a hand-written kernel
(`primary_rt_delay`) before the ReactiveKernelsPPL rewrite. It was withdrawn
in `194243bc`; commit `4e276633` is the last that carries it. Its route
(`regenerate.py`, the bridge and wrapper generators, its own
`check_binary.py` and `tool_inventory.py`) and its installed results are in
this file at commit `29f385b4^`, where the historical stage scripts under
`evidence/` that call it also replay.
