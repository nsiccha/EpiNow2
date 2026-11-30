# GP basis preprocessing

The single authored model `../../generated/primary.jl` now names its data-only
GP sine basis as one recipe, `gp_basis`. The density reads that table instead
of evaluating the sine expression inline. The expression, its operation order
and the existing accumulation order are unchanged. The table is time-major:
entry `(t - 1) * gp_M + j` holds basis function `j` at time `t`. It depends
only on `gp_on`, `gp_M`, `gp_L`, `n_time`, `n_centre`, `gp_stationary`,
`gp_future_fixed` and `gp_fixed_from`.

The same graph therefore serves two slices. A basis query (WANT `gp_basis`)
prepares the table once. A density query that lists `gp_basis` in its HAVE
inputs takes a supplied table and does not recompute any sine. The full
density remains available and computes the table itself. No second model or
derivative was written.

The owner's checks on compiler revision `7ae4081078` pass. These comprise 306
native assertions over 16 fixtures, including GP off, stationary and
nonstationary paths, future fixing, one and sixteen basis functions, both
covariances and empty observations. Ordinary Enzyme gradients over `q` from
the original, full and staged sources agree exactly at the 16 points. The
largest scaled difference from independent finite differences is 1.81e-8.
The basis matches the archived R sine oracle exactly. Supplied inputs and
basis bytes are preserved. A too-short active basis fails through the existing
checked read; surplus entries are ignored. With the GP off, the basis is not
evaluated. The emitted staged density contains no sine call, and its loops and
sizes remain runtime values.

Scope limits:

- Only the Poisson branch was exercised. The NB2 branch is unchanged in the
  same source but not tested here.
- Only `q` is active. The supplied basis is a constant, so no derivative with
  respect to preparation settings such as `gp_L` is represented.
- The caller must regenerate the basis whenever one of its inputs changes. A
  stale table of the right length cannot be detected.
- The order of the first error for invalid active `gp_L`, `rho` or `q`
  combinations was not established.
- No fits or chains ran, and no numerical check was rerun for this
  consolidation.

The ordinary-Enzyme library resolves the generated `digamma` call through the
compiler owner's existing Rmath binding. The first link without it failed and
is retained (`compiled-before-rmath-link.log`). The native receipt was
recovered from its log after a TOML serialisation error in the receipt writer;
the executed driver is `check_native-before-toml-fix.jl`.

`review/` contains the independent read-only review checklist and verdict: no
source-semantic blocker. Reversing `basis.patch` on the current `primary.jl`
reconstructs the previous model `12bdb394`, which produced the frozen
fixed-dispersion NB2 evidence. `preservation.json` pins every original file,
including the three full-size emitted sources and the libraries that are not
kept here. Scripts retain the owner's workspace paths; they are archival
recipes, not standalone build commands for this checkout.
