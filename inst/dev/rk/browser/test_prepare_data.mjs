// Node parity & contract verification for `inst/dev/rk/browser/prepare_data.mjs`
// (backed by `epinow2_prepare.wasm` compiled from `prepare_data.jl` + `primary.jl`):
// 1. Exact numerical parity (<1e-11 .. <1e-13) against upstream R `prepare_inputs.R`
//    (`results/inputs.json`, 60-dim coordinate layout).
// 2. Shared `csvToEpiNow2Obs` contract verification across daily, blank-day gap,
//    multi-day SitRep gap, cumulative + printed-24h harmonisation backlog, and
//    cumulative downward-correction CSVs (including conservation identity).
// 3. `prepareInputs(...)` runner-contract verification (`{ data, axis }`).

import assert from "node:assert/strict";
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

import {
  Fixed,
  Gamma,
  LogNormal,
  Normal,
  convolveSpecs,
  csvToEpiNow2Obs,
  delayOpts,
  forecastOpts,
  gpOpts,
  gtOpts,
  loadPrepareWasm,
  obsOpts,
  parseCaseSeriesCsv,
  prepareEpiNow2Data,
  prepareInputs,
  presetToOptions,
  rtOpts,
  truncOpts,
} from "./prepare_data.mjs";

const here = path.dirname(fileURLToPath(import.meta.url));
await loadPrepareWasm();

const ref = JSON.parse(fs.readFileSync(path.join(here, "results", "inputs.json"), "utf8"));

const startMs = Date.parse(`${ref.first_date}T00:00:00Z`);
const example40 = ref.inputs.cases.map((confirm, idx) => ({
  date: new Date(startMs + idx * 86400000).toISOString().slice(0, 10),
  confirm,
}));

const generationTime = gtOpts(
  Gamma({
    shape: Normal({ mean: 1.3, sd: 0.3 }),
    rate: Normal({ mean: 0.37, sd: 0.09 }),
    max: 14,
  }),
);
const incubationPeriod = LogNormal({
  meanlog: Normal({ mean: 1.6, sd: 0.06 }),
  sdlog: Normal({ mean: 0.4, sd: 0.07 }),
  max: 14,
});
const reportingDelay = LogNormal({ mean: 2, sd: 1, max: 10 });

const built = prepareEpiNow2Data({
  data: example40,
  generationTime,
  delays: delayOpts(convolveSpecs(incubationPeriod, reportingDelay)),
  truncation: truncOpts(Fixed(0)),
  rt: rtOpts({ prior: LogNormal({ mean: 2, sd: 0.1 }) }),
  gp: gpOpts(),
  obs: obsOpts(),
  forecast: forecastOpts({ horizon: 7 }),
});

function assertClose(actual, expected, tol, label) {
  if (Array.isArray(expected)) {
    assert.equal(actual.length, expected.length, `${label} length`);
    for (let i = 0; i < expected.length; i++) {
      const e = expected[i] === "Inf" ? Infinity : expected[i] === "-Inf" ? -Infinity : expected[i];
      if (!Number.isFinite(e)) {
        assert.equal(actual[i], e, `${label}[${i}]`);
      } else {
        assert.ok(
          Math.abs(actual[i] - e) <= tol,
          `${label}[${i}]: got ${actual[i]}, expected ${e} (diff ${Math.abs(actual[i] - e)})`,
        );
      }
    }
  } else {
    const e = expected === "Inf" ? Infinity : expected === "-Inf" ? -Infinity : expected;
    if (typeof e === "boolean" || !Number.isFinite(e)) {
      assert.equal(actual, e, label);
    } else {
      assert.ok(
        Math.abs(actual - e) <= tol,
        `${label}: got ${actual}, expected ${e} (diff ${Math.abs(actual - e)})`,
      );
    }
  }
}

