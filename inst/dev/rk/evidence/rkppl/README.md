# The model as one ReactiveKernelsPPL program

`../../generated/primary.jl` now states EpiNow2's `estimate_infections` model
as one `@rkppl` program, `epinow2`, over EpiNow2's own epidemiology kernels.
ReactiveKernelsPPL owns what the model used to do by hand:

- the bound transforms and their log-Jacobians (`bounded_parameter`,
  `bounded_log_jacobian`): parameters are declared with Stan's bounds,
  `restricted.(Flat.(), lower, upper)`, whose transforms are Stan's;
- priors chosen by an integer code (`prior_log_density`): built-in family
  factors (`LogNormal`, `Gamma`, `Normal`) on the entries whose code selects
  them, from data-only row selections;
- the unpacking of the unconstrained vector by offsets: the layout names
  each coordinate (`coordinate_names`), so a Stan point maps onto it by name,
  the day-of-week simplex included (RKPPL 0.1.377 samples Stan 2.37+'s
  simplex coordinates).

Data keep upstream's Stan names. `params`, with `params_lower`,
`params_upper`, `prior_dist` and `prior_dist_params`, is upstream's vector of
estimated parameters; each `param_id_*` is a position in it, or 0 for the
fixed value beside it.

## The simplex and the initial-Rt Jacobian

`day_of_week_simplex ~ Dirichlet(ones(week_effect))` samples Stan 2.37+'s
coordinates from RKPPL 0.1.377 on: the softmax of the isometric sum-to-zero
map, with log-Jacobian `sum(log p) + log(K) / 2` (snag
`rkppl-simplex-co-e8d1963b`, the user's decision `1a8gypm` on
ReactiveKernels). Earlier releases sampled stick-breaking coordinates, so a
point with a day-of-week effect (`week_effect > 1`) could not be compared
with Stan pointwise. The Dirichlet's density is the constant
`log Γ(week_effect)`, which Stan's implicit uniform prior leaves out; it
moves the density by a constant per group and so stays within the check.

The initial-Rt Jacobian, `log(R[1]) - log(R_mean)` (Stan adds it because the
user's prior is on the derived `R[1]` while the sampler moves `R_mean`), is
the dotted `LogDensity` factor `primary.jl` states. RKPPL 0.1.365 builds it
as a caller-owned prior factor (snag `rkppl-caller-own-ad0a4fed`, decision
`1bbkgdx`), so `epinow2` itself is checked below.

Two adjustments stay inside RKPPL's documented surface: the weighted delay
prior is the normal with `sd / sqrt(w)` (equal to `w` times the normal log
density up to a data constant; `weighted` applies to responses only), and
`obs_weight` is filled to the response's length (weights are arrays).

The GP noise is the data basis `Matrix` times its coefficients,
`gp_basis * gp_coefficients` (`c87903e0`), not an index loop over the basis.

## Native acceptance against Stan

RK `ac64db57b` (RK 0.1.575, RKPPL 0.1.377), Enzyme.jl dogfood `0dfbbbbc`
(libEnzyme `710a638b`), Julia 1.10.12. `setup.sh` resolves the environment;
`rkppl_points.py` writes the 354 developer points (stage 3 observation
parameters, the combined NB2/GP check, `merge1`, `periodic2`) as the
program's data, with each earlier coordinate's parameter and entry;
`check_native.jl` evaluates the sampler density and its Enzyme gradient at
each point, mapped by name, and compares with Stan under
`delays/check_compiled.py`'s thresholds.

**All 118 groups (354 points) pass.**

- **The 90 groups without a day-of-week effect (270 points).** Stan minus
  the model's density is constant per group within 2.5e-12 (bound 1e-9);
  the gradient's attribution residual is at most 2.9e-9 absolute (bound
  5e-7) and 3.2e-10 scaled (2e-7). Every value and gradient is
  bit-identical to RK `cbc92f811`'s.
