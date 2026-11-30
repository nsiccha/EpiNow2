# Runtime GP covariance selection

The owner's verified increment adds a trailing `gp_squared_exponential` flag
to the same graph. True selects upstream `diagSPD_EQ`; false retains Matérn
3/2. Priors, coordinate transforms and the existing Rt/delay equations are
unchanged. Both stationary and nonstationary paths remain supported. `M` and
`L` are explicit runtime inputs; automatic preprocessing is not covered.

The preserved source checkpoint passed 885 native assertions, 34 ordinary
Enzyme LLVM fixtures and 102 matched full-Stan points, including T=100/M=16,
both covariance midpoint cases, GP off, empty observations and held forecasts.
Density differences agree within 4.55e-12. The largest raw gradient difference
is 0.00346536; the finite-Newton versus implicit-root diagnostic leaves a
maximum residual of 4.82e-9. No exact gradient equality is claimed. No sampler
chains ran and no new CBE export was attempted.

Seven unchanged C++ WANT cuts and their ordinary-Enzyme LLVM results are in
`../../generated/gp-covariance-checkpoint/`. The checkpoint's exact authored
model hash is
`05f5907a89ca47b36f428987830629724a38df3b959db23a8c97a8f491737b95`.

The current `../../generated/primary.jl` also retains the runtime NB2 branch.
This combined source and its configured NB2 wrapper have not been numerically
rerun while the ordinary NB2 AD defect remains under investigation. These
receipts apply to the independently tested Poisson checkpoint, not to accepted
NB2 gradients.

`preservation.json` pins the combined source's Git blob. Reversing
`nb2-integration.patch` on that blob reconstructs the exact verified covariance
source. Reversing `covariance.patch` then reconstructs the previous Matérn-only
checkpoint `65f8fac8`. Both complete hashes were verified locally. One current
authored model is maintained; older source versions remain reproducible.

Original numerical artifacts and scripts are preserved byte-for-byte. Their
recorded paths refer to the owner's maintainer workspace; this directory is
an archival receipt, not a standalone build. No compiled libraries or caches
are included.
