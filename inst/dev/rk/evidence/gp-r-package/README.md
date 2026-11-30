# Standalone GP evaluator package

`source/rkgpeval/` is `rkgpeval` 0.0.3, a developer R package compiled from
the one authored model (`../../generated/primary.jl`, `8277d46c`). EpiNow2's
own source package excludes it, and it changes no EpiNow2 function. It has no
fitting or sampling functions. A source installation needs only R's C17 and
C++17 compilers; no Julia, Enzyme, LLVM or LLVM-CBE runs.

| Function | Returns |
|---|---|
| `gp_basis(data)` | The GP basis, from the model's eight basis inputs. |
| `gp_evaluate(q, data, mode, basis)` | The density and its ordinary Enzyme gradient with respect to `q`, for the original, full or staged cut. |
| `gp_trajectories(q, data)` | `R` and `expected_reports` for model days 1 to `n_time`, and `infections` for `seeding_time + n_time` days, seeding history first. |

The density and gradient come from the portable C accepted by the combined
check (`kernel.c`, `53c5b329`; `../combined-nb2-gp/`). The trajectories come from three portable C++ output
queries of the same model. They read only the 19 inputs those outputs depend
on, so observation and prior settings may be left out.

```sh
R CMD INSTALL inst/dev/rk/evidence/gp-r-package/source/rkgpeval
```

```r
library(rkgpeval)
fixtures <- new.env(parent = baseenv())
sys.source(system.file("test-data", "fixtures.R", package = "rkgpeval"),
           envir = fixtures)
f <- fixtures$fixtures[[1L]]
basis <- gp_basis(f$data)
gp_evaluate(f$q, f$data, mode = "staged", basis = basis)
gp_trajectories(f$q, f$data)
```

## Versions

| Version | Adds | Evidence | Source |
|---|---|---|---|
| 0.0.3 | Kernel with accepted fixed-dispersion NB2 gradients | `0.0.3/` | `source/rkgpeval/` |
| 0.0.2 | `gp_trajectories()` | `0.0.2/` | `source/rkgpeval/` at commit `33213a7a` |
| 0.0.1 | `gp_basis()`, `gp_evaluate()` | `0.0.1/` | `source/rkgpeval/` at commit `8b62a802` |

The 0.0.1 and 0.0.2 evidence directories mirror the compiler owner's durable
bundles; 0.0.3's evidence was produced here. In each, archives, compiled
objects and duplicate copies are left out and pinned by hash in
`preservation.json`. There is one maintained package tree. Earlier sources are
recovered from the commits in the table, as `0.0.1/README.md` explains.

## Limits

Acceptance is for Linux x86_64 with R 4.5.2 only. Gradients are accepted for
Poisson and fixed-dispersion NB2 observations with only `q` active; the
dispersion is data, and no derivative with respect to it is returned. The
trajectories are checked against RK's native
outputs and an independent manual R oracle. They are not checked against
Stan's own trajectory outputs, which were never cached. No binary release is
published.
