# Private compiled kernels in EpiNow2

This maintainer route cuts the one authored
[primary model](../generated/primary.jl) through RK's public HAVE/WANT
interface. The package entry points and exported functions stay unchanged.
Installed numerical acceptance, binary isolation and independent regeneration
have passed for the historical generation below. The whole-package check
completed with two warnings and five notes, detailed below. Adoption of the
later Enzyme cache-reservation repair awaits an upstream fix: its full-model
static differentiation fails with `Illegal replace ficticious phi`.

The generated sources contain the log density and its ordinary static-Enzyme
gradient, two data-only cuts (the GP basis and the weighted count normaliser
`-log(y!)` of the observations), and the deterministic `R`, `infections`,
`reports`, `obs_reports`, `R_adj`, `gen_R` and `r` trajectories. A caller
prepares the data-only inputs once per data set with `.rk_prepare(data)`, which
returns `list(basis, count_log_normaliser)`. The density
(`.rk_evaluate(q, data, prepared)`, C symbol `gp_staged`) takes both, and the
trajectories (`.rk_trajectories(q, data, prepared)`) take the basis, so no call
rebuilds data-only work. Native Stan likewise builds its basis once, in
`transformed data`, and drops the count normaliser from its sampling density.
The gradient differentiates only the unconstrained parameter vector. There are
no handwritten derivatives or runtime-activity overrides.

Generations before this layout also compiled a full density cut that rebuilt
the basis on every call, selected by a `mode` argument, and trajectories that
rebuilt it too; the density also summed the count normaliser on every call. No
fit needs any of that per call, so the generator no longer emits it.
The earlier generation, which the installed results below describe, was
withdrawn from `src/`, `R/rk.R` and `inst/rk` (`194243bc`) until the
ReactiveKernelsPPL model's C++ entries are adopted. Commit `4e276633` is the
last that carries it.

`R/rk.R` maps the package's own Stan data to the kernel inputs and permutes
unconstrained coordinates. It contains no model equation or derivative.
`rk_exports.cpp` is generated with the bridge and registers private calls
alongside the Stan modules through rstantools and Rcpp. The schema generates
the C marshalling, the exports and the ABI header. The C source from LLVM-CBE
is copied without modification.

## Regeneration

Run from the repository root under the host's compute allocation. Prepare a
fresh Julia environment with the supported consumer resolver, declaring RK,
its nested laws package and SpecialFunctions. Preserve the resolved Project
and Manifest. Active generation uses the shared RK
`benchmark/cpp_export/export.py` from that environment's RK source, verified
against the same clean source inventory used for emission. It supplies the
static-Enzyme pipeline, CBE invocation and retained third-party notices.
EpiNow2 supplies the model cuts, wrapper, schema bridge and package assembly.

The shared driver source was confirmed at published RK 0.1.493, commit
`b1c4ff040628a86b3cc54087e1bb80ce07807404`, with SHA-256
`8bd4a43f76eeeb2d5de3e05f91dc5367f8ec266e4b0fbfea78f7e87690935890`.
Select current reviewed tools for a new generation; this records the inspected
provider, not a dependency ceiling. Full-model acceptance of this generation
route remains pending the upstream Enzyme repair described above.

The accepted historical generation used these pins on 2 December 2026:

| Component | Pin |
| --- | --- |
| Model commit | `39277c1cbcdd7c564b1320f6c514a359fa465394` |
| Model SHA-256 | `d6d0bfe897c0fb640c3b365f6355f0da912b6ca99abebaec2b01c6974bf22f63` |
| RK and nested laws | `c485e8f8ff33afa4786ddd16b4a3b51cf5fb221e` (RK 0.1.486) |
| Native Enzyme dogfood | `640ddd66ff106dec161cee5cd4dc349790e10964` |
| LLVM 21 Enzyme plugin SHA-256 | `685919a433e59e061f48dccaa09cee2640ecfda31f72fbc5ecac105d970f6b82` |
| Eight-patch LLVM-CBE SHA-256 | `7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92` |

The native Enzyme plugin is consumed directly; Enzyme.jl is not a package
runtime dependency. This generation uses LLVM 21. Record its executable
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
  --enzyme-sha256 "$ENZYME_SHA256" \
  --cbe "$LLVM_CBE" \
  --cbe-sha256 "$LLVM_CBE_SHA256" --stage-only
