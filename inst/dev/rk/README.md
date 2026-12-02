# Compiled EpiNow2 models

The current authored model is [primary.jl](generated/primary.jl). It covers
the primary infection model, including its delay, observation, population,
back-calculation and Gaussian process components. The
[package integration](package/README.md) generates its private density,
gradient, basis and trajectory cuts for EpiNow2's own package. Gradients use
ordinary static Enzyme differentiation. Sizes and numerical settings remain
runtime inputs. Validation uses fixed points, with no fits or sampler chains.

`inst/dev` is excluded from EpiNow2 source packages. The package integration
places generated C in the root `src` directory and provenance in `inst/rk`.
It adds no exported function or backend option and does not change the model
used by `estimate_infections()`.

## Historical experiments

The fixed-Rt/Poisson package and separate `rkgpeval` releases below are
preserved evidence, with their original dependency pins and limitations.
They are retired products, not the current generation or acceptance route.
Earlier sampling evidence is retained for audit only; it is not rerun.

The historical Poisson package uses RStan's point-evaluation interface.
The external function records the Enzyme gradient using
`stan::math::precomputed_gradients`; Stan does not differentiate the model
equations. Evaluators are constructed with zero chains. The historical
`fit_model()` service uses the genuine Stan sampler, but rerun drivers forbid
calling it. ReactiveKernels core does not depend on Stan.

The [gradient benchmark](benchmark/README.md) preserves comparisons with full
Stan, including measurements that exclude R overhead per gradient. The
[Rt and reporting-delay receipt](evidence/rt-delay/README.md) records the
next model increment's direct upstream comparison.
The [NB2 increment](nb2/README.md) extends the shared authored graph; the
checked-in Poisson package artifacts remain pinned to their earlier source.
The [GP checkpoint](evidence/gp-default/README.md) preserves verified stationary
and nonstationary graph evidence. The current source is `generated/primary.jl`;
GP, Rt, reporting delay and observation family share that one graph.
The [covariance increment](evidence/gp-covariance/README.md) adds runtime
squared-exponential selection alongside Matérn 3/2, with its own verified
Poisson checkpoint and 102 upstream gradient-comparison points.
The [combined check](evidence/combined-nb2-gp/README.md) validates
fixed-dispersion negative-binomial gradients together with the GP,
breakpoints and reporting delay.
The [standalone GP evaluator](evidence/gp-r-package/README.md) packages the
accepted portable C of the model with its observation components (`cdb0adb9`,
before the delay increment), and its reproduction number, infection and
expected-report trajectories, as a separate developer R package with source
and isolated binary installation evidence.
The [observation increment](evidence/observation-params/README.md) adds
estimated overdispersion, the day-of-week effect and reporting-fraction
scaling to the shared graph and checks their gradients against upstream Stan.
The [delay increment](evidence/delays/README.md) replaces the fixed
generation-time and reporting PMFs with upstream's ragged nonparametric delay
layout, composing several components per delay type.
Its later stages add parametric delays, population depletion,
back-calculation, generic priors and all upstream GP kernels, including the
periodic kernel. The [fixed-header follow-up](
evidence/delays/periodic-bessel-fixed/README.md) resolves the shortest-scale
Stan Bessel reference exception with the published Math repair. Installed
StanHeaders and the older reference receipts retain their original behaviour.

`predict_model(fit, data)` returns matrices of paired parameter draws, Rt,
infections and expected reports. Infections include the seeding period first;
the other trajectories span the observation and forecast grid. Expected
reports do not include a further Poisson observation-noise draw.

## Reproduce the historical Poisson package

Run from the repository root. The maintainer needs R >= 4.3, the EpiNow2 R
dependencies, rstantools, testthat, jsonlite and ordinary C/C++ compilers.
No Julia, LLVM, Enzyme plugin or C backend is needed to build the checked-in
C source. `SystemRequirements: USE_C17` selects C17 through R's build system.
The checked-in RK prediction C++ uses the ordinary target C++17 compiler.
The maintainer assembler uses Git to retrieve the matching historical model
source for the Poisson package's provenance; this is not an end-user dependency.

