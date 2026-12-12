# Compiled EpiNow2 models

The current vendored R-package model is [primary.jl](generated/primary.jl): one
ReactiveKernelsPPL program, `epinow2`, over EpiNow2's own epidemiology
kernels. Composable `@brm` declarations for both `estimate_infections` and
`estimate_secondary` on `BayesianRegressionModels.jl`'s RK backend (`RKBRMI`)
and its `EpiRenewal` epi layer now live alongside it in
[brm_models.jl](generated/brm_models.jl), with [full parity, JAX, and C++
evidence](evidence/brm/README.md) (118/118 infections + 20/20 secondary Stan
reference groups, Form-2 BVN parity vs `primary.jl`, standalone Python/JAX
including 2-zone pooled DRC, and `estimate_secondary` `cpp_entry`). Re-vendoring
`src/epinow2.c` from `brm_models.jl` awaits the three upstream BRM `cpp_entry`
snags listed in that receipt.

`primary.jl` covers the primary infection model, including its delay,
observation, population, back-calculation and Gaussian process components.
Its [check against Stan](evidence/rkppl/README.md) covers the program
natively and compiled, with its static-Enzyme gradient. Another `@rkppl`
program with its own priors [reuses its kernels](reuse/README.md) by
including the file into a module. The
[package integration](package/README.md) vendors the program's compiled
density, gradient, data entry and trajectories into EpiNow2's own package.
The NB2 generator and the depletion check still read the hand-written kernel
`primary_rt_delay`, so they regenerate only from `dd5fd4a1` until they move
to the program's C++. Static Enzyme differentiates the program, applying the
derivative rules ReactiveKernels registers for six functions. Sizes
and numerical settings remain runtime inputs. Validation uses fixed points,
with no fits or sampler chains.

`inst/dev` is excluded from EpiNow2 source packages. The package integration
places generated C in the root `src` directory and provenance in `inst/rk`.
It adds no exported function or backend option and does not change the model
used by `estimate_infections()`. It replaces an earlier generation from the
hand-written kernel, withdrawn in `194243bc`; commit `4e276633` is the last
that carries it.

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

## Removed: the historical Poisson package and its manual model

The fixed-Rt/Poisson package assembly, which ran the RK density inside
Stan's sampler, its hand-written C++ model (`manual/`), its first RK++
density export (`generated/density/`), its prediction sources and its
`.Call` checks were removed after commit `777b13f3`. They duplicated the
current route: the one authored model, its emitted cuts and EpiNow2's own
package integration (`package/`). They are still in that commit's history.
The NB2 evidence keeps the fixed-Rt R reference it uses, now at
`nb2/primary_fixed_rt_reference.R`. The archival
[gradient benchmark](benchmark/README.md) still describes measurements made
with the removed manual model; its replay scripts refer to those paths.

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

The archived Stan results at `5f089a4d` use an implicit-root derivative for
`R_to_r`. Their gradient comparisons account for the difference from ordinary
Enzyme differentiation through the finite Newton iteration. Since upstream
`73a31f32`, Stan differentiates the same Newton steps. New comparisons in
`check_reference.R` and the installed package use the gradients directly. The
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

The other model entry points (`estimate_truncation`,
`estimate_dist`, `dist_fit`, `simulate_infections` and `simulate_secondary`)
are not yet ported (`estimate_secondary` is ported as a `@brm` declaration in
[brm_models.jl](generated/brm_models.jl) and checked natively, via JAX, and via
`cpp_entry`, but not yet vendored into the R package). Production integration still needs the existing option/data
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
