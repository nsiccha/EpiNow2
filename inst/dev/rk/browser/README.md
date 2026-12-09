# A browser page for the emitted EpiNow2 model

Development page for todo `0jmoxph` (decision `11ktae0`: the inputs are
prepared once in R; no sampler yet). It is not a release: making it public
needs its own decision. Built and checked on gordito on 5 December 2026. No
fit or chain ran.

**What it shows.** The data and settings of EpiNow2's documented
`estimate_infections` example (`example_confirmed[1:40]`, its generation
time, incubation period and reporting delay). Twelve parameter vectors are
EpiNow2's own initial values, the random starting points a fit would begin
from. For each, the page evaluates in the browser:
- the log density and its gradient;
- the trajectories, plotted as small multiples: expected and reported cases,
  infections, and Rt.

The selected draw is drawn in blue, the other draws in grey, and the reported
counts as orange dots. A table view lists every value. The page also shows:
- the largest difference from Stan's own trajectories at the same values;
- the gradient time in the browser that runs it.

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
- `build_page.sh STAGED_DIR WASM_MODULE INPUTS_JSON SITE_DIR` assembles the
  static site. It writes `model.json`, which holds the input schema and the
  trajectory ports in the ABI order, and is checked against the staged
  `schema.json`. `model.json` also carries the `build.json` that
  `build_w32.sh` writes beside the module: the model commit, the RK version
  and commit, the Enzyme plugin's SHA-256, and how `realloc` is linked. Its
  module hash must match. The page's About section shows these facts, and
  says so if a measurement shim was used.
- `model.mjs` serialises each draw in `make_harness.py`'s `points.bin` layout
  and calls the harness's exports (`run_point`, `run_trajectory`,
  `repeat_gradient`). The module computes the basis and count normaliser
  itself.
- `index.html` and `page.mjs` are the page. The palette was validated with the
  dataviz validator: light and dark pass, and the orange is below 3:1 on
  white, so it has a direct label and the table view. `?report=<tag>` posts a
  summary for the automated check.
- `fit_worker.mjs` is the Web Worker behind the "Fit in this browser"
  control, one per chain. It writes no sampler code: it loads the sampler
  module and the JavaScript driver that ReactiveKernelMethods will ship
  (named in `model.json`'s `fit`), relays each segment's progress and draws
  to the page, and stops between segments. The control is switched off until
  that sampler exists. On every load the page asks the worker to evaluate the
  twelve draws and checks that it returns the same status, value and
  gradient bits as the page's own evaluation; the summary's `workerCheck`
  records it.
- `run_page_check.sh SITE_DIR OUT_DIR` opens the page in Chrome for Testing
  158 (headless shell), Firefox 161 (headless) and the WebKitGTK 2.52.6
  MiniBrowser under Xvfb. It uses `../evidence/wasm/serve.py` and launches
  the browsers as `run_browsers.sh` does.

The module is the wasm32 build of the RK 0.1.541 staging
(`../evidence/rk0541-shared-slot/`), made by `../evidence/wasm/build_w32.sh`
with Enzyme `bd648461`. That commit is Enzyme's landed `realloc` fix, so no
shim is used. The module is `epinow2.wasm`, SHA-256 `ef5a46d6…`, 546 KB
(158 KB gzip -9). A durable copy is
`~/scratch/kb-agent-artifacts/EpiNow2-rk/wasm-check/round2-20261205/epinow2-w32cpp541-enzyme-bd648461.wasm`.

The page was first built on the RK 0.1.539 module with Enzyme `d446e665` and
the measurement shim (`c60ac900…`, `epinow2-w32cpp539.wasm` in the same
folder). The current module gives the same values and gradient bits in every
browser. Its density, gradient and trajectory outputs at the 354 developer
points are byte-identical to that module's.

## Results (`results/`)

**Agreement with Stan** (`browsers.txt`). All 12 draws evaluate. Their
trajectories agree with Stan's to at most 1.6e-13 scaled
(`|x − y| / (1 + |y|)`), the same in every browser. `check_installed.R`
accepts 1e-10.

**Browsers.** Chrome, Firefox and WebKit give the same 12 log densities and
gradient bits, and Node gives the same values and gradient bits. Warm
gradient time at draw 1 (47 days, 60 parameters) was 57–295 µs, depending on
browser and run. That spread reflects the host load on gordito (15–22 on 16
cores) as much as the engines, so the figures are not a benchmark.

**Screenshots** (Chrome for Testing, CDP driver of the screenshot-app skill):
- light 1400 px (current module, with the switched-off fit control and the
  About section) and dark 980 px (the interaction, captured on the earlier
  module) are kept here;
- all the captures are in the durable folder
  `~/scratch/kb-agent-artifacts/EpiNow2-rk/browser-page-20261205/`:
  - `shots/` has eight from the earlier module: light and dark at 1400 and
    980 px, before and after the interaction. The interaction selects draw 3,
    moves the crosshair to 19 March, which shows the tooltip, and opens the
    table, which has 61 rows.
  - `shots541/` has eight from the current module: the same widths and
    themes, with the About section scrolled into view.
  - `shots-worker/` has four with the fit worker: light and dark at 1400
    and 980 px, after clicking the switched-off control, which stays
    disabled and starts nothing. `check-worker/` and `site-worker/` hold the
    three browsers' summaries and the site they checked.

**Fit worker** (`browsers.txt`, last line). In every browser the worker
evaluated the twelve draws with the page's own values and gradient bits.

At both widths the page fits the window, and the theme controls agreed with
the requested theme.

`sha256.txt` and `prepare.log` record the `inputs.json` of this page run
(SHA-256 `bb30cb38…`) and its preparation: one compute token, 134 s, 5.7 GiB
at its peak, during the Stan compile. The `inputs.json` kept here, so that the
page can be assembled without R or Stan, is `prepare_inputs.R`'s output on
the current tree: the same draws, in the model's coordinate order, with the
75 fields the current `R/rk.R` writes.

## Not yet

- **A fit in the page.** It runs our own sampler, emitted from
  ReactiveKernelMethods: the resumable segment of transitions with warm-up
  (`ReactiveKernelMethods:c-sampler`, todo `04cd14b`) and a way for it to
  call this model's Enzyme gradient (decision `02p810r`, open with the
  user). Under decision `1ioi6xj` it runs at EpiNow2's defaults (4 chains of
  500 warm-up and 500 kept transitions, tree depth at most 12) on the
  reader's CPU, and its draws are compared with the same sampler run
  natively and with EpiNow2's own Stan fit of the example.
- **Publication.** Enzyme's fix has landed, so no workaround is left in the
  build. Making the page public needs a separate decision.