// 1. Exact parity with upstream R prepare_inputs.R via compiled epinow2_prepare.wasm
assert.equal(built.inputs.seeding_time, ref.inputs.seeding_time, "seeding_time");
assert.equal(built.inputs.n_time, ref.inputs.n_time, "n_time");
assert.equal(built.inputs.n_centre, ref.inputs.n_centre, "n_centre");
assert.equal(built.inputs.gp_M, ref.inputs.gp_M, "gp_M");
assertClose(built.inputs.gp_L, ref.inputs.gp_L, 1e-11, "gp_L");
assert.deepEqual(built.inputs.cases, ref.inputs.cases, "cases");
assert.deepEqual(built.inputs.case_times, ref.inputs.case_times, "case_times");
assert.deepEqual(built.inputs.day_of_week, ref.inputs.day_of_week, "day_of_week");
assert.deepEqual(built.inputs.breakpoints, ref.inputs.breakpoints, "breakpoints");
assert.deepEqual(built.inputs.delay_np_pmf_groups, ref.inputs.delay_np_pmf_groups, "delay_np_pmf_groups");
assert.deepEqual(built.inputs.delay_types_groups, ref.inputs.delay_types_groups, "delay_types_groups");
assert.deepEqual(built.inputs.delay_types_id, ref.inputs.delay_types_id, "delay_types_id");
assert.deepEqual(built.inputs.delay_types_p, ref.inputs.delay_types_p, "delay_types_p");
assert.deepEqual(built.inputs.delay_max, ref.inputs.delay_max, "delay_max");
assert.deepEqual(built.inputs.delay_dist, ref.inputs.delay_dist, "delay_dist");
assert.deepEqual(built.inputs.delay_params_groups, ref.inputs.delay_params_groups, "delay_params_groups");
assert.deepEqual(built.inputs.delay_weight, ref.inputs.delay_weight, "delay_weight");
assertClose(built.inputs.delay_np_pmf, ref.inputs.delay_np_pmf, 1e-13, "delay_np_pmf");
assertClose(built.inputs.delay_params_mean, ref.inputs.delay_params_mean, 1e-14, "delay_params_mean");
assertClose(built.inputs.delay_params_sd, ref.inputs.delay_params_sd, 1e-14, "delay_params_sd");
assertClose(built.inputs.rt_meanlog, ref.inputs.rt_meanlog, 1e-11, "rt_meanlog");
assertClose(built.inputs.rt_sdlog, ref.inputs.rt_sdlog, 1e-11, "rt_sdlog");

assert.equal(built.inputs.param_id_alpha, 1);
assert.equal(built.inputs.param_id_rho, 2);
assert.equal(built.inputs.param_id_dispersion, 3);
assert.equal(built.inputs.param_id_fraction, 0);
assert.equal(built.inputs.param_id_pop, 0);
assert.deepEqual(built.inputs.prior_dist, [2, 0, 2]);
assertClose(
  built.inputs.prior_dist_params,
  [0, 0.01, ref.inputs.rho_prior_meanlog, ref.inputs.rho_prior_sdlog, 0, 0.25],
  1e-12,
  "prior_dist_params",
);

assert.equal(built.meta.dimension, ref.draws[0].q.length, "unconstrained dimension");
const q0 = built.createInitialUnconstrainedDraw(42);
assert.equal(q0.length, ref.draws[0].q.length);
assert.ok(q0.every(Number.isFinite), "all initial unconstrained coordinates finite");

// 2. Shared `csvToEpiNow2Obs` contract checks
function checkObsContract(ob, label) {
  assert.equal(ob.case_times.length, ob.cases.length, `${label}: case_times vs cases`);
  assert.equal(ob.accumulate_span.length, ob.cases.length, `${label}: accumulate_span length`);
  assert.equal(ob.accumulate.length, ob.t_length, `${label}: accumulate length`);
  assert.equal(ob.dates.length, ob.t_length, `${label}: dates length`);
  assert.equal(
    ob.accumulate_span.reduce((a, b) => a + b, 0),
    ob.t_length,
    `${label}: sum(accumulate_span) === t_length`,
  );
  assert.ok(
    ob.case_times.every((t) => ob.accumulate[t - 1] === 0),
    `${label}: report days have accumulate === 0`,
  );
  assert.equal(
    ob.accumulate.filter((a) => a === 0).length,
    ob.cases.length,
    `${label}: number of accumulate===0 equals cases.length`,
  );
}

// 2a. Irregular multi-day SitRep daily-count CSV
const sitrepCsv = [
  "date,cases",
  "2026-11-28,12",
  "2026-11-30,25",
  "2026-12-03,39",
  "2026-12-05,22",
].join("\n");
const obsDailyGap = csvToEpiNow2Obs(sitrepCsv);
checkObsContract(obsDailyGap, "sitrepCsv");
assert.equal(obsDailyGap.t_length, 8);
assert.deepEqual(obsDailyGap.cases, [12, 25, 39, 22]);
assert.deepEqual(obsDailyGap.case_times, [1, 3, 6, 8]);
assert.deepEqual(obsDailyGap.accumulate, [0, 1, 0, 1, 1, 0, 1, 0]);
assert.deepEqual(obsDailyGap.accumulate_span, [1, 2, 3, 2]);

