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

Run on 18 December 2026 through the installed package, whose kernels
`inst/rk/provenance.json` and `inst/rk/daily_provenance.json` describe.

**The configuration** is the research's London fits': `rt_opts(rw = 7)`,
EpiNow2's default GP, the example generation time, incubation period and
reporting delay, and reporting scale `Normal(0.4, 0.1)`. With the default,
`gp_basis_settings()` takes the number of basis functions from the
length-scale prior: 45 functions on an interval of fixed half-width
(152.75 days) up to day 256, after which the interval widens by 0.6 days a
day and a function is added every 5 to 6 days (46 from day 259).

**Against Stan** (London, days 20 to 51, 60 to 61, 204 to 205 and 256 to 260,
two points per day): one compiled library passes all 41 days.

| Check | Largest | Required |
| --- | --- | --- |
| Spread of Stan's density minus the program's | 2.9e-7 (day 258; every day within 4% of its bound) | 1e-9 + 1e-12 × the density |
| Gradient against Stan's, scaled | 1.1e-7 | 2e-7 |
| Density without the newest count, against the full one minus its likelihood | 4.1e-10 | 1e-9 |

**The carry** (37 day pairs; the pairs from day 256 include a widening
interval and, at 258 to 259, an added function):

| Check | Result | Required |
| --- | --- | --- |
| `exp(G)` against the dense matrix exponential | at most 8.9e-16 | 1e-12 |
| Log Jacobian against central differences | at most 1.2e-10 | 1e-6 |
| Mean of log R over the source's days kept | at most 4.4e-16 | 1e-12 |

The carried path of log R over the source's days changes by 0.005% to 0.19%
of its variation. Where a function is added it changes by 0.07% at the
258-day fit's draws, and by 0.40% at Stan's starting points.

**Draws worth counting.** No London fit exists for every day under the
default. The research's comparison fits at days 30, 60 and 204 do, each with
the default and with one function per day (`gp_opts(basis_prop = 1)`). A fit
of the first 258 days on the default basis, made with the same comparison
fit script, covers the pair at which the default adds a function. The check
uses 2,400 of each fit's draws. Their R matches Stan's within 4.3e-15 once
converted. The one-function-per-day column adds
`gp = gp_opts(basis_prop = 1)` to the options in `london_points.R`.

| Pair | Default basis: share | Pareto k | One function per day: share | Pareto k |
| --- | --- | --- | --- | --- |
| 30 to 31 | 79.4% | 0.04 | 79.7% | -0.04 |
| 60 to 61 | 71.6% | -0.21 | 72.3% | -0.12 |
| 204 to 205 | 23.8% | -0.30 | 25.6% | -0.30 |
| 258 to 259, a function added | 68.7% (all draws: 74.0%) | 0.66 (0.60) | not fitted | |

The two settings agree within two percentage points, so the default basis
does not lower the share. The low share at 204 to 205 comes from that day,
under both settings. Up to day 205 the Pareto k stays far below 0.7.

At 258 to 259 the share is in the range of the earlier days, but the Pareto
k, 0.60 and 0.66, is close to the limit. The 258-day fit stopped at its
40-minute time limit with a worst R-hat of 1.097: one of its 16 chains spent
its first half at a GP magnitude near zero, then joined the others. Without
that chain the worst rank-normalised R-hat is 1.003, and on every chain's
second half 1.006. The first share uses the other 15 chains and that chain's
second half; the second, in brackets, uses every draw.

**Earlier result, one function per day.** On 14 December, with
`gp_opts(basis_prop = 1)` and the research's stored draws for every day from
20 to 51, the median share over 31 pairs was 73.9% (lowest 47.7%; research:
74.5%) and the highest Pareto k 0.19. The scripts at `de44b0ce` read those
draws.

**WebAssembly.** `test_daily_wasm.mjs` repeats seven carries recorded from the
installed package, among them a widening basis, a first weekly step and a
bounded R0 prior, and agrees within 3.9e-16.

## Running

The research's draws are in Stan's unconstrained coordinates with the six
day-of-week coordinates first, the order of the program that sampled them.
Convert them first, since R cannot read their compressed archives;
`convert_draws.py` also moves the day-of-week block last:

```sh
python3 -I convert_draws.py DRAWS_DIR 2400 6 30=30_default_s1.npz \
  60=60_default_s1.npz 204=204_default_s1.npz
```

Then record the days, convert the points to the program's coordinates and
check them, with EpiNow2 installed and from the worktree root.
`check_london.R` converts the draws to the program's coordinates with
[`package/stan_coordinates.R`](../../package/stan_coordinates.R), which
`program_points.R` uses too:

```sh
Rscript inst/dev/rk/evidence/daily/london_points.R CASES.csv \
  20-51,60-61,204-205,256-260 london.rds
Rscript inst/dev/rk/package/program_points.R london.rds london-program.rds
Rscript inst/dev/rk/evidence/daily/check_london.R london-program.rds \
  DRAWS_DIR check-london.json
```

`CASES.csv` is London's series from the research repository
(`uk-E12000007.csv`).
