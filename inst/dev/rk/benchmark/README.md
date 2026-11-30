# Gradient benchmarks

These measurements compare full upstream Stan, historical manual C++ with
Enzyme, and RK++ with Enzyme. They run zero sampler chains. Compilation and
evaluator construction are excluded from timings. Numerical parity is checked
first; upstream's implicit growth derivative differs slightly from ordinary
AD through the finite Newton iteration.

`results.json` records seven randomised batches of warm calls from R.
`results-native.json` records repeated native gradient calls for all three
implementations, excluding R overhead per gradient. `results-initial.json`
retains the first measurement; `cpu.json` describes the measured host.

Native median microseconds per gradient on the measured Linux host:

| Time points | Full Stan | Manual C++ / Enzyme | RK++ / Enzyme |
| ---: | ---: | ---: | ---: |
| 15 | 3.76 | 0.600 | 9.07 |
| 100 | 7.41 | 3.28 | 41.9 |
| 365 | 19.2 | 12.3 | 141 |
| 1000 | 48.7 | 33.9 | 403 |

The current RK++ artifact is slower than Stan in this configuration. Generic
reverse-mode allocation costs are under investigation by the RK owner.
These results do not establish performance for other model configurations.

From this directory, run `bash run.sh /absolute/path/reference-model.rds`
to rebuild the C libraries and repeat the R-call benchmark. The reference
cache is produced by `../check_reference.R`; it contains the full upstream
model. To repeat native timings, run:

```sh
Rscript build_native_stan.R /absolute/path/reference-model.rds
Rscript benchmark_native.R
```

The native harness extracts the numerical C++ from the cached reference and
removes only the RStan services umbrella include. It uses
`stan::model::log_prob_grad<true, true>`. Header provenance is recorded without
committing another copy of the large generated Stan header. Cached references
retain absolute helper-header paths and must be rebuilt when moved to a host
where those paths differ.

The original measurements came from ReactiveKernels:cran. Preservation changed
only host paths and the optional cached-model argument in the benchmark drivers;
the numerical C bridge and recorded results are unchanged.