```

The inventory records a clean tool checkout and verifies its source bytes
before and after emission. It also works when fleet placement carries package
sources without Git metadata. Emission writes `emit/exporter.toml` identifying
the exporter in the loaded RK package. Regeneration checks that source against
the inventory before and after invoking it, and copies `export/kernel.c`
verbatim, including notices, into `generated/rk_kernel.c`.

The generation retains the environment, emitted C++, ordinary AD wrapper,
LLVM IR, commands and logs. Provenance records the exporter revision, version,
relative path and source hash in `shared_exporter`, and the complete shared
driver manifest in `export`, including CBE's binary hash and output hashes.
Compiler paths may differ between runs; their versions and hashes must match.

Set the tool and environment variables above to the selected current tools
and their verified hashes. `--stage-only` retains the generation for numerical
acceptance without replacing package sources. To verify reproducibility,
replace `--stage-only` with `--verify-against` pointing to that generation's
`provenance.json`, using another new output directory. This checks exporter
and compiler identity, emitted C++, schema and generated source bytes.
After acceptance, omitting both switches regenerates into `src` and records
the schema and provenance under `inst/rk`. Building that source package
requires only the ordinary R toolchain and existing package dependencies.

The `inst/rk` provenance and generated C at `4e276633` describe the accepted
historical toolchain. Replay that evidence with the generation scripts from
commit `eb808b26b99ebe9b6bfc72cf57e7974505ace038`. The active script refuses
historical provenance before starting tools: compiler-pipeline changes need
new numerical acceptance, not byte identity with the earlier pipeline.
Historical copies and their replay callers remain at their evidence revisions.

Run the orchestration checks with
`python3 -m unittest discover -s inst/dev/rk/package -p test_regenerate.py`.
They use Julia and exporter test doubles, and run the actual wrapper and bridge
generators. They check staging, provenance, refusal and package preservation;
they do not establish numerical or compiler acceptance.

Generation first checks that the compiler executables launch. The recorded
C backend also needs its LLVM 22 shared runtime; carrying the executable
alone does not provide that runtime on another host.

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

## Installed numerical results

The source and binary built with the ordinary R toolchain on R 4.5.2.
Both density cuts and their gradients match the accepted developer library
bit for bit at all 354 retained points. All 27 points from the nine real
builder configurations pass the package Stan comparisons, including the
documented implicit-root gradient attribution. All seven trajectory cuts,
repeat calls, input preservation and ten malformed-input recovery cases
pass. These checks ran no fits or chains.

The generated sources are recorded in commit `73cec09e`. Against the
earlier periodic-kernel package at `e3877e1a`, the measured sizes are:

| Artifact | Earlier package | Compiled-kernel package | Increase |
| --- | ---: | ---: | ---: |
| Source archive | 4,875,427 B | 8,924,345 B | 4,048,918 B |
| Binary archive | 8,098,491 B | 8,664,586 B | 566,095 B |
| Installed package | 14,800,868 B | 16,529,685 B | 1,728,817 B |
| Shared library | 9,458,824 B | 11,150,568 B | 1,691,744 B |

The unchanged generated C occupies 58,050,702 bytes. Compiling it with the
package's default R flags took 314.67 seconds and peaked at 2,722,280 kB
RSS. The complete install took 28 minutes 46 seconds on a shared host;
its elapsed time is not a controlled comparison with the earlier build.
The normalised compiler warnings match the earlier build. Three added
notes report GCC's historical vector-argument ABI change and debug variable
tracking limits in the two generated gradient functions.

The continuation completed the whole-package check on R 4.5.2, with no
errors, two warnings and five notes. Tests and enabled examples passed.
Both warnings concern missing built vignettes, which were excluded to avoid
fitting. The notes cover incoming metadata, external URLs and archive size;
the `.I` binding in `filter_leading_zeros()`; S3 method markup in
`get_parameters_methods.Rd`; the distribution's
`-mno-omit-leaf-frame-pointer` compiler flag; and native-symbol inspection of
the stripped binary without object files. The last note limits the compiled
code check. A direct check of the loaded binary confirms that all three
private RK routines are registered and dynamic lookup is disabled.

Binary isolation passed in a fresh library, with compilers and generation
tools blocked, a separate network namespace, active controls and an execution
audit. Independent regeneration on the original toolchain reproduced every
generated source and the schema byte for byte.

`check_dependencies.R LIBRARY RECEIPT` prepares a run-owned library for the
checks. It installs every package of the strong dependency closure of the
DESCRIPTION dependencies that is missing, and upgrades every one older than
the current CRAN or Stan r-universe release, so an older installed version
cannot survive final setup. The receipt records the replaced and resulting
versions.

`finish_check.sh INPUT_ARCHIVE NEW_OUTPUT_DIRECTORY` resumes binary isolation
and the whole-package check from an accepted build, using its successful
install log with R's supported `--install=check:` mode. Run regeneration
separately on a host providing the exact recorded tools and their shared
runtimes. Neither step rebuilds or replaces the accepted package.
