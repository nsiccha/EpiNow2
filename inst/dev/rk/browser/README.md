# A browser page for the emitted EpiNow2 model and sampler

Development page for todos `0jmoxph` (initial page), `06a98n4` (evidence-ended
browser fit), and `0hkp8b5` (upstream-only glue cleanup). It is not a release:
making it public needs its own decision. Rebuilt and verified on gordito on
10 December 2026 using only upstream ReactiveKernels, ReactiveKernelsPPL,
ReactiveKernelMethods, and PreWarmupHMC outputs (zero local wasm/sampler glue).

**What it shows.** The data and settings of EpiNow2's documented
`estimate_infections` example (`example_confirmed[1:40]`, its generation
time, incubation period and reporting delay). On load, twelve parameter
vectors — EpiNow2's own unconstrained initial values — are evaluated in the
browser for log density, gradient, and trajectories (expected and reported
cases, infections, and $R_t$), compared against Stan at the same parameter
vectors.

Clicking **Fit in this browser** runs four coupled chains of PreWarmupHMC's
evidence-ended online sampler (`EffectChartFamily`) inside a single Web Worker
through ReactiveKernelMethods' `runResumable` driver — with no preset warm-up
length. Two progress bars track chart learning (ending on evidence when the
chart stops improving) and kept draws (ending when `min(ess_bulk, ess_tail) >= 400`
and `max(rhat) < 1.01`). The reader can stop and resume between calls. When the
fit finishes, the page switches to **Posterior fit** view: 50% and 90% credible
ribbons, the browser fit median, the dashed median of an 8,000-draw EpiNow2
Stan reference fit, and a diagnostics strip (`R-hat`, bulk/tail ESS,
divergences, retained draws, fit time, and max $R_t$ difference vs Stan). A
table view lists every value for either initial draws or the posterior fit.

## Files

- `prepare_inputs.R` takes the example through `estimate_infections` up to
  the point where fitting would start, captured as `builder_points.R` does.
  The loading of EpiNow2, the capture and the example's options are in
  `prepare_common.R`.
  - The package's `.rk_stan_data` (`R/rk.R`) maps the data list to the
    model's inputs, in the layout `../generated/primary.jl` reads.
  - The full upstream Stan model, compiled with `check_reference.R`'s
    recipe, turns 12 draws of EpiNow2's `init()` into unconstrained vectors.
    It also records Stan's `R`, `infections`, `reports` and `obs_reports` at
    those vectors.
  - It writes `inputs.json`, with the SHA-256 of `R/rk.R`, which decides its
    fields.
