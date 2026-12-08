# Private compiled model in EpiNow2

EpiNow2's package ships the compiled entries of the
[ReactiveKernelsPPL program](../generated/primary.jl) `epinow2`:

- the log density over Stan's unconstrained parameters, with its gradient;
- a data entry that prepares the data-only inputs (such as the Gaussian
  process basis) once per data set;
- the `R`, `infections`, `reports`, `obs_reports`, `R_adj`, `gen_R` and `r`
  trajectories.

They are private. The package exports no new function or option, and
`estimate_infections()` still fits with Stan. Validation uses fixed points,
with no fits or sampler chains, on Linux x86_64.

## The route

[`vendor.sh`](vendor.sh) regenerates every vendored file at a named
ReactiveKernels (RK) commit, recording the tools' hashes:

1. [`emit_cpp.jl`](../evidence/rkppl/emit_cpp.jl) translates each entry once
   to portable C++ with RK's `cpp_entry`. It also writes RK's R bindings
   (`cpp_r_bindings`) and their Rcpp registration (`cpp_r_registration`).
   rstantools already defines `R_init_EpiNow2`, so the bindings are
   registered as Rcpp attributes beside the Stan modules. Sizes stay
   run-time inputs, and one source serves every data set: each entry emits
   the same source from all 118 reference groups (evidence/rkppl).
2. [`export_c.sh`](../evidence/rkppl/export_c.sh) runs RK's exporter. It
   compiles the C++ with clang 21, differentiates the density with static
   Enzyme (the LLVM 21 plugin of Enzyme.jl's `dogfood` `8d0630fb`, default
   options), optimises at O2 and writes portable C with llvm-cbe.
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
come from RK `ac64db57b` (0.1.575). They are the sources the
[evidence](../evidence/rkppl/README.md) checked against Stan, byte for byte:
`epinow2.cpp` `c42d06de…` and `kernel.c` `36d34cc4…`. A later regeneration
needs RK 0.1.582 or later: RK 0.1.578 to 0.1.581 cannot emit `R_adj`. The
regeneration took 8 minutes and peaked at 2.0 GiB.

Enzyme differentiates the density itself, except for six functions whose
derivative rules RK generates and registers with it: the log gamma function,
the log rising factorial, the logs of the lower and upper regularised
incomplete gamma functions, `log(1 + exp(x))` and a bounded affine logistic
map. There is no hand-written derivative. `inst/rk/ATTRIBUTION` names the
model's sources and these rules.

[`R/rk.R`](../../../../R/rk.R) maps the package's own Stan data, the list
`estimate_infections()` passes to Stan, to the program's inputs:

- `.rk_prepare(stan_data, delay_params_sample)` runs the data entry once;
- `.rk_log_prob(prepared, upars, gradient = FALSE)` evaluates the density at
  Stan's unconstrained parameters, and its gradient in the same order;
- `.rk_trajectories(prepared, upars)` evaluates the trajectories.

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
- **Malformed input.** Thirteen malformed calls, such as a wrong parameter
  length, an empty basis or an unsupported prior family, must each fail
  with an R error. The same valid call must then return the same result.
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

`build_check.sh` passed on Linux x86_64 with R 4.5.2 and GCC 15.2, running
no fits or chains:

- **Developer points.** The installed package returned the accepted
  library's bits at all 354 points: the density's value and gradient and
  all seven trajectories. Repeat calls returned the same bits and left the
  inputs unchanged.
- **Real configurations.** All nine passed at their three points. Stan
  minus the density varied by at most 8.5e-13 within a configuration
  (`matern52`), and the gradient residuals and trajectories stayed within
  their tolerances.
- **Malformed input.** All thirteen calls failed with an R error, and the
  valid call after each returned the same result.
- **Binary isolation.** The binary package installed and passed the same
  three checks in a separate network namespace, with sixteen compilers and
  generation tools blocked. Its shared library has SHA-256 `5b01bf7b…`.
- **Registration.** The loaded binary registers the ten compiled routines
  (density, gradient, data and the seven trajectories), disables dynamic
  symbol lookup and exports nothing beginning with `.rk_`.
- **The whole package.** `R CMD check --as-cran` finished with no errors,
  two warnings and five notes. Tests and the enabled examples passed. Both
  warnings concern the vignettes, which were not built to avoid fitting.
  The notes cover:
  - the incoming metadata, including external URLs that answered the
    checker with 429, 403 or 404;
  - the `.I` binding in `filter_leading_zeros()`;
  - the S3 method markup in `get_parameters_methods.Rd`;
  - Ubuntu's `-mno-omit-leaf-frame-pointer` flag;
  - the native-symbol inspection of the stripped binary, which the
    registration check above covers.

  Only one item in them comes from this adoption: the incoming note
  reports the source archive's size.

| Artefact | Bytes |
| --- | ---: |
| Source archive | 7,085,107 |
| Binary archive | 8,611,035 |
| Installed package | 15,831,536 |
| Shared library | 10,441,992 |
| `src/rk_kernel.c` | 33,010,354 |

The vendored files add about 2.2 MB to the source archive. Repacked at
gzip's highest level, the same archive takes 7,119,821 bytes with them and
4,910,152 without; `rk_kernel.c` alone compresses to 2,168,851. That puts
the archive over the 5 MB at which `R CMD check --as-cran` reports its size.
The installed package grows by about 1.15 MB. Of that, the kernel's object
code is 1,040,912 bytes of the shared library, the bindings about 81 KB and
`inst/rk` about 30 KB. The Stan models make up most of the rest of the
library.

R's compilation of `rk_kernel.c`, repeated alone, took 2 minutes 43 seconds
(127 seconds of CPU) and peaked at 2,462,044 kB. The whole install took
16 minutes 40 seconds and peaked at 5,784,736 kB. `R CMD check`, reusing
that install, took 5 minutes 22 seconds. The host was shared, so elapsed
times are indicative only.

The vendored sources compile without warnings under R's flags. GCC prints
two notes on `rk_kernel.c`: one on its ABI change for 128-byte-aligned
vector arguments, and one that the gradient function exceeds the
variable-tracking size limit, so it retries without. These flags are
Ubuntu's defaults, without `-Wall` or `-pedantic`; CRAN's stricter flags
were not tried.

The earlier generation's C was 58 MB, and its source archive 8.9 MB.

## The earlier generation

The package carried an earlier generation, from a hand-written kernel
(`primary_rt_delay`) before the ReactiveKernelsPPL rewrite. It was withdrawn
in `194243bc`; commit `4e276633` is the last that carries it. Its route
(`regenerate.py`, the bridge and wrapper generators, its own
`check_binary.py` and `tool_inventory.py`) and its installed results are in
this file at commit `29f385b4^`, where the historical stage scripts under
`evidence/` that call it also replay.
