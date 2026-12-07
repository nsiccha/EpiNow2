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
  each coordinate (`coordinate_names`), so a Stan point maps onto it by name.

Data keep upstream's Stan names. `params`, with `params_lower`,
`params_upper`, `prior_dist` and `prior_dist_params`, is upstream's vector of
estimated parameters; each `param_id_*` is a position in it, or 0 for the
fixed value beside it.

## What RKPPL cannot state yet

Two gaps are snags on ReactiveKernels and `depends_on` edges of todo
`1uuejyw`:

- **The simplex** (`rkppl-simplex-co-e8d1963b`): RKPPL's simplex samples
  stick-breaking coordinates, Stan 2.37's the softmax of the isometric
  sum-to-zero map. A point with a day-of-week effect (`week_effect > 1`)
  therefore cannot be compared with Stan pointwise. The shape of the fix is
  the user's decision `1a8gypm` on ReactiveKernels.
- **The initial-Rt Jacobian** (`rkppl-caller-own-ad0a4fed`): Stan adds
  `log(R[1]) - log(R_mean)` because the user's prior is on the derived
  `R[1]` while the sampler moves `R_mean`. RKPPL accepts a density factor on
  a definition that reads parameters only through a built-in family; the
  dotted `LogDensity` factor `primary.jl` states is refused at
  `build_kernel`; the rule is the user's decision `1bbkgdx` on the snag.
  `undotted.jl` derives the variant `epinow2_undotted`, which states the
  term as one undotted `LogDensity` observation of its sum. It builds, gives
  the same sampler density, and counts the term as likelihood, so it serves
  only these comparisons.

Two adjustments stay inside RKPPL's documented surface: the weighted delay
prior is the normal with `sd / sqrt(w)` (equal to `w` times the normal log
density up to a data constant; `weighted` applies to responses only), and
`obs_weight` is filled to the response's length (weights are arrays).

## Native acceptance against Stan

RK `4f23b536c` (RK 0.1.553, RKPPL 0.1.354), Enzyme.jl dogfood `0dfbbbbc`
(libEnzyme `710a638b`), Julia 1.10.12. `setup.sh` resolves the environment;
`rkppl_points.py` writes the 354 developer points (stage 3 observation
parameters, the combined NB2/GP check, `merge1`, `periodic2`) as the
program's data, with each earlier coordinate's parameter and entry;
`check_native.jl` evaluates the sampler density and its Enzyme gradient at
each point, mapped by name, and compares with Stan under
`delays/check_compiled.py`'s thresholds.

- **The 90 groups without a day-of-week effect (270 points) pass.** Stan
  minus the model's density is constant per group within 3.2e-12 (bound
  1e-9); the gradient's attribution residual is at most 2.9e-9 absolute
  (bound 5e-7) and 3.2e-10 scaled (2e-7).
- **The 28 groups with a day-of-week effect fail**, as their simplex
  coordinates differ from Stan's.
- **The 32 groups with R-oracle trajectories match it**: `R_adj`, `gen_R`,
  `infections`, `r` and the GP noise are within 4.2e-15 of the oracle
  (bound 1e-10), relative to 1 + |oracle|, in all 32, including the 8 with
  a day-of-week effect (the trajectories do not read the simplex).

Two groups without a day-of-week effect carry a recorded Stan exception
and are reported, not gated, as before: `mixed_estimated_weights_nb2_hold`
(Stan Math `gamma_p`) at 1.690e-3 and `periodic_lower_scale_length100` (log
Bessel at large arguments) at 3.459e-6 and spread 8.68e-8. Each equals the
residual the earlier compiled kernel recorded in `delays/merge1` and
`delays/periodic2`.

`native/stan-points.json` and `native/oracle-trajectories.json` hold every
point's value, gradient and residuals.

## Compiled C++ against Stan

RK `9ede13135` (RK 0.1.559, RKPPL 0.1.364), the same Enzyme.jl and Julia.
`emit_cpp.jl` translates nine entries once each with `cpp_entry`: the sampler
density `epinow2_lp` (with `gradient = :unconstrained`), the data entry
`epinow2_data` and upstream's seven trajectories. It writes them with
ReactiveKernels' R and wasm bindings, plus a `value/` set whose density has no
gradient entry and so compiles without the Enzyme plugin. `compiled_inputs.jl`
writes every group's data and points by the program's coordinate names.
`build_library.sh` builds the entries and bindings with `R CMD SHLIB`.
`check_compiled.R` calls them through `.Call` under `check_native.jl`'s
thresholds, repeats each call, and checks that inputs are unchanged.
`compiled/` holds the results.

- **One source per program, except the day-of-week simplex.** Each entry
  was emitted from all 118 reference bindings (`compiled/variants.txt`).
  The data entry and the trajectories `R`, `infections`, `R_adj`, `gen_R`
  and `r` emit one source. `epinow2_lp`, `reports` and `obs_reports` emit
  one source for the 90 bindings with `week_effect = 1` and another for the
  28 with a day-of-week effect: a length-1 Dirichlet is folded to a
  constant when the program is bound (snag `rkppl-cpp-simple-93bbe419`).
  The written source is the `week_effect = 1` one. The gradient unit is
  byte-identical at RK `45ce698b2`.
- **Values, value-only library** (`compiled/value-check.log`): in the 90
  groups without a day-of-week effect (270 points), Stan minus the compiled
  density is constant per group within 3.18e-12 (bound 1e-9), apart from the
  recorded exception `periodic_lower_scale_length100` (8.68e-8). The values
  are within 2.0e-14 of the native ones above (46 of 270 bit-identical).
  Every repeat returns the same bits, and no input changes. The 28
  day-of-week groups return status 3 (bounds) from the density, because the
  folded simplex has one entry.
- **Trajectories**: `R_adj`, `gen_R`, `infections` and `r` are within
  6.9e-15 of the R oracle at all 75 points of the 25 groups that have one,
  the 8 day-of-week groups included. The periodic groups' `gp_noise` oracle
  is checked natively only: no package entry computes it.
- **Gradients: not compiled yet.** `export_c.sh` stops in the static Enzyme
  pass. Enzyme's type analysis rejects `rk_cpp::filled<int64_t>`, whose
  owner node joins a list of `double` arrays (snag
  `rkppl-cpp-gradie-4fefe0bf`, routed to Enzyme's `static-enzyme-ty-c74d1b08`).
  The gradient is checked natively above; the compiled gradient check runs
  once a repaired plugin exists.

## Next

The day-of-week groups wait on Stan's simplex coordinates
(`rkppl-simplex-co-e8d1963b`) and on one source for the simplex; the compiled
gradients wait on the Enzyme repair. Since RKPPL 0.1.365, the dotted
initial-Rt factor builds (`rkppl-caller-own-ad0a4fed`), so `epinow2`
replaces `epinow2_undotted` in the next run and `undotted.jl` goes.
