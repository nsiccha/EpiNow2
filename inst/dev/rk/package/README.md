# Private compiled kernels in EpiNow2

This maintainer route cuts the one authored
[primary model](../generated/primary.jl) through RK's public HAVE/WANT
interface. The package entry points and exported functions stay unchanged.
Integration acceptance is in progress; the completed builder and numerical
preflight does not establish an installed-package result.

The generated sources contain the full and staged log density, their ordinary
static-Enzyme gradients, the data-only GP basis, and the deterministic `R`,
`infections`, `reports`, `obs_reports`, `R_adj`, `gen_R` and `r` trajectories.
The staged density accepts the basis as data. Both gradients differentiate
only the unconstrained parameter vector. There are no handwritten derivatives
or runtime-activity overrides.

`R/rk.R` maps the package's own Stan data to the kernel inputs and permutes
unconstrained coordinates. It contains no model equation or derivative.
`src/rk_exports.cpp` registers private calls alongside the Stan modules through
rstantools and Rcpp. The schema generates the C marshalling and ABI header.
The C source from LLVM-CBE is copied without modification.

## Regeneration

Run from the repository root under the host's compute allocation. Prepare a
fresh Julia environment with the supported consumer resolver, declaring RK,
its nested laws package and SpecialFunctions. Preserve the resolved Project
and Manifest. The generation pins selected on 2 December 2026 are:

| Component | Pin |
| --- | --- |
| Model commit | `39277c1cbcdd7c564b1320f6c514a359fa465394` |
| Model SHA-256 | `d6d0bfe897c0fb640c3b365f6355f0da912b6ca99abebaec2b01c6974bf22f63` |
| RK and nested laws | `c485e8f8ff33afa4786ddd16b4a3b51cf5fb221e` (RK 0.1.486) |
| Native Enzyme dogfood | `640ddd66ff106dec161cee5cd4dc349790e10964` |
| LLVM 21 Enzyme plugin SHA-256 | `685919a433e59e061f48dccaa09cee2640ecfda31f72fbc5ecac105d970f6b82` |
| Eight-patch LLVM-CBE SHA-256 | `7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92` |

The native Enzyme plugin is consumed directly; Enzyme.jl is not a package
runtime dependency. The maintained compiler is LLVM 21. Record its executable
hashes and version with the output. Future model increments should select
then-current reviewed dependencies and repeat acceptance; these pins also
identify this generation's reproducible evidence.

```sh
python3 inst/dev/rk/package/tool_inventory.py \
  "$RK_SOURCE" "$TOOL_INVENTORY"
python3 inst/dev/rk/package/regenerate.py \
  39277c1cbcdd7c564b1320f6c514a359fa465394 "$NEW_OUTPUT_DIRECTORY" \
  --env "$RK_ENV" --tool-inventory "$TOOL_INVENTORY" \
  --enzyme "$ENZYME_PLUGIN" \
  --enzyme-sha256 685919a433e59e061f48dccaa09cee2640ecfda31f72fbc5ecac105d970f6b82 \
  --cbe "$LLVM_CBE" \
  --cbe-sha256 7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92
```

The inventory records a clean tool checkout and verifies its source bytes
before and after emission. It also works when fleet placement carries package
sources without Git metadata. The generation script retains the environment,
emitted C++, ordinary AD wrapper, LLVM IR, commands, logs and tool hashes.
It copies the C, bridge and header into `src`, and records the schema and
provenance under `inst/rk`. Building that source package requires only the
ordinary R toolchain and the package's existing dependencies.
To verify reproducibility, run the same command with another new output
directory and `--verify-against inst/rk/provenance.json`. This checks the
emitted C++, schema and generated source bytes without replacing package
files. Environment paths and compiler log paths may differ between runs;
they are retained as provenance rather than compared as generated code.

## Fixed-point acceptance

`builder_points.R` captures real `estimate_infections()` builders before the
fitting call. It constructs zero-chain evaluators from the installed package's
own Stan model, then records density, gradient and transformed parameters at
fixed unconstrained points. `attribute_builders.R` records the established
difference between Stan's implicit-root gradient and the finite Newton
iteration differentiated by Enzyme. That attribution is validation only.
The four transformed trajectories are compared directly with package Stan.
The additional `R_adj`, `gen_R` and `r` cuts are compared with the independent
oracle, including matching NaN positions for infectiousness-based growth.
For back-calculation the generation-time draw is an explicit input to both
the kernel and that oracle; it is not compared with an unrelated Stan draw.

The nine builder configurations cover disabled GP, all five GP kernels,
estimated and fixed generic priors, breakpoints, weekly effects, observation
scaling and dispersion, parametric and nonparametric composed delays,
truncation, population depletion, accumulation and back-calculation. The
Weibull delay is not reachable through the current package option builders;
its developer fixtures remain part of the accepted-library comparison.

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

`developer_points.py` retains exact doubles from the accepted developer
library. `check_installed.R` checks those bits, the builder comparisons,
repeats, input preservation and malformed-input refusal with recovery.
`check_binary.py` installs and exercises the binary in a fresh library with
compilers and generators blocked, a separate network namespace and an
execution audit. It verifies active controls and shared-library identity.

Whole-package checks use CRAN-mode test skips. Fitting examples and vignettes
must remain disabled. No fit, chain, sampler validation, public binary release
or CRAN submission is part of this acceptance. Build costs and all added
warnings or check notes must be reported with the completed candidate.
Platform scope is Linux x86_64.
