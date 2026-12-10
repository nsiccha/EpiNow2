# The daily update: model side

These scripts check the model side of the daily update: the t-day density
from one compiled program, the carry of a posterior draw from day t to day
t + 1, today's density with the newest count left out, and both days'
coordinate layouts. The kernels are in
[`generated/daily.jl`](../../generated/daily.jl).

## The programs

- **One program for every day.** Every size the density depends on (days,
  basis functions, breakpoints, delays) is runtime data, so the compiled
  library serves every day. [`london_days.R`](london_days.R) captures
  EpiNow2's own Stan data for London's first t days through
  `estimate_infections`, with Stan's fitting step mocked out. It then
  compares one installed library's `.rk_log_prob` with rstan at Stan's
  initial points.
- **Leaving out the newest count.** This is the same program with the last
  entry dropped from `cases` and `case_times`. No new entry point is needed.
- **Coordinates.** `coordinate_layout` gives the sizes of the nine
  coordinate blocks, and `COORDINATE_BLOCKS` names them in the model's
  order.
- **Days × coefficients.** The density forms the GP's path as a dense
  product of the days × coefficients basis with the coefficients, which is
  quadratic in the days. ReactiveKernels 0.1.609+ emits primal `rfft`/`irfft`
  to C++ and WebAssembly (pocketfft inline), and static Enzyme `49e1ca7a`+
  differentiates through pocketfft; moving the density's own GP product to a
  fast sine transform is tracked separately (`1xxm182`).
- **Compiled R package and browser targets.** `inst/dev/rk/package/vendor_daily.sh`
  and `inst/dev/rk/browser/build_daily_wasm.sh` emit the three carry entries
  (`epinow2_coordinate_layout`, `epinow2_daily_carry_rotation`,
  `epinow2_daily_carry_recentre`) from the same `generated/daily.jl` source at
  ReactiveKernels 0.1.614 (`22efaccbd`, identical `cpp_sha256` `89514e0b…`):
  - **R package:** `src/rk_daily.cpp` (262,661 B, compiled directly as C++17
    with 0 `-Wall -pedantic -Werror` warnings on GCC 15.2, Clang 21 and Clang 22),
    `src/rk_daily.h`, `src/rk_daily_bindings.c`, `src/rk_daily_exports.cpp`,
    `inst/rk/DAILY_NOTICE` (pocketfft BSD-3-Clause), `inst/rk/daily_provenance.json`,
    and private R helpers `.rk_coordinate_layout()`, `.rk_daily_carry_n_new()`,
    and `.rk_daily_carry()` in `R/rk.R` (omitting a leave-newest-out helper,
    which the sampler no longer requires).
  - **Browser / WebAssembly:** `inst/dev/rk/browser/epinow2_daily.wasm`
    (515,694 B), `epinow2_daily.bindings.mjs`, `epinow2_daily.build.json`,
    `daily_carry.mjs`, and `test_daily_wasm.mjs`.

## The carry

The carry has two kernels, run in this order.

- **`daily_carry_rotation`** applies one fixed rotation `exp(G)`, the same
  for every draw, to the GP coefficients with a new standard normal appended
  last. G = αD + βX is antisymmetric, so the prior is kept and the Jacobian
  is 1.
  - α and β come from how the basis interval moves and widens from one day
    to the next (`gp_shift_generator`).
  - `exp(G)` is applied without forming a matrix: a Taylor series whose
    products with D and X are two FFT convolutions each (`gp_shift`), so
    each draw costs O(M log M).
  - Every other block is copied by name. A new breakpoint step and a new
    `bp_sd` are drawn from their priors.
  - The kernel also returns the log prior density of the added coordinates.
- **`daily_carry_recentre`** shifts `log_R_mean` by the mean change of
  log R over the source's centring days. The emitted model centres log R on
  the observed days, so the centre moves with every new day. The host
  evaluates R on both days between the two kernels.

The proposal density of a carried draw is p0 = the source day's log density
at the source draw + the added coordinates' log prior. It is exact because
the Jacobian is 1. The day step is one day: a step of several days is the
same rotation, with the new normals appended in day order.

## Results

The capture and the native checks were run on 2026-12-09, at
ReactiveKernels `0131568fe`.

