# Stable susceptible depletion

The authored model uses `-expm1(-a)` for `1 - exp(-a)`, where
`a = R * infectiousness / susceptible`. Both the package's C++ renewal
forward pass and its existing adjoint use the same stable expression.
The equations, population floor and branch conditions are unchanged.
Enzyme still supplies every derivative of the RK model.

`reference.R` creates 14 points from the existing population fixtures:
ordinary and tiny infections, every depletion mode, a binding population
floor, estimated population, and a 100-day Gaussian-process case with
reporting effects. The independent R oracle already uses `expm1`.
`check_native.jl` compares infections with relative tolerances, so returning
zero for tiny infections fails, and checks an independent geometric limit.
`check_compiled.py` adds oracle and fourth-order finite differences to the
existing 174-point density/gradient gate. It uses steps of `1e-3` and
`1e-4`: smaller steps lose precision when subtracting the large log densities
of the 100-day case. No models are fitted or sampled.

From the repository root, under one compute token, run
`bash inst/dev/rk/evidence/depletion/run.sh ENV OUTPUT`, with a prepared
ReactiveKernels environment, a fresh output directory and `ENZYME_PLUGIN`
set for the existing `observation-params/build.sh` toolchain.

## Verification

On Linux with Julia 1.10.12, ReactiveKernels `06c4172c` (0.1.469),
ReactiveKernelsDistributionKernels 0.1.23 and Enzyme `71799732`:

- Native infection checks: 57 assertions; maximum relative error `4.45e-16`.
- Existing 174 points: maximum density error `1.82e-12` and scaled
  finite-difference gradient error `1.54e-8`.
- New 14 points: maximum scaled gradient error `4.43e-8` against the R
  oracle and `1.46e-7` against the compiled density's finite differences.
- Native LLVM and portable C built with GCC and Clang agree exactly at all
  188 points; the existing checks also cover malformed inputs and recovery.
- The package's `test-stan-infections.R` passes 613 assertions, including
  all 15 active/data input combinations against Stan autodiff and finite
  differences, with tiny infections scaled to remain visible in the target.

The emitted model source has SHA-256
`4604852aab68f6439371b630ee1b0d1b4305a5cce013733710d160a79a2fb257`;
its C++ emission has SHA-256
`7a93aa0434661948570779a4e81b9ef07de92f5b972f3f55957bb0e4ae928a79`.
Historical Stan comparisons can share the original cancellation and must
not replace these small-infection and finite-difference checks.