- **The 28 groups with a day-of-week effect (84 points)**, now that the
  simplex samples Stan's coordinates. The density offset is constant per
  group within 5.9e-11; the attribution residual is at most 5.0e-8
  absolute and 4.4e-8 scaled. The largest offsets are the 100-day
  population groups, whose densities are the largest.
- **The 32 groups with R-oracle trajectories match it**: `R_adj`, `gen_R`,
  `infections`, `r` and the GP noise are within 4.2e-15 of the oracle
  (bound 1e-10), relative to 1 + |oracle|, in all 32, including the 8 with
  a day-of-week effect (the trajectories do not read the simplex).

Three groups carry a recorded Stan exception and are reported, not gated:
`mixed_estimated_weights_nb2_hold` (Stan Math `gamma_p`) at 1.690e-3,
`weibull_large_shape_all_SE_length100_basis16` (`gamma_p` again, with a
day-of-week effect, so first compared now) at 2.428e-3, and
`periodic_lower_scale_length100` (log Bessel at large arguments) at
3.459e-6 and spread 8.68e-8. Each equals the residual the earlier compiled
kernel recorded in `delays/merge1` and `delays/periodic2`.

`native/stan-points.json` holds every point's value, gradient, residuals and
trajectory differences. Before RKPPL 0.1.365 built the dotted factor, the
same check ran on a variant that stated it as one undotted observation (RK
`4f23b536c`, RKPPL 0.1.354): `epinow2` gives the same values and gradients
within 3.1e-16 scaled, 283 of the 354 values bit-identical. Against the
index loop over the basis (RK `5d0335b19`), the product gives 347 of the 354
values bit-identical and every value and gradient within 6.7e-14 scaled.
RK `cbc92f811` gives every value and gradient bit-identical to RK
`e2b99c2cd` (RK 0.1.564, RKPPL 0.1.365).

## Compiled C++ against Stan

RK `ac64db57b` (RK 0.1.575, RKPPL 0.1.377), the same Enzyme.jl and Julia;
static Enzyme is the LLVM 21 plugin of native `dogfood` `8d0630fb`.
`emit_cpp.jl` translates nine entries once each with `cpp_entry`: the sampler
density `epinow2_lp` (with `gradient = :unconstrained`), the data entry
`epinow2_data` and upstream's seven trajectories. It writes them with
ReactiveKernels' R and wasm bindings, plus a `value/` set whose density has no
gradient entry and so compiles without the Enzyme plugin. `compiled_inputs.jl`
writes every group's data and points by the program's coordinate names.
`build_library.sh` builds the entries and bindings with `R CMD SHLIB`.
`check_compiled.R` calls them through `.Call` under `check_native.jl`'s
thresholds, repeats each call, and checks that inputs are unchanged.
`compiled/` holds the results; `compiled/SHA256SUMS` names the sources,
the plugin, the exported C and both libraries.

- **One source per program.** Each entry was emitted from all 118
  reference bindings, and each emits one source for all of them
  (`compiled/variants.txt`). The day-of-week simplex, whose length is data,
  is one program at every length, length 1 included (RKPPL 0.1.369, snag
  `rkppl-cpp-simple-93bbe419`). Before, `epinow2_lp`, `reports` and
  `obs_reports` folded a length-1 Dirichlet to a constant and emitted a
  second source for the 28 bindings with a day-of-week effect. Emitting
  the nine entries from the 118 bindings took 19.9 minutes and 2.1 GB. The
  basis `Matrix`, which the data entry returns, puts the density on the
  record ABI; its gradient entry `epinow2_lp_gradient` takes the same input
  record (RK 0.1.564).
- **Values, value-only library** (`compiled/value-check.log`): all 118
  groups pass, 0 failures.
  - In the 90 groups without a day-of-week effect (270 points), Stan minus
    the compiled density is constant per group within 3.41e-12 (bound
    1e-9), apart from the recorded exception `periodic_lower_scale_length100`
    (8.68e-8). The values are within 2.0e-14 of the native ones above (41
    of 270 bit-identical), and bit-identical to RK `cbc92f811`'s.
  - In the 28 day-of-week groups (84 points), Stan minus the compiled
    density is constant per group within 5.9e-11, and the values are within
    3.2e-15 of the native ones (29 of 84 bit-identical).
  - The data entry's basis `Matrix` passes through R into the density.
    Every repeat returns the same bits, and no input, the basis included,
    changes.
