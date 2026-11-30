# Shared GP, Rt and reporting-delay checkpoint

This preserves the owner's verified graph and evidence after the shared
softplus repair `17e63f4878f6c8503dd06dd712770032e2671c8f`. The graph supports
runtime GP on/off, stationary and nonstationary Matérn 3/2, bounded and unbounded
lengthscale coordinates, held forecasts, breakpoints and fixed generation and
reporting PMFs, with Poisson observations. Runtime `M` and `L` are supplied;
automatic selection and prior-quantile preprocessing are outside this scope.

The handoff reports 599 native assertions and 23 ordinary-Enzyme LLVM fixture
checks, including the exact bounded-rho midpoint. Seven unchanged C++ WANT
cuts are preserved in `../../generated/gp-checkpoint/`. They include density,
Rt, infections, reports, GP noise, GP path and rho. No C export is accepted:
LLVM-CBE still rejected `freeze`, as retained in the export receipt and log.

`upstream-comparison/receipt.json` records 69 matched full-Stan points. Density
differences agree within 2.28e-13. The largest raw gradient difference is
9.77e-4; the diagnostic attributes it to implicit-root versus finite-Newton
growth sensitivities, leaving a maximum residual of 4.65e-10. The midpoint
case passes after the shared softplus repair. No sampler chains or generated
quantities calls ran.

The current authored model is `../../generated/primary.jl`. At the integration
blob recorded here, its runtime NB2 branch was the only addition to the
verified source. Later covariance selection is preserved separately in
`../gp-covariance/`. The combined graph has not yet been numerically rerun;
the historical results above apply to original model SHA-256
`65f8fac82fdb575ab286a752da89aa89d10a054dc5272108f21046b5c08a7fd1`.

`preservation.json` records the integrated source's Git blob and hashes.
To reconstruct the exact verified source without keeping a second maintained
model, retrieve that blob into a temporary file and reverse
`nb2-integration.patch`. The reconstructed hash was checked locally. This
also allows future graph changes without relabelling historical evidence.

The original fixture, emission and comparison scripts retain their maintainer
paths and hashes. They are archival recipes, not self-contained rebuild
commands for this checkout. Generated source and numerical receipts remain
byte-identical. No compiled libraries or caches are included.
