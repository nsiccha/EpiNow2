# Fixed-dispersion negative-binomial increment

The shared authored graph in `../generated/primary_fixed_rt.jl` now selects
Poisson or NB2 through runtime data. NB2 calls the owned distribution law;
the model does not copy its stable rising-factorial implementation. Upstream
reporting overdispersion maps to `phi = 1 / dispersion^2`. The density has no
clamp or Poisson fallback; upstream applies those guards only in simulation.

The two active coordinates remain log mean Rt and initial log infections.
Dispersion is fixed data in this increment. There is no dispersion prior or
Jacobian. The ordinary upstream priors and finite Newton growth calculation
are unchanged. Inferred dispersion and consolidation with the shared GP and
reporting-delay graph remain subsequent work.

The retained evidence contains 36 native Julia densities and direct full-Stan
reference evaluations, all without sampler chains. Fixtures cover the owned
law's count and concentration boundaries, zero and fractional likelihood
weights, runtime Poisson, and tiny and large means. The largest native/R
density error is 1.39e-9 near concentration 2^30, almost constant across active
coordinates; the maximum scaled error is 7.16e-12.

Compiled NB2 gradients are pending. The emitter owner has identified an
unsupported algorithm constant in the owned rising-factorial source. The
downstream model retains the owned law while that generic support is added.

To reproduce the full compiled comparison after that support is available,
set the toolchain variables documented by `run.sh`, then run from the EpiNow2
repository root:

```sh
bash inst/dev/rk/nb2/run.sh .cache/rk/nb2-reproduction \
  .cache/rk/reference-model.rds
```

The reference RDS is the compiled full upstream model from
`../check_reference.R`. The driver evaluates matched unconstrained points with
zero chains. It records ordinary Enzyme gradients, independent R and compiled
finite differences, and a diagnostic attribution of upstream's implicit-root
gradient difference. No diagnostic derivative replaces the emitted gradient.

The probe ABI adds family and fixed dispersion after the previous packed data
payload. It is internal evaluation scaffolding, not a public backend API.
The C adapter validates these fields and marshals inputs; it contains no model
equations or derivative formulas. R's registered `.Call` interface supplies
direct density and gradient evaluation without a sampler dependency.
