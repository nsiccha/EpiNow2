# Standalone GP evaluator package

`source/rkgpeval/` is `rkgpeval` 0.0.6, a developer R package compiled from
the one authored model as it stood at `cdb0adb9` (`../../generated/primary.jl`
at commit `591241f2`; the model has since gained inputs). EpiNow2's
own source package excludes it, and it changes no EpiNow2 function. It has no
fitting or sampling functions. A source installation needs only R's C17 and
C++17 compilers; no Julia, Enzyme, LLVM or LLVM-CBE runs.

| Function | Returns |
|---|---|
| `gp_basis(data)` | The GP basis, from the model's eight basis inputs. |
| `gp_evaluate(q, data, mode, basis)` | The density and its ordinary Enzyme gradient with respect to `q`, for the full or staged cut. |
| `gp_trajectories(q, data)` | `R` and `expected_reports` for model days 1 to `n_time`, and `infections` for `seeding_time + n_time` days, seeding history first. |

The density and gradient come from portable C built with libEnzyme
`71799732` (`kernel.c`, `0d2e51ce`). Its full cut equals the accepted
observation-model results (`../observation-params/`) bit for bit. The
trajectories come from three portable C++ output queries of the same model.
They read only the 26 inputs those outputs depend on, so likelihood and prior
settings may be left out. The observation inputs added in 0.0.4 are optional:
left out, each switches its component off, except `day_of_week`, which is
required while `week_effect` is not 1.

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
| 0.0.6 | Kernel rebuilt with libEnzyme `71799732`: R CMD check is Status OK, and the Enzyme export reproduces byte for byte | `0.0.6/` | `source/rkgpeval/` |
| 0.0.5 | A missing `day_of_week` is refused while the week effect is on | `0.0.5/` | `source/rkgpeval/` at commit `591241f2` |
| 0.0.4 | Observation model (estimated dispersion, day-of-week effect, reporting fraction), libEnzyme `6290f193`; `original` mode retired, so `full` is the default | `0.0.4/` | `source/rkgpeval/` at commit `b828428c` |
| 0.0.3 | Kernel with accepted fixed-dispersion NB2 gradients | `0.0.3/` | `source/rkgpeval/` at commit `6e83aa7c` |
| 0.0.2 | `gp_trajectories()` | `0.0.2/` | `source/rkgpeval/` at commit `33213a7a` |
| 0.0.1 | `gp_basis()`, `gp_evaluate()` | `0.0.1/` | `source/rkgpeval/` at commit `8b62a802` |

The 0.0.1 and 0.0.2 evidence directories mirror the compiler owner's durable
bundles; 0.0.3's evidence was produced here. In each, archives, compiled
objects and duplicate copies are left out and pinned by hash in
`preservation.json`. There is one maintained package tree. Earlier sources are
recovered from the commits in the table, as `0.0.1/README.md` explains.

## Limits

Acceptance is for Linux x86_64 with R 4.5.2 only. Gradients are accepted for
Poisson and NB2 observations with a fixed or estimated dispersion, the
day-of-week effect and reporting-fraction scaling, with only `q` active; a
fixed dispersion is data. R CMD check of 0.0.4 and 0.0.5 reported one
warning, GCC's `-Wstringop-overflow` in Enzyme's generated cache-growth code
(Enzyme snag `packed-cache-gro-086964ef`); 0.0.6, built with the repaired
Enzyme, is Status OK. The trajectories are checked against RK's native
outputs and an independent manual R oracle. They are not checked against
Stan's own trajectory outputs, which were never cached. No binary release is
published.