- **Trajectories**: `R_adj`, `gen_R`, `infections` and `r` are within
  6.9e-15 of the R oracle at all 75 points of the 25 groups that have one,
  the 8 day-of-week groups included. The periodic groups' `gp_noise` oracle
  is checked natively only: no package entry computes it.
- **Gradients, static Enzyme through portable C**
  (`compiled/gradient-check.log`): all 118 groups pass, 0 failures.
  `export_c.sh` differentiates `epinow2.cpp` with the LLVM 21 plugin of
  Enzyme's native `dogfood` `8d0630fb`, which RK names as the minimum for
  its one-block arrays (RK 0.1.565 and later; snag
  `rkppl-cpp-gradie-4fefe0bf`). `build_plugin.sh 8d0630fb` builds that
  commit. The plugin used here was built by Enzyme's own lane; its
  checksum is in `compiled/SHA256SUMS`, and the export's commands and tool
  versions are in `compiled/export-manifest.json`. The export took 4
  minutes 9 seconds and 2.2 GB. `llvm-cbe` writes 33 MB of C, which gcc
  compiles through `R CMD SHLIB`; R loads it with no Enzyme, LLVM or
  Julia.
  - The compiled gradient agrees with Stan as closely as the native one.
    In the 90 groups without a day-of-week effect, the attribution
    residual is at most 2.9e-9 absolute and 3.2e-10 scaled (bounds 5e-7
    and 2e-7); in the 28 with one, at most 5.0e-8 and 4.4e-8. The three
    recorded Stan exceptions above give the same residuals, 1.690e-3,
    2.428e-3 and 3.459e-6.
  - Against the native Enzyme gradient, every compiled gradient is within
    2.2e-12 scaled (2 of 354 bit-identical). The largest gap is in
    `periodic_lower_scale_length100`, the log-Bessel exception; every
    other group's is within 2.1e-13.
  - The gradient entry's values are bit-identical to the value-only
    library's at all 354 points. Its trajectories differ from the R oracle
    by exactly what the value-only library's do.
  - Enzyme prints eleven warnings (`compiled/enzyme-warnings.log`). Five
    are `Mismatched activity` on a `phi` whose constant arm is an empty
    array or the sentinel pointer `-8`; Enzyme assumes a zero derivative
    there. Six say it adapted the custom rules for the logistic, log rising
    factorial and loggamma to constant arguments. The gradients above were
    measured with them.

## Re-checked at RK `0131568fe`

RK `0131568fe` (RK 0.1.598) re-emitted both programs with the eleven-patch
llvm-cbe and the plugin of native libEnzyme `2011d7dd`. `check_compiled.R`
passed with no failures on native, GCC and Clang builds, for the 118
infections groups and for 9, 10 and 11 secondary groups (stage 1, stage 2,
and stage 2 with weights).
- The worst spread of Stan minus the density is 5.94e-11 (was 5.89e-11).
- The gap to the native gradient is at most 2.2e-12 for the infections
  density and 9.6e-13 for the secondary density.
- The three builds are bit-identical at all 354 + 27 + 30 + 33 points.
- Against the accepted library, 283 of the 354 values and 247 of the
  gradients are bit-identical, the rest within 2.7e-15 and 5.6e-15 scaled,
  and all 2,478 trajectories are identical.

The package vendors the same emission built with the plugin of libEnzyme
`9423ee9f`, which returns the same bits at all 354 developer points
([package README](../../package/README.md)).

## Next

The package adopts these entries: EpiNow2's own package builds the exported
C with R's toolchain and compares it with its own Stan model. Any emission
later than RK 0.1.575 needs RK 0.1.582 or later: RK 0.1.578 to 0.1.581
cannot emit `R_adj` (snag `cpp-conditional-9ae31fcc`).