```sh
# Linux: assemble, build, check and compare numerical outputs from the binary.
bwrap --bind / / --dev /dev --unshare-net -- \
  bash inst/dev/rk/check_package.sh .cache/rk/reproduction

# The earlier manual-density checkpoint remains separately reproducible.
bash inst/dev/rk/check_package.sh .cache/rk/manual-reproduction manual

# Independently compile and compare the full upstream Stan reference.
Rscript inst/dev/rk/check_reference.R .cache/rk/reference-reproduction

# Also compare changed observation, forecast, seed and generation lengths.
Rscript inst/dev/rk/check_reference.R .cache/rk/runtime-reference \
  inst/dev/rk/runtime_stan_fixture.json
```

The first command needs a new output directory. It tests the binary in a
fresh R process and library, with compilers disabled and networking
unavailable. Calls to `rstan::stanc()`, `stanc_builder()`, `stan_model()` or
`download.file()` during binary use cause failure. Installed R dependencies
are still required. This is a same-host Linux test, not a cross-platform
binary distribution test. `check_native_bridge.R` also supports the earlier
shared-library experiment; it is not needed for the source-package route.

To regenerate the preserved RK density C, use the generic ReactiveKernels
maintainer exporter with matching LLVM/Enzyme toolchains and the preserved
LLVM-CBE compatibility patch. The emitted primal, ordinary Enzyme wrapper,
generation recipe and exact tool hashes are in `generated/density`.

```sh
python3 "$RK_SOURCE/benchmark/cpp_export/export.py" \
  inst/dev/rk/generated/density/enzyme-wrapper.cpp "$NEW_EXPORT_DIRECTORY" \
  --clang "$CLANG" --opt "$OPT" --enzyme "$ENZYME_PLUGIN" --cbe "$LLVM_CBE" \
  --define portable_epinow2=rk_epinow2_status_raw \
  --define epinow2_logdensity_portable=rk_epinow2_density_raw \
  --define epinow2_gradient=rk_epinow2_gradient_raw
```

The resulting C pairs with `generated/density/epinow2_rk_adapter.c` and
`model_api.h`. The adapter only validates and marshals data; it has no model
equations or derivatives. This historical generation used emitter `b8e459ecd`,
Enzyme runtime activity, post-AD LLVM optimisation and patched LLVM-CBE.
Its static-activity defect was repaired upstream; current generation uses
ordinary static activity. The historical bounds checks
exclude the huge dimensions affected by later generic emitter fixes.

`manual/provenance.json` records the earlier manual-density proof. Generated
files are kept byte-for-byte rather than restyled. The preserved Enzyme
wrapper changes only its include path to the local primal. Prediction sources
come from emitter `c66661230`, with exact hashes and the owner-supplied replay
script recorded in `generated/prediction-provenance.json` and
`reproduce_predictions.jl`; they are not labelled as `b8e459ecd` output.
For that historical replay, retrieve the authored model from EpiNow2 commit
`c1c5cae70c304be005f3cac641765a8411d1e47d`; the working model has since gained
runtime observation-family inputs. The old model's recorded SHA remains
`84eacae95269f49cf21cfb540a7d9aff3a25e869e00e0f33a96c645ec725d421`.

## Historical model and boundary

The two unconstrained parameters are `(log R_mean, initial_log_infections)`.
The packed constant data contain these 12 entries, followed by `G` forward
generation probabilities, `N` counts and `N` one-based observation times:

1. Forecast-inclusive observation-grid length `T`.
2. Observed-grid length, at most `T`.
3. Seeding length.
4. Generation-PMF length `G`, including zero lag with zero probability.
5. Number of observations `N`, which can be zero.
6. Number of initial counts used for the initial-infections prior.
7. Maximum Newton iterations.
8. Newton tolerance.
9. Prior mean of log Rt.
10. Prior standard deviation of log Rt.
11. Prior standard deviation of initial log infections.
12. Observation likelihood weight.

`package_api.R` checks lengths, finite values, non-negative integer counts
and valid observation times before calling the pointer interface. The ABI
accepts each vector as a pointer plus an `int64_t` runtime length, and the
gradient writes into a caller-owned buffer. The C adapter preserves that
ABI around the C backend's emitted signatures.

