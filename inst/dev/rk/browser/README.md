# A browser page for the emitted EpiNow2 model

Development page for todo `0jmoxph` (decision `11ktae0`: the inputs are
prepared once in R; no sampler yet). Not a release: the wasm32 module still
needs the measurement shim for Enzyme's `realloc(ptr, i64)` declaration (snag
`static-enzyme-de-f52ae73a`, see `../evidence/wasm/README.md`). Built and
checked on gordito on 5 December 2026. No fit or chain ran.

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
  - `.rk_stan_data` maps the data list to the model's inputs.
  - The full upstream Stan model, compiled with `check_reference.R`'s
    recipe, turns 12 draws of EpiNow2's `init()` into unconstrained vectors.
    It also records Stan's `R`, `infections`, `reports` and `obs_reports` at
    those vectors.
  - It writes `inputs.json`.
- `build_page.sh STAGED_DIR WASM_MODULE INPUTS_JSON SITE_DIR` assembles the
  static site. It writes `model.json`, which holds the input schema and the
  trajectory ports in the ABI order, and is checked against the staged
  `schema.json`.
- `model.mjs` serialises each draw in `make_harness.py`'s `points.bin` layout
  and calls the harness's exports (`run_point`, `run_trajectory`,
  `repeat_gradient`). The module computes the basis and count normaliser
  itself.
- `index.html` and `page.mjs` are the page. The palette was validated with the
  dataviz validator: light and dark pass, and the orange is below 3:1 on
  white, so it has a direct label and the table view. `?report=<tag>` posts a
  summary for the automated check.
- `run_page_check.sh SITE_DIR OUT_DIR` opens the page in Chrome for Testing
  158 (headless shell), Firefox 161 (headless) and the WebKitGTK 2.52.6
  MiniBrowser under Xvfb. It uses `../evidence/wasm/serve.py` and launches
  the browsers as `run_browsers.sh` does.

The module is the wasm32 build of the RK 0.1.539 staging
(`../rk0539-long-double/`), made by `../evidence/wasm/build_w32.sh`:
`epinow2.wasm`, SHA-256 `c60ac900…`, 547 KB. A durable copy is
`~/scratch/kb-agent-artifacts/EpiNow2-rk/wasm-check/round2-20261205/epinow2-w32cpp539.wasm`.

## Results (`results/`)

**Agreement with Stan** (`browsers.txt`). All 12 draws evaluate. Their
trajectories agree with Stan's to at most 1.6e-13 scaled
(`|x − y| / (1 + |y|)`), the same in every browser. `check_installed.R`
accepts 1e-10.

**Browsers.** Chrome, Firefox and WebKit give the same 12 log densities and
gradient bits, and Node gives the same values and gradient bits. Warm gradient time at draw 1 (47
days, 60 parameters) is 74–140 µs, depending on browser and run. That spread
reflects the host load on gordito (load ~15 on 16 cores) as much as the
engines, so the figures are not a benchmark.

**Screenshots** (Chrome for Testing, CDP driver of the screenshot-app skill):
- light 1400 px and dark 980 px are kept here;
- all eight captures (light and dark at 1400 and 980 px, before and after the
  interaction) are in the durable folder. The interaction selects draw 3,
  moves the crosshair to 19 March, which shows the tooltip, and opens the
  table, which has 61 rows.

At both widths the page fits the window, and the theme controls agreed with
the requested theme.

`inputs.json` (SHA-256 `bb30cb38…`) is kept so that the page can be assembled
without R or Stan. `prepare.log` is its preparation run: one compute token,
134 s, 5.7 GiB at its peak, during the Stan compile.

## Not yet

- **A fit in the page.** It needs RKM's portable C initialisation and
  warm-up (`ReactiveKernelMethods:c-sampler`, waiting on PreWarmupHMC). It
  also needs an explicit lifting of the no-fits rule for runs in the
  browser. Decision `11ktae0` was answered "no preference", which does not
  lift a stated rule.
- **Publication.** It needs the Enzyme fix, or a decision, and a separate
  decision to make the page public.