- `prepare_data.mjs`, `epinow2_prepare.wasm`, `epinow2_prepare.bindings.mjs`,
  `build_prepare_wasm.jl` and `test_prepare_data.mjs` assemble the `@rkppl`
  model's 75-field data record (`../generated/primary.jl`) and deterministic
  unconstrained starting draws directly in JavaScript (browser or Node, zero
  R/Stan runtime and zero duplicated special-function math in JS):
  - Fixed primary-censored lognormal/gamma/Weibull delay PMFs, truncated prior
    quantiles (`default_cdf_max` and `gp_ls_quantiles`), and Riutort-Mayol
    (2023) HSGP `(gp_M, gp_L)` settings execute EpiNow2's own `@kernel`s
    (`parametric_delay_pmf` in `../generated/primary.jl` and
    `truncated_prior_quantiles` / `gp_basis_settings` in
    `../generated/prepare_data.jl`) compiled to `epinow2_prepare.wasm` via
    `ReactiveKernels.cpp_entry` and `cpp_wasm_bindings`.
  - `csvToEpiNow2Obs(csvText)` implements the shared `epinow2_obs` observation
    contract across daily series, blank-day / multi-day SitRep gaps
    (`accumulate` mask and `accumulate_span`), and cumulative series with
    printed 24h counts (`harmonisation_breaks` preserving cumulative
    conservation without spiking recent $R_t$).
    It also reads spreadsheet exports in other locales, such as French Excel:
    the delimiter (`,`, `;` or tab) is sniffed from the header or taken from
    a `sep=` line, dates may be `DD/MM/YYYY` or `MM/DD/YYYY`, a `;`-separated
    file uses decimal commas, and French column names (`cas_confirmes`,
    `cumul_confirmes`, accents optional) are recognised. A day/month order
    that no date proves (every field at most 12) throws an error with
    `code === "ambiguous_date_order"` until the caller passes
    `{ dateOrder: "dmy" }` or `{ dateOrder: "mdy" }`. The returned
    `detected` field says how the file was read, for example
    "semicolon-separated, day/month/year dates, decimal comma".
  - `csvToLineList(csvText)` reads a line list for a censored-delay fit, one
    case per row, with the same CSV rules: a primary event date (such as
    symptom onset), a secondary event date (such as notification or a
    laboratory result), and optionally a zone, each event's window in days
    (default 1) and the observation date. Header aliases include epidist's
    (`pdate_lwr`, `sdate_lwr`, `obs_date`) and French names
    (`zone_de_sante`, `date_debut_symptomes`, `date_notification`). Every
    date column shares one day/month order. The observation date is
    epidist's `obs_date`, the first day the list does not cover; without that
    column it is the latest end of a secondary window, as in
    `as_epidist_linelist_data()`. Rows epidist's marginal model cannot use
    are returned in `refused` with a reason from `LINE_LIST_REFUSALS` rather
    than read: a missing or unreadable date, zone or window, a secondary
    event before its primary event, or a secondary window ending after the
    observation date.
  - `lineListToDelayRows(rows)` merges those cases into unique
    `(zone, delay, pwindow, swindow, obs_time)` rows with a count `n`,
    measured in days from the start of the primary window as epidist's
    `delay_lwr` and `relative_obs_time` are. These are the data of BRM's
    `weighted(double_interval_censored(dist; primary_event =
    Uniform(0, pwindow), upper = obs_time, interval = swindow), fweights(n))`.
  - `node inst/dev/rk/browser/test_line_list.mjs` checks the refusals, the
    merge, the default observation date, French-locale exports and the
    day/month order.
  - `prepareEpiNow2Data(...)`, `prepareInputs(...)` and `presetToOptions(...)`
    expose both the full option-builder surface and the `{ data, axis }`
    WebAssembly runner input record for parametric or pre-discretized delay
    presets. `presetToOptions(...)` places each preset PMF at the lags its
    `pmf_support` (`"lo..hi"`) states, or from lag 0 without one, and uses
    the preset's truncation unless `truncation_enabled` is `false`. As R's
    `gt_opts()` does, `gtOpts(...)` refuses a nonparametric generation time
    with mass at lag 0.
  - `build_prepare_wasm.sh ENV RK_DIR PLUGIN SYSROOT BOOST_INCLUDE WORK_DIR`
    rebuilds the module from the committed kernels:
    `build_prepare_wasm.jl` emits the C++ entries and their bindings, and
    ReactiveKernels' exporter (`benchmark/cpp_export/export.py --target
    wasm32-wasip1 --link`) compiles and links them. The script writes
    `epinow2_prepare.build.json`, which records the SHA-256 of the module, the
    bindings, the emitted C++ and the kernel sources, plus the RK version and
    commit and the Enzyme plugin. `../evidence/rkppl/setup.sh` resolves `ENV`.
    The entries have no gradient, so the exporter's Enzyme pass changes nothing
    in them, but the exporter still needs the plugin.
  - `meta.coordinates` names the model's unconstrained coordinates as
    ReactiveKernelsPPL lays out `epinow2`, and `createInitialUnconstrainedDraw`
    returns its values in the same order. The blocks come in this order:
    `day_of_week_simplex`, `params.params`, `eta`, `R_mean`,
    `initial_infections`, `bp_sd`, `bp_effects`, `delays.delay_params`,
    `delays.delay_np_est_raw`. A coordinate is `<block>.<k>`, such as
    `params.params.2`. The estimated parameters and the delays are declared in
    submodels, so their names carry the call's path.
  - `prepare_coordinates.R EPINOW2_SOURCE CASES_JL` writes the model's data
    for two cases as Julia literals, typed by
    `../evidence/secondary/julia_literals.R`. The cases are the example and a
    variant in which every parameter block has coordinates: a weekly random
    walk, and an estimated nonparametric reporting delay. Then
    `julia --project=ENV coordinate_names.jl CASES_JL results/coordinates.json`
    builds `epinow2` at each case's data and writes the model's
    `coordinate_names`. It also records the RK version and the SHA-256 of
    `primary.jl` and `prepare_coordinates.R`. `../evidence/rkppl/setup.sh`
    resolves `ENV`. Neither step compiles a Stan model.
  - `prepare_accumulated.R EPINOW2_SOURCE OUTPUT_JSON` writes
    `results/inputs_accumulated.json`. It drops dates from the example, so
    that the next report covers 2, 3 or 7 days. It then restores the dropped
    dates with `fill_missing(missing_dates = "accumulate")` and records
    upstream's Stan data for them. It runs on the current tree.
  - `node inst/dev/rk/browser/test_prepare_data.mjs` first checks that
    `epinow2_prepare.wasm` and its bindings are those `epinow2_prepare.build.json`
    describes, and that the kernel sources have not changed since the build:
    after a kernel change it fails until the module is rebuilt. Likewise, after
    a change to `R/rk.R` it fails until `prepare_inputs.R` writes
    `results/inputs.json` again. It then checks:
    - the same data fields as `results/inputs.json`, so a field the model
      gains in `R/rk.R` fails here until `prepare_data.mjs` supplies it;
    - parity with `results/inputs.json`: `< 1e-11` on the scalars, `< 1e-13` on
      the discretized delay PMFs, the estimated parameters' ids, bounds and
      priors as `.rk_stan_data` lays them out, and the same 60-coordinate
      unconstrained dimension;
    - `meta.coordinates` against `results/coordinates.json`, name for name and
      in order, for both cases. After a change to `primary.jl` or
      `prepare_coordinates.R` it fails until the two scripts write the file
      again;
    - exact parity with `results/inputs_accumulated.json` in `cases`,
      `case_times`, `accumulate`, `any_accumulate` and `day_of_week`, both
      from the filled rows and from a SitRep CSV that leaves the covered days
      out;
    - the cumulative and gap conservation of `epinow2_obs`;
    - the formatting of `prepareInputs`.
- `daily_carry.mjs`, `epinow2_daily.wasm`, `epinow2_daily.bindings.mjs`,
  `build_daily_wasm.{jl,sh}`, `daily_cases.R` and `test_daily_wasm.mjs` carry
  yesterday's draws into today's model ([its notes](
  ../evidence/daily/README.md)). Their draws are points of the `@brm`
  declaration's program, not of the `@rkppl` one the fit below still runs.
  - `build_daily_wasm.sh ENV RK_DIR PLUGIN WASI_SDK BOOST_INCLUDE WORK_DIR`
    emits the same entries as the R package
    (`../package/daily_entries.jl`) and records their sources in
    `epinow2_daily.build.json`.
  - `Rscript daily_cases.R results/daily_cases.json` records carries from the
    installed package, and `node test_daily_wasm.mjs` repeats them in
    WebAssembly.
- `emit_fit_wasm.jl` and `build_fit_wasm.sh` emit and compile one
  self-contained wasm32 module (`epinow2.wasm`, 0 imports) directly from
  `../generated/primary.jl` using only upstream tools:
  - `ReactiveKernels.cpp_entry` emits the model data derivation
    (`epinow2_data`), static-Enzyme value-and-gradient (`epinow2_vg`), and
    trajectories (`epinow2_trajectories`);
  - `PreWarmupHMC.online_rkppl_model` + `PreWarmupHMC.online_entries` +
    `ReactiveKernelMethods.wasm_sources` emit the evidence-ended 4-chain
    online sampler (`online_inputs`, `online_start`, `carried_start`,
    `online_step`, `rounds_per_batch = 64`), together with upstream
    `resumable_driver.mjs`, `layout.mjs`, `inputs.mjs`, and `meta.mjs`;
  - `ReactiveKernels.cpp_wasm_bindings` generates `bindings.c` and
    `bindings.mjs` (replacing the deleted local `model.mjs` and
    `make_harness.py`);
  - ReactiveKernels' `benchmark/cpp_export/export.py --target wasm32-wasip1`
    with static `LLVMEnzyme-21.so` and Boost.Math headers (replacing the
    deleted local `build_w32.sh` and `digamma.c`) compiles and links the
    module and records exact versions, SHAs, compile times, and C++ line
    counts in `build.json`.
- `build_page.sh MODULE_DIR INPUTS_JSON SITE_DIR [STAN_REF_JSON]` assembles
  the static site directly from `build_fit_wasm.sh`'s output directory
  (`epinow2.wasm`, upstream `bindings.mjs`, `resumable_driver.mjs`,
  `layout.mjs`, `inputs.mjs`, `meta.mjs`, and `build.json`), copies
  `inputs.json` and the optional `stan_ref.json` reference fit, and writes
  `model.json` with verified SHA-256 provenance.
- `index.html` and `page.mjs` are the page. They import ReactiveKernels'
  generated `./bindings.mjs` directly (no local wrapper) and show initial draws
  on load or the fitted posterior with 50%/90% credible intervals and Stan
  reference median. The palette was validated with the dataviz validator: light
  and dark pass, and the orange is below 3:1 on white, so it has a direct label
  and the table view. `?report=<tag>` posts a summary for the automated check;
  `?report=<tag>&autofit=1` also runs the full browser fit to completion.
- `fit_worker.mjs` is the single Web Worker behind **Fit in this browser**. It
  writes no sampler code: it imports upstream `./bindings.mjs`,
  `./resumable_driver.mjs` (`runResumable`), `./layout.mjs` (`unpackLayout`),
  `./inputs.mjs`, and `./meta.mjs`, relays chart-learning and sampling progress
  between calls, supports stop and resume, and unpacks retained draws to
  posterior trajectories when evidence ends the fit. On every load the page
  asks the worker to verify all twelve draws against the main thread's values
  and gradient bits and to run a fixed-state `online_start` + `online_step`
  call 1 parity check (`workerCheck`).
- `run_page_check.sh SITE_DIR OUT_DIR` opens the page with
  `?report=<browser>&autofit=1` in Chrome for Testing 158 (headless shell),
  Firefox 161 (headless) and WebKitGTK 2.52.6 MiniBrowser under Xvfb, using
  `../evidence/wasm/serve.py`.

The current module was built with ReactiveKernels `0.1.616` (`14e3f37e6`),
ReactiveKernelsPPL `0.1.394`, ReactiveKernelMethods `0.1.55` (`db7ae1b`),
PreWarmupHMC `0.1.6` (`fa37d01`), static `LLVMEnzyme-21.so` (`9423ee9f`,
SHA-256 `9f20d0a8…`), Boost.Math headers, Ubuntu clang 21.1.8, and
`wasi-sysroot-34.0`. `epinow2.wasm` is 2,131,618 bytes (2,082 KB; 635 KB
`gzip -9`, SHA-256 `25e9dddf…`), with 0 WebAssembly imports. Emitted C++ sizes
against 1,199 lines in `../generated/primary.jl`: `epinow2_data` 2,374 lines,
`epinow2_vg` 10,092, `epinow2_trajectories` 6,479, `online_inputs` 1,885,
`online_start` 11,882, `carried_start` 14,378, `online_step` 39,007. Durable
build outputs, static site, check logs and screenshots are in
`~/scratch/kb-agent-artifacts/EpiNow2-rk/browser-fit/`.

## Results (`results/`)

**Initial-draw agreement with Stan and native Enzyme** (`browsers.txt`). All
12 draws evaluate in Chrome, Firefox, WebKit, and Node 26 with bit-identical
values and gradient bits (`sha256` `770c8b11…`). Trajectories agree with
Stan's at the same parameter vectors to at most `1.72e-13` scaled
(`|x - y| / (1 + |y|)`), and values/gradients agree with native Julia Enzyme
within `3.21e-14` / `7.62e-12`.

**Fixed-step parity and stop/resume** (`browsers.txt`). From the first four
initial draws, `online_start` + `online_step` call 1 reaches `phase = 1` with
`startLpErr = 3.21e-14`, `step1LpErr = 1.94e-14`, and `step1XErr = 5.63e-15`
against native Julia PreWarmupHMC. Its `xBits` and `lpBits` are bit-for-bit
identical across Node 26, Chrome, Firefox, and WebKit. Stopping after 5 calls
and resuming for 3 calls is bit-identical to 8 uninterrupted calls;
`carried_start` from finished outputs starts in `phase = 2`.

**Full evidence-ended 4-chain browser fit** (`browsers.txt`). Running
`runResumable` to convergence (`ess = 400`, `rhat = 1.01`, `look = 50`, no
preset warm-up length) finishes identically across Node 26 (30.6 s), Chrome
(36.3 s), Firefox (41.4 s), and WebKit (92.9 s):
- 449 calls, 4/4 chains counted, `cut = 786`, **3,144 retained draws**,
  **0 divergences (0.00%)**, `ess_bulk = 514.98`, `ess_tail = 755.37`,
  `max_rhat = 1.0099`.
- Against an 8,000-draw EpiNow2 `estimate_infections` Stan reference fit
  (`stan_ref.json`, 4 chains × 2,000 kept, 1,000 warm-up, `adapt_delta = 0.95`,
  0 divergences, `max_rhat = 1.0003`, `min_neff = 6264.6`, 124.2 s): max
  quantile difference as a fraction of Stan's 95% credible width is **2.69%**
  for `R` (max median diff `0.049 SD`), **3.85%** for `infections` (`0.044 SD`),
  and **4.17%** for `reports` / `obs_reports` (`0.069 SD`).
- Native Julia PreWarmupHMC (`rounds_per_batch = 16`, 3,160 retained draws,
  1 divergence = 0.03%, `ess_bulk = 486.2`, `ess_tail = 599.4`, `rhat = 1.0097`)
  agrees with Stan to `<= 3.25%` (`R`) and `<= 6.17%` (`infections`).

**Screenshots** (Chrome for Testing, CDP driver of the `screenshot-app` skill):
- `fit-light-1400.png` and `fit-dark-980.png` are kept in `results/`;
- all eight captures — initial render and post-click fitted view at 1400 px
  and 980 px in both light and dark themes — are in
  `~/scratch/kb-agent-artifacts/EpiNow2-rk/browser-fit/shots/`. At both widths
  and themes the page fits without horizontal overflow (`overflowX: false`),
  theme controls match the requested theme, and clicking **Fit in this browser**
  runs the real 4-chain fit to `3,144` draws (`max R-hat 1.0099`, `2.69%` max
  $R_t$ diff vs Stan).

`sha256.txt` records the digests of `epinow2.wasm`, `results/inputs.json`, and
`stan_ref.json`. The `inputs.json` and `coordinates.json` kept in `results/`
match the current `R/rk.R` and `../generated/primary.jl` (with
`epinow2_prepare.wasm` rebuilt at RK `0.1.616`), so the page and prep tests
run without R or Stan.

## Not yet

- **Publication.** The page and its single-module upstream fit remain private:
  making the page public needs a separate decision.
