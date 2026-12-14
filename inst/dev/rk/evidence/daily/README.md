# The daily update: model side

These scripts check the model side of the daily update on London's series:
the density of the first t days from one compiled library, the carry of a
posterior draw from day t to day t + 1, and the density with the newest count
left out. The carry kernels are in
[`generated/daily.jl`](../../generated/daily.jl).

## The programs

- **One library for every day.** Every size the density depends on (days,
  basis functions, breakpoints, delays) is run-time data, so one compiled
  library serves every day. [`london_points.R`](london_points.R) captures
  EpiNow2's own Stan data for London's first t days through
  `estimate_infections()`, with the fitting call replaced, and records the
  package's own Stan model at them.
- **Leaving out the newest count.** This is the same program with the last
  entry dropped from `cases` and `case_times`. No entry of its own is needed.
- **Coordinates.** A draw is a point in the program's own coordinates. The
  three kernels take their layout from `coordinate_layout`, which gives the
  lengths of the twelve blocks named in `COORDINATE_BLOCKS`.
- **Shipped beside the model.** [`vendor_daily.sh`](../../package/vendor_daily.sh)
  and [`build_daily_wasm.sh`](../../browser/build_daily_wasm.sh) emit the same
  entries ([`daily_entries.jl`](../../package/daily_entries.jl)) for R and for
  the browser. `.rk_daily_carry()` in `R/rk.R` and `daily_carry.mjs` run the
  steps below.

## The carry

- **`daily_carry_rotation`** applies one fixed rotation `exp(G)`, the same
  for every draw, to the GP coefficients with a new standard normal appended
  last. `G = αD + βX` is antisymmetric, so the prior is kept and the Jacobian
  is 1.
  - α and β come from how the basis interval moves and widens from one day
    to the next (`gp_shift_generator`).
  - `exp(G)` is applied without forming a matrix: a Taylor series whose
    products with D and X are two FFT convolutions each (`gp_shift`), so
    each draw costs O(M log M).
  - Every other block is copied. A new weekly step, and the walk's scale when
    the first step appears, are drawn from their priors.
  - The kernel also returns the log prior density of the added coordinates.
- **`daily_carry_recentre`** shifts log R0 by the mean change of log R over
  the source's days. The model centres log R on the days seen, so a later day
  moves the centre. The host evaluates R on both days between the two
  kernels.

The proposal density of a carried draw is exact: the source day's log density
at the source draw, plus the added coordinates' log prior, minus the log
Jacobian of the shift. That Jacobian is 1 when R0's prior is on (0, Inf),
whose coordinate is log R0. With other bounds the kernel returns it, and a
draw whose shifted R0 leaves the bounds is refused.

A periodic GP and back-calculation (`estimate_r = 0`) have no carry.

## Results

Run on 14 December 2026 through the installed package, whose kernels
`inst/rk/provenance.json` and `inst/rk/daily_provenance.json` describe.

**Against Stan** (London, days 20 to 51, two points per day): one compiled
library passes all 32 days.

| Check | Largest | Required |
| --- | --- | --- |
| Spread of Stan's density minus the program's | 6.6e-9 | 1e-9 + 1e-12 × the density |
| Gradient against Stan's, scaled | 4.2e-9 | 2e-7 |
| Density without the newest count, against the full one minus its likelihood | 2.6e-11 | 1e-9 |

**The carry** (31 day pairs, the research's 2,400 stored draws per day):

| Check | Result | Required |
| --- | --- | --- |
| `exp(G)` against the dense matrix exponential | at most 1.3e-15 | 1e-12 |
| Log Jacobian against central differences | at most 1.4e-10 | 1e-6 |
| Mean of log R over the source's days kept | at most 3.3e-16 | 1e-12 |
| Median share of draws worth counting | 73.9% (lowest 47.7%) | research: 74.5% |
| Highest Pareto k | 0.19 | 0.7 |

The carried path of log R over the source's days changes by 0.03% to 0.74% of
its variation, less on later days.

**WebAssembly.** `test_daily_wasm.mjs` repeats seven carries recorded from the
installed package, among them a widening basis, a first weekly step and a
bounded R0 prior, and agrees within 3.9e-16.

## Running

Convert the research's draws first, since R cannot read their compressed
archives:

```sh
python3 -I convert_draws.py XB_DIR DRAWS_DIR 20 51
```

Then record the days, convert the points to the program's coordinates and
check them, with EpiNow2 installed and from the worktree root:

```sh
Rscript inst/dev/rk/evidence/daily/london_points.R CASES.csv 20 51 london.rds
Rscript inst/dev/rk/package/program_points.R london.rds london-program.rds
Rscript inst/dev/rk/evidence/daily/check_london.R london-program.rds \
  DRAWS_DIR check-london.json
```

`CASES.csv` is London's series from the research repository
(`uk-E12000007.csv`).
