# Gradient speed against native Stan

Warm time per gradient for the emitted observation cut (native LLVM, static
Enzyme, model `cdb0adb9`, library from `../stage3/`) and for the cached
upstream `estimate_infections` model built natively
(`log_prob_grad<true,true>`, the harness the earlier GP benchmarks used). Both
are called in compiled loops over each configuration's three accepted points,
with the data bound once. No fits, chains or compilation are involved.

Before timing, every RK gradient is checked to be bit-identical to the
accepted `../stage3/llvm-results.json`, and every native Stan value and
gradient to match the rstan reference within 1e-9.

Median microseconds per gradient over five randomized rounds of calibrated
~20 ms batches (`results.json`, `run.log`). The host was heavily loaded (load
about 55 on 32 CPUs, 15 other token holders), so absolute times are inflated;
the two backends were interleaved in each round, and the per-round RK/Stan
ratio is given as well.

| Configuration | Days | Coordinates | RK | Stan | RK/Stan (per round) |
|---|---:|---:|---:|---:|---|
| Estimated dispersion, GP off | 15 | 6 | 13.1 | 7.3 | 1.79 (1.30–2.53) |
| 3-day week, Poisson, GP off | 15 | 7 | 11.3 | 7.8 | 1.45 (1.22–1.84) |
| Estimated dispersion, Matérn GP (4 basis) | 15 | 12 | 17.5 | 8.0 | 2.18 (1.76–2.50) |
| 7-day week, NB2, Matérn GP | 15 | 17 | 19.3 | 10.0 | 1.93 (1.69–2.91) |
| Estimated fraction, NB2, SE GP | 15 | 12 | 19.2 | 9.0 | 2.15 (1.79–2.23) |
| All three, Matérn GP | 15 | 19 | 18.3 | 8.8 | 2.08 (1.81–2.43) |
| All three, SE GP (16 basis) | 100 | 31 | 147.8 | 26.8 | 5.52 (4.10–7.96) |

Scope: the emitted cut is the original one, which recomputes the GP basis on
every gradient; Stan builds it once in transformed data. For the earlier
static GP graph, a staged cut that is given the basis was about 1.6 times as
fast as the original cut at 100 days with 16 basis functions
(`../../gp-static-952fea/README.md`). RK differentiates the finite Newton
iteration for the growth rate; Stan uses its implicit-root derivative.

`make_bridge.py` generates the RK timing bridge (`obs_bridge.c`) from the
cut's schema; it binds the data and calls the emitted ABI, with no model
maths.