**Against Stan** (`london_days.R`, two of Stan's initial points per day):

| Days | Days passing | Worst spread of value − Stan's | Worst gradient gap to finite differences |
|---|---|---|---|
| 20–51 | 32 of 32 | 8.8e-9 | 4.1e-8 |
| 203–204 | 2 of 2 | 0 | 3.3e-7 |

- On days 20–51 one compiled library serves all 32 days.
- The value is Stan's up to one constant per day.
- The gradient is checked against five-point central differences of the
  compiled value.

**Natively** (`check_carry.jl`, London days 21–50; the shares use the
research's 2,400 stored draws per day):

| Check | Result | Required |
|---|---|---|
| `exp(G)` against the dense matrix exponential (M = 30, 201, 11) | at most 5.1e-15 | 1e-12 |
| Norm kept | at most 3.6e-15 | 1e-12 |
| Layout against the program's coordinate names | all 32 days | |
| log \|det J\| of the carry at three draws (day 21 → 22, dimension 43) | at most 4.3e-10 | about 0 |
| Leave-newest-out density − (full density − that count's log likelihood) | at most 5.8e-13 | 1e-9 |
| Median share, days 21–49 | 74.1% (lowest 51.5%) | within 2 points of 74.5% |
| Median share, days 21–50 | 74.0% (lowest 47.7%) | about 75% |
| Highest Pareto k | 0.28 | 0.7 |
| Time per day pair, natively | 1.5–7.8 s | |

**GP path.** The table gives the median relative change in the cumulated GP
path over the source's days, at α = 1 and a 20-day length scale, over 200
standard normal coefficient vectors:

| Day step | Rotated | Copied by name | Research (rotated / copied) |
|---|---|---|---|
| 49 → 50 | 0.0099% | 2.7% | 0.007% / 2.2% (day 50) |
| 203 → 204 | 0.0115% | 1.4% | 0.013% / 1.1% (day 204) |

**Compiled R package and WebAssembly parity** (RK 0.1.614 `22efaccbd`, commit
`21bd9293`):

| Target / check | Result |
|---|---|
| `vendor_daily.sh --verify` | `DAILY_VENDOR_VERIFY_PASS 5 files` |
| `src/rk_daily.cpp` `-std=c++17 -O2 -fPIC -Wall -pedantic -Werror` | 0 warnings on GCC 15.2, Clang 21, Clang 22 |
| `check_installed.R` (normal & isolated binary `371cceed…`) | `DAILY_CARRY_PACKAGE_PASS mean_log_R_diff 3.85e-17` |
| `check_installed_carry.R` (London days 20–51 layouts) | `LONDON_LAYOUT_PASS 32 days (20..51)` |
| `check_installed_carry.R` (London 21→22, 49→50 vs native) | `max_point_err = 3.50e-15`, `max_log_new_err = 0`, `max_p0_err = 0` |
| `test_daily_wasm.mjs` (Node wasm32, 5 London + widening cases) | `maxCarried = 3.50e-15`, `maxLogNew = 0`, `maxRecentered = 3.50e-15` |
| Vignette-built source archive (`R CMD build --no-manual`, 8 vignettes) | 3,984,532 B (3.98 MB, < 5 MB CRAN threshold; `Status: 5 NOTEs`, 8/8 `pkgdown`) |

## Running

Convert the research's draws first, since NPZ.jl cannot read their
compressed archives:

```sh
python3 -I convert_draws.py XB_DIR OUT_DIR 20 51
```

Then capture the days and check them against Stan:

```sh
Rscript inst/dev/rk/evidence/daily/london_days.R LIBRARY CASES.csv \
  REFERENCE_MODEL.rds 20 51 OUTPUT_DIR 2
```

`CASES.csv` is London's series from the research repository
(`uk-E12000007.csv`). `REFERENCE_MODEL.rds` is the compiled reference Stan
model.

Finally run the native checks. They need a Julia session with the package
environment, AbstractFFTs, NPZ and PSIS, and `LONDON_DRAWS` set to the
converted draws:

```julia
include("inst/dev/rk/evidence/daily/check_carry.jl")
check_carry("OUTPUT_DIR/london-days.jl", "check-carry.json", 21, 50)
```
