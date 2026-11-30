# Compiled EpiNow2 gradient experiment

This maintainer experiment packages a manually transcribed fixed-Rt/Poisson
density, its Enzyme-generated gradient, RK-generated primal prediction kernels
and the existing Stan NUTS sampler.
`inst/dev` is excluded from EpiNow2 source packages. This directory does not
add a public backend or change the model used by `estimate_infections()`.

The sampler returns a genuine `stanfit`. Its external function records the
Enzyme gradient using `stan::math::precomputed_gradients`; Stan does not
differentiate the model equations. The experiment retains Stan's existing
initialisation, adaptation and diagnostics. ReactiveKernels core does not
depend on Stan.

`predict_model(fit, data)` returns matrices of paired parameter draws, Rt,
infections and expected reports. Infections include the seeding period first;
the other trajectories span the observation and forecast grid. Expected
reports do not include a further Poisson observation-noise draw.

## Reproduce

Run from the repository root. The maintainer needs R >= 4.3, the EpiNow2 R
dependencies, rstantools, testthat, jsonlite and ordinary C/C++ compilers.
No Julia, LLVM, Enzyme plugin or C backend is needed to build the checked-in
C source. `SystemRequirements: USE_C17` selects C17 through R's build system.
The checked-in RK prediction C++ uses the ordinary target C++17 compiler.

```sh
# Linux: assemble, source-build, check, reinstall the binary and fit new data.
bwrap --bind / / --dev /dev --unshare-net -- \
  bash inst/dev/rk/check_package.sh .cache/rk/reproduction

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

To regenerate C, use the generic ReactiveKernels maintainer exporter, with
matching LLVM/Enzyme toolchains. Build LLVM-CBE with its
`benchmark/cpp_export/llvm-cbe-compat.patch` first; the patch hash is recorded
in `manual/provenance.json`.

```sh
python3 "$RK_SOURCE/benchmark/cpp_export/export.py" \
  inst/dev/rk/manual/epinow2_manual.cpp "$NEW_EXPORT_DIRECTORY" \
  --clang "$CLANG" --opt "$OPT" --enzyme "$ENZYME_PLUGIN" --cbe "$LLVM_CBE" \
  --define smoke_log_density=rk_epinow2_density_raw \
  --define smoke_log_density_gradient=rk_epinow2_gradient_raw
```

The resulting `kernel.c` pairs with `manual/epinow2_adapter.c`; pass both to
`assemble_stan_package.R`. The exporter writes command logs and hashes.
`manual/provenance.json` identifies the original source and generated C
retained here. Generated files are kept byte-for-byte rather than restyled.
`generated/provenance.json` records the independent RK primal output sources
and their model graph in `generated/primary_fixed_rt.jl`.

## Model and boundary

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

## Evidence and limits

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

`evidence/binary-runtime.json` records seven compiled density/gradient tests,
including no observations and changed time, seed and generation lengths.
Five points also have compiled upstream reference evidence; the no-observation
and sparse-observation configurations test the manual oracle. All seven RK
prediction results agree with the oracle within 1.5e-14. Four-chain fits use
500 warmup and 1000 retained iterations per chain on three datasets. Maximum
R-hat is 1.0082, minimum bulk ESS 727, minimum tail ESS 1159, with zero
divergences. The binary predicts 4000 paired trajectories per fitted dataset.
`evidence/package-check.log` records `R CMD check` with Status OK.
This was not `--as-cran` and was not a check of the whole EpiNow2 package.
`evidence/final-assembly.json` confirms that adding the RK licence notice
changed only attribution files from the tested package assembly.

This is not yet a full RK backend. The density source is manual; its replacement
by actual RK emission awaits a verified gradient. Predictions use the actual
RK primal kernels. There is no coverage of time-varying Rt, delays,
truncation, negative-binomial
observations, weekly effects, scaling or population depletion. The checked-in
C backend uses the ReactiveKernels maintainer patch for allocation
attributes, Boolean spelling and inline declarations. It has compiler checks
with GCC and Clang on Linux. No macOS or Windows claim follows from these tests.

The other model entry points (`estimate_secondary`, `estimate_truncation`,
`estimate_dist`, `dist_fit`, `simulate_infections` and `simulate_secondary`)
are not ported. Production integration still needs the existing option/data
builders, initialisation, fit extraction and prediction interfaces to work
across those configurations, with reference comparisons for each branch.

The skeleton maintainer identity is a placeholder. The model transcription
inherits EpiNow2's MIT attribution; the Newton iteration carries the upstream
CDCgov/Rt-without-renewal Apache-2.0 attribution. The assembler includes both
licence notices and the MIT notice for the RK runtime. rstantools bindings use
GPL >= 3. A final generated-source
and licence audit remains necessary before publication.