// 2b. Blank-day rows (leading blank + interior blank days)
const blankCsv = [
  "date,confirm",
  "2026-11-17,",
  "2026-11-18,NA",
  "2026-11-19,8",
  "2026-11-20,7",
  "2026-11-21,",
  "2026-11-22,15",
].join("\n");
const obsBlank = csvToEpiNow2Obs(blankCsv);
checkObsContract(obsBlank, "blankCsv");
assert.equal(obsBlank.t_length, 6);
assert.deepEqual(obsBlank.cases, [8, 7, 15]);
assert.deepEqual(obsBlank.case_times, [3, 4, 6]);
assert.deepEqual(obsBlank.accumulate_span, [3, 1, 2]);

// 2c. Cumulative series with 1-day backlog, multi-day SitRep gap, and downward correction
const cumCsv = [
  "date,cumulative_confirmed,new_confirmed_24h",
  "2026-11-18,140,11", // baseline anchor (cum=140)
  "2026-11-19,148,8",  // 1-day step=8, printed=8 -> obs=8, no break
  "2026-11-22,182,",   // 3-day gap, step=34, no printed -> obs=34, span=3
  "2026-11-23,294,16", // 1-day step=112, printed=16 -> obs=16, backlog=+96
  "2026-11-24,290,4",  // 1-day step=-4, printed=4 -> obs=4, downward_correction=-8
  "2026-11-26,285,",   // 2-day step=-5, no printed -> obs=0, downward_correction=-5
].join("\n");
const obsCum = csvToEpiNow2Obs(cumCsv);
checkObsContract(obsCum, "cumCsv");
assert.deepEqual(obsCum.cases, [8, 34, 16, 4, 0]);
assert.deepEqual(obsCum.accumulate_span, [1, 3, 1, 1, 2]);
assert.equal(obsCum.harmonisation_breaks.length, 3);
assert.equal(obsCum.harmonisation_breaks[0].harmonisation_backlog, 96);
assert.equal(obsCum.harmonisation_breaks[0].kind, "backlog");
assert.equal(obsCum.harmonisation_breaks[1].harmonisation_backlog, -8);
assert.equal(obsCum.harmonisation_breaks[1].kind, "downward_correction");
assert.equal(obsCum.harmonisation_breaks[2].harmonisation_backlog, -5);
assert.equal(obsCum.harmonisation_breaks[2].kind, "downward_correction");
// Exact conservation: cum_end - cum_baseline === sum(cases) + sum(harmonisation_backlog)
const sumCases = obsCum.cases.reduce((a, b) => a + b, 0);
const sumBacklog = obsCum.harmonisation_breaks.reduce((a, b) => a + b.harmonisation_backlog, 0);
assert.equal(sumCases + sumBacklog, 285 - 140, "cumulative conservation identity");

// 3. Direct consumption of `epinow2_obs` by `prepareEpiNow2Data`, `presetToOptions`, and `prepareInputs`
const grid = parseCaseSeriesCsv(sitrepCsv);
assert.equal(grid.length, 8);
const genericPreset = {
  generation_time: { pmf: [0, 0.2, 0.5, 0.3] },
  delays: [{ pmf: [0.1, 0.5, 0.4] }, { pmf: [0.2, 0.5, 0.3] }],
  truncation: null,
};
const presetBuilt = prepareEpiNow2Data({
  data: obsCum,
  ...presetToOptions(genericPreset, { weekEffect: false, horizon: 7 }),
});
assert.equal(presetBuilt.inputs.any_accumulate, true);
assert.deepEqual(presetBuilt.inputs.cases, [8, 34, 16, 4, 0]);
assert.equal(presetBuilt.inputs.delay_id_truncation, 0, "no truncation when preset.truncation is null");

const runnerPrepared = prepareInputs({
  observations: obsDailyGap,
  generationTime: { pmf: [0, 0.2, 0.5, 0.3] },
  delays: [{ pmf: [0.1, 0.6, 0.3] }],
  truncation: null,
  horizon: 7,
  weekEffect: false,
});
assert.equal(runnerPrepared.axis.n_centre, 8);
assert.equal(runnerPrepared.axis.n_time, 15);
assert.ok(runnerPrepared.data.delay_np_pmf instanceof Float64Array);

console.log(
  `PASS prepare_data.mjs (epinow2_prepare.wasm): R example40 parity (dim=${built.meta.dimension}, gp_M=${built.inputs.gp_M}, gp_L=${built.inputs.gp_L.toFixed(6)}) + epinow2_obs cumulative/gap conservation + prepareInputs runner contract`,
);
