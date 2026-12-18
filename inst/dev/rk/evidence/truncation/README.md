# `estimate_truncation` from its `@brm` declaration

`epinow2_truncation_model()` in
[brm_models.jl](../../generated/brm_models.jl) is upstream's
`estimate_truncation.stan` (EpiNow2 main `ceaa91dd`, MIT EpiForecasts). It
estimates how incomplete the newest counts of a series are from successive
snapshots of it.

## The model

The latest snapshot is divided by the fraction of each day's reports it holds
so far. Each earlier snapshot is then expected to hold its own, smaller
fraction of that, plus a constant `sigma`:

```text
trunc_obs = latest_complete[day] * F(age in the earlier snapshot) + sigma
```

`F` is the cumulative truncation delay, the same `truncation_cmf` the other
two models read. A snapshot's cells are its days that the delay reaches back
to from its last one, at most as many as the delay has entries.

`epinow2_snapshot_inputs` lays the cells out once per data set: each one's day,
its entry of `F` and its count. The density then only indexes, so the numbers
of snapshots, days and delay components are run-time inputs. The delays, the
parameters and the observation model are the fragments the infections and
secondary models use.

The program returns the cumulative delay (`truncation_cmf`), the expected
counts of the earlier snapshots (`trunc_obs`), every snapshot reconstructed
(`recon_obs`) and each count's log likelihood (`pointwise`). Upstream's
`gen_obs` is a random draw and is not covered.

## Reference points

[`make_points.R`](make_points.R) captures the data of fourteen
`estimate_truncation()` configurations just before the fitting call and
evaluates the installed package's Stan model at three points each, with zero
chains. [`reference.R`](reference.R) is an R oracle that shares no code with
the model. At every point its paths match Stan's to 1e-10, Stan's density minus
its own is constant, and Stan's gradient matches its central differences.

| Configuration | Exercises |
| --- | --- |
| `lognormal_negbin`, `lognormal_poisson` | The default delay with both observation families |
| `gamma_delay`, `weibull_delay`, `weighted_delay` | The other delay families and a prior weighted by the number of days |
| `fixed_nonparametric_delay`, `estimated_nonparametric_delay` | Nonparametric delays |
| `composed_delay` | A gamma delay plus an estimated nonparametric one |
| `two_snapshots`, `uneven_snapshots` | Other numbers and spacings of snapshots |
| `windows_cut_short` | Snapshots shorter than the delay, so windows start on the first day |
| `sparse_counts` | Small counts, zeros among them |
| `fixed_parameters` | Fixed overdispersion and `sigma` |
| `no_likelihood` | The prior alone |

`delay_opts()` refuses a Weibull delay, but the Stan model takes one. That
configuration is the gamma's data with `delay_dist` 3.

[`points_jl.R`](points_jl.R) writes the points as [`points.jl`](points.jl) with
the field mapping of `R/rk.R`:

```sh
Rscript inst/dev/rk/evidence/truncation/make_points.R points.rds
Rscript inst/dev/rk/evidence/truncation/points_jl.R points.rds \
  inst/dev/rk/evidence/truncation/points.jl
julia --startup-file=no --project="$build/env" \
  inst/dev/rk/evidence/brm/check_truncation.jl "$points"
```

## Results

The program was checked at all 42 points with the revisions of
[the declarations' notes](../brm/README.md#tested-revisions). One declaration
was bound to `lognormal_negbin` and moved to the other 13 configurations with
`reprocess`.

| Largest difference | Julia | C from R | Wasm from Node |
| --- | --- | --- | --- |
| Stan density offset spread | 2.33e-10 | 2.33e-10 | 2.33e-10 |
| Absolute gradient residual | 2.20e-8 | 2.20e-8 | 2.20e-8 |
| Scaled gradient residual | 1.22e-10 | 1.22e-10 | 1.22e-10 |
| Trajectory cut, scaled | 2.04e-12 | 2.19e-12 | 2.39e-12 |
| Oracle density, scaled | 3.34e-13 | 2.42e-13 | 3.49e-13 |

The compiled values and gradients matched native Julia to 1.92e-13 and
6.77e-13 (scaled), and the gradients matched central differences to 7.24e-6.
The compiled checker refused 15 malformed inputs. The installed package passed
every configuration through `R/rk.R` as well
([the package's notes](../../package/README.md#results)), and the package's
test holds `composed_delay` to Stan.

The compiled entry returns `pointwise` keyed by observed site, as the
program's `:pointwise` query does. `R/rk.R` and the checks take its one site,
`cases`. Without a likelihood the program's pointwise terms are zero, while
Stan's `log_lik` still holds each count's log likelihood.