## Historical evidence and limits

`evidence/stan-reference.json` compares the full upstream
`estimate_infections.stan` at commit
`5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c` with three manual-oracle points.
Density differences agree within 5.7e-14 after removing the shared constant
omitted by RStan. Rt, infections and reports agree within 5.7e-14.
The released v1.9.0 initial-Rt Jacobian differs from this corrected main.
`evidence/runtime-stan-reference.json` adds two points with changed runtime
lengths and zero counts. Density differences agree within 3.6e-15, and all
three transformed arrays agree exactly with the compiled upstream model.

Upstream uses an implicit-root derivative for `R_to_r`; this experiment uses
ordinary Enzyme differentiation through the finite Newton iteration. The
three upstream-minus-oracle first-coordinate differences are -5.44e-7,
7.66e-6 and 2.46e-5. The evidence reports this distinction explicitly.
The two additional runtime points differ by -4.50e-8 and 2.17e-6.

`evidence/actual-rk/point-comparison.json` records seven compiled point tests
with zero sampler chains. Density errors are at most 1.5e-14 and Enzyme
gradient errors against finite differences at most 1.1e-7. The input cases
include no observations and changed time, seed and generation lengths.
`evidence/actual-rk/package-check.log` records `R CMD check` with Status OK.
The stripped binary archive is 595,134 bytes and its installed shared object
1,204,416 bytes, excluding R dependencies. It passed a fresh binary reinstall
with R compilers and model generators disabled and networking unavailable.
Two generated-loop GCC warnings remain in `generated-c-warnings.txt`.

Historical evidence in `evidence/binary-runtime.json` records the manual
density checkpoint, and `evidence/actual-rk/binary-runtime.json` its RK successor,
including no observations and changed time, seed and generation lengths.
Five points also have compiled upstream reference evidence; the no-observation
and sparse-observation configurations test the manual oracle. All seven RK
prediction results agree with the oracle within 1.5e-14. Four-chain fits use
500 warmup and 1000 retained iterations per chain on three datasets. Those
completed runs are historical results, not required checks or current rerun
behaviour. Checks were not `--as-cran` or checks of the whole EpiNow2 package.
`evidence/final-assembly.json` confirms that adding the RK licence notice
changed only attribution files from the tested package assembly.

The historical package checkpoint covers fixed Rt
and Poisson observations; the additional graph increments and their receipts
are linked above. Truncation, weekly effects, scaling and population depletion
remain outside the checkpoint. The checked-in
C backend uses the ReactiveKernels maintainer patch for allocation
attributes, Boolean spelling and inline declarations. It has compiler checks
with GCC and Clang on Linux. No macOS or Windows claim follows from these tests.
`platform/check-native-macos.sh` preserves a standalone density/gradient
package gate. It contains no sampler tests and requires its own native-run
approval; syntax checks are not native platform evidence.
The approved native run passed five source and compiler-disabled binary
density/gradient fixtures on macOS arm64, but its overall exit was 1: archive
naming stopped `R CMD check` before package checks. The log also reports 2,410
compiler warnings. `platform/assessment.json` retains this partial result.
The naming repair is checked locally; the revised script has not run on macOS.

The other model entry points (`estimate_secondary`, `estimate_truncation`,
`estimate_dist`, `dist_fit`, `simulate_infections` and `simulate_secondary`)
are not ported. Production integration still needs the existing option/data
builders, initialisation, fit extraction and prediction interfaces to work
across those configurations, with reference comparisons for each branch.
The separate GP graph increment takes basis count `M` and boundary `L` as
runtime inputs. Automatic selection of these values and the associated prior
quantile preprocessing remain unported; graph parity does not establish full
default-option preprocessing coverage.

The historical skeleton's maintainer identity is a placeholder. The model
transcription
inherits EpiNow2's MIT attribution; the Newton iteration carries the upstream
CDCgov/Rt-without-renewal Apache-2.0 attribution. The assembler includes both
licence notices and the MIT notice for the RK runtime. rstantools bindings use
GPL >= 3. A final generated-source and licence audit remains necessary before
publication.
