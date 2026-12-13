// Node parity & contract verification for `inst/dev/rk/browser/prepare_data.mjs`
// (backed by `epinow2_prepare.wasm` compiled from `prepare_data.jl` + `primary.jl`):
// 1. The data fields and exact numerical parity (<1e-11 .. <1e-13) against
//    upstream R `prepare_inputs.R` (`results/inputs.json`, written from the
//    current `R/rk.R`; 60-dim coordinate layout), the model's own coordinate
//    names and order (`results/coordinates.json`), and exact parity of the
//    observation inputs on reports covering several days (`prepare_accumulated.R`,
//    `results/inputs_accumulated.json`).
// 2. Shared `csvToEpiNow2Obs` contract verification across daily, blank-day gap,
//    multi-day SitRep gap, cumulative + printed-24h harmonisation backlog, and
//    cumulative downward-correction CSVs (including conservation identity).
// 3. `prepareInputs(...)` runner-contract verification (`{ data, axis }`).
// 0. Before any of these: the module and its bindings are the ones
//    `epinow2_prepare.build.json` describes, built from the kernel sources in
//    this repository (`build_prepare_wasm.sh` rebuilds all three).

import assert from "node:assert/strict";
import { createHash } from "node:crypto";
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

import {
  Fixed,
  Gamma,
  LogNormal,
  NonParametric,
  Normal,
  convolveSpecs,
  csvToEpiNow2Obs,
  delayOpts,
  discretisePrimaryCensored,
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

// 0. The committed module is what its build record says, from these sources.
const sha256 = (file) => createHash("sha256").update(fs.readFileSync(path.join(here, file))).digest("hex");
const build = JSON.parse(fs.readFileSync(path.join(here, "epinow2_prepare.build.json"), "utf8"));
const rebuild = "rebuild it with build_prepare_wasm.sh";
assert.equal(sha256("epinow2_prepare.wasm"), build.wasm_sha256,
  `epinow2_prepare.wasm is not the module epinow2_prepare.build.json describes; ${rebuild}`);
assert.equal(sha256("epinow2_prepare.bindings.mjs"), build.bindings_sha256,
  `epinow2_prepare.bindings.mjs is not the bindings epinow2_prepare.build.json describes; ${rebuild}`);
for (const [file, recorded] of Object.entries(build.kernel_sources)) {
  assert.equal(sha256(file), recorded,
    `${file} changed since epinow2_prepare.wasm was built from it; ${rebuild}`);
}

await loadPrepareWasm();

const ref = JSON.parse(fs.readFileSync(path.join(here, "results", "inputs.json"), "utf8"));
// The reference has the fields R/rk.R writes now, so that a field the model
// gains in R/rk.R reaches the field check below.
for (const [file, recorded] of Object.entries(ref.sources)) {
  assert.equal(sha256(path.join("..", "..", "..", "..", file)), recorded,
    `${file} changed since results/inputs.json was written from it; rerun prepare_inputs.R`);
}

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

const exampleOptions = {
  generationTime,
  delays: delayOpts(convolveSpecs(incubationPeriod, reportingDelay)),
  truncation: truncOpts(Fixed(0)),
  rt: rtOpts({ prior: LogNormal({ mean: 2, sd: 0.1 }) }),
  gp: gpOpts(),
  obs: obsOpts(),
  forecast: forecastOpts({ horizon: 7 }),
};
const built = prepareEpiNow2Data({ data: example40, ...exampleOptions });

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
// The record has every field .rk_stan_data gives the model, and no other.
const missing = Object.keys(ref.inputs).filter((k) => !(k in built.inputs));
const extra = Object.keys(built.inputs).filter((k) => !(k in ref.inputs));
assert.deepEqual({ missing, extra }, { missing: [], extra: [] }, "data fields against .rk_stan_data");
assert.equal(built.inputs.initial_as_scale, ref.inputs.initial_as_scale, "initial_as_scale");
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

// The estimated parameters, as the package's .rk_stan_data lays them out.
for (const name of ["alpha", "rho", "dispersion", "fraction", "pop"]) {
  assert.equal(built.inputs[`param_id_${name}`], ref.inputs[`param_id_${name}`], `param_id_${name}`);
}
assert.deepEqual(Array.from(built.inputs.prior_dist), ref.inputs.prior_dist, "prior_dist");
assertClose(built.inputs.prior_dist_params, ref.inputs.prior_dist_params, 1e-12, "prior_dist_params");
const bound = (v) => (v === "Inf" ? Infinity : v);
for (const field of ["params_lower", "params_upper"]) {
  assert.deepEqual(Array.from(built.inputs[field]), ref.inputs[field].map(bound), field);
}

assert.equal(built.meta.dimension, ref.draws[0].q.length, "unconstrained dimension");
const q0 = built.createInitialUnconstrainedDraw(42);
assert.equal(q0.length, ref.draws[0].q.length);
assert.ok(q0.every(Number.isFinite), "all initial unconstrained coordinates finite");

// The coordinates are the model's, by name and in its order:
// results/coordinates.json holds the names ReactiveKernelsPPL gives
// primary.jl's `epinow2` at the data .rk_stan_data writes for the example and
// for a case where every parameter block has coordinates
// (prepare_coordinates.R, then coordinate_names.jl). It is refused once a file
// it was written from changes.
const coordinatesRef = JSON.parse(
  fs.readFileSync(path.join(here, "results", "coordinates.json"), "utf8"),
);
for (const [file, recorded] of Object.entries(coordinatesRef.sources)) {
  assert.equal(sha256(path.join("..", "..", "..", "..", file)), recorded,
    `${file} changed since results/coordinates.json was written from it; ` +
    "rerun prepare_coordinates.R and coordinate_names.jl");
}
// prepare_coordinates.R's `every_block`: a weekly random walk, and an
// estimated nonparametric delay as the only reporting delay.
const everyBlock = prepareEpiNow2Data({
  data: example40,
  ...exampleOptions,
  delays: delayOpts(NonParametric([0.2, 0.5, 0.3], { alpha: [2, 5, 3] })),
  rt: rtOpts({ prior: LogNormal({ mean: 2, sd: 0.1 }), rw: 7 }),
});
const coordinateCases = [["example", built], ["every_block", everyBlock]];
for (const [name, prepared] of coordinateCases) {
  assert.deepEqual(prepared.meta.coordinates, coordinatesRef.cases[name],
    `${name}: the model's coordinate names, in its order`);
  assert.equal(prepared.createInitialUnconstrainedDraw(7).length,
    prepared.meta.coordinates.length,
    `${name}: one starting value per coordinate`);
}

// create_rt_data() holds the last active level, including on forecast days.
// With no GP or observation parameters only Rt, initial infections and the
// active breakpoint coordinates remain.
const breakDays = example40.slice(0, 10).map(({ date }, i) => ({
  date, confirm: 10, breakpoint: i === 1 || i === 6,
}));
const both = [1, 2, 2, 2, 2, 2, 3, 3, 3, 3];
for (const [future, rw, horizon, levels, count] of [
  [-4, 0, 0, [1, 2, 2, 2, 2, 2, 2, 2, 2, 2], 1],
  [-4, 0, 2, [1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2], 1],
  [-4, 2, 0, [1, 2, 2, 3, 3, 4, 4, 4, 4, 4], 3],
  [-12, 2, 0, Array(10).fill(1), 0],
  [-12, 1, 0, Array(10).fill(2), 1],
  ["latest", 0, 0, both, 2],
  ["project", 0, 0, both, 2],
]) {
  const prepared = prepareEpiNow2Data({
    data: breakDays,
    generationTime: gtOpts(NonParametric([0, 1])),
    obs: obsOpts({ weekEffect: false, family: "poisson" }),
    gp: null,
    rt: rtOpts({ future, rw }),
    forecast: forecastOpts({ horizon }),
  });
  const label = `future=${future}, rw=${rw}, horizon=${horizon}`;
  assert.deepEqual(prepared.data.breakpoints, levels, label);
  assert.equal(prepared.data.bp_n, count, label);
  const coordinates = ["R_mean.1", "initial_infections.1"];
  if (count) coordinates.push("bp_sd.1");
  for (let i = 1; i <= count; i++) coordinates.push(`bp_effects.${i}`);
  assert.deepEqual(prepared.meta.coordinates, coordinates, label);
  assert.equal(prepared.meta.dimension, coordinates.length, label);
  assert.equal(prepared.createInitialUnconstrainedDraw(7).length,
    coordinates.length, label);
}

// 1b. Reports covering several days: parity with upstream R on the same
// example with reports covering 2, 3 and 7 days (prepare_accumulated.R,
// results/inputs_accumulated.json, upstream's own Stan data). Both routes in:
// upstream's filled rows, and a SitRep CSV that leaves the covered days out,
// as the DRC series do.
const acc = JSON.parse(fs.readFileSync(path.join(here, "results", "inputs_accumulated.json"), "utf8"));
const stan = acc.stan_data;
const accRows = acc.observations.date.map((date, i) => ({
  date,
  confirm: acc.observations.confirm[i] === "NA" ? null : acc.observations.confirm[i],
  accumulate: acc.observations.accumulate[i],
}));
const accCsv = ["date,confirm", ...accRows.filter((r) => !r.accumulate).map((r) => `${r.date},${r.confirm}`)].join("\n");
assert.ok(stan.any_accumulate === 1 && stan.accumulate.filter((a) => a === 1).length === 9,
  "the reference accumulates 9 days");
for (const [label, data] of [["filled rows", accRows], ["SitRep CSV", csvToEpiNow2Obs(accCsv)]]) {
  const b = prepareEpiNow2Data({ data, ...exampleOptions });
  assert.equal(b.inputs.seeding_time, stan.seeding_time, `${label}: seeding_time`);
  assert.equal(b.inputs.n_time, stan.t - stan.seeding_time, `${label}: n_time`);
  assert.equal(b.inputs.n_centre, stan.t - stan.seeding_time - stan.horizon, `${label}: n_centre`);
  assert.deepEqual(Array.from(b.inputs.cases), stan.cases, `${label}: cases`);
  assert.deepEqual(Array.from(b.inputs.case_times), stan.case_times, `${label}: case_times`);
  assert.deepEqual(Array.from(b.inputs.accumulate, Number), stan.accumulate, `${label}: accumulate`);
  assert.equal(Number(b.inputs.any_accumulate), stan.any_accumulate, `${label}: any_accumulate`);
  assert.deepEqual(Array.from(b.inputs.day_of_week), stan.day_of_week, `${label}: day_of_week`);
}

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

// 2d. Spreadsheet exports in other locales read as the ISO comma-separated files above
const withoutDetected = ({ detected, ...ob }) => ob;
assert.deepEqual(obsCum.detected, {
  delimiter: ",",
  decimalSeparator: ".",
  dateOrder: "ymd",
  columns: { date: "date", count: "new_confirmed_24h", cumulative: "cumulative_confirmed" },
  summary: "comma-separated, year-month-day dates",
});

// French-locale Excel ("CSV UTF-8"): byte-order mark, `;`, DD/MM/YYYY, accented
// headers, decimal commas and thousands grouped with (narrow) no-break spaces.
const frenchCumCsv = [
  "﻿Date;Cumul confirmés;Cas confirmés",
  "18/11/2026;140;11",
  "19/11/2026;148;8,0",
  "22/11/2026;182;",
  "23/11/2026;294;16",
  "24/11/2026;290;4",
  "26/11/2026;285;",
].join("\r\n");
const obsFrenchCum = csvToEpiNow2Obs(frenchCumCsv);
assert.deepEqual(withoutDetected(obsFrenchCum), withoutDetected(obsCum), "French cumulative CSV");
assert.deepEqual(obsFrenchCum.detected, {
  delimiter: ";",
  decimalSeparator: ",",
  dateOrder: "dmy",
  columns: { date: "Date", count: "Cas confirmés", cumulative: "Cumul confirmés" },
  summary: "semicolon-separated, day/month/year dates, decimal comma",
});
const frenchGroupedCsv = [
  "date;cas_confirmes;cumul_confirmes",
  "30/11/2026;12;1 234",
  "01/12/2026;7;1 241",
  "02/12/2026;3;1 244",
].join("\n");
assert.deepEqual(csvToEpiNow2Obs(frenchGroupedCsv).raw_cum_steps, [7, 3]);

// Excel's `sep=` line, DD-MM-YYYY with a time of day, and quoted fields.
const sepLineCsv = [
  "sep=;",
  "jour;confirmes",
  "28-11-2026 00:00;12",
  '"30-11-2026";"25"',
  "03-12-2026;39",
  "05-12-2026;22",
].join("\n");
const obsSepLine = csvToEpiNow2Obs(sepLineCsv);
assert.deepEqual(withoutDetected(obsSepLine), withoutDetected(obsDailyGap), "sep= line CSV");
assert.equal(obsSepLine.detected.delimiter, ";");

// Tab-separated, and US month/day/year inferred from a day above 12.
const tabCsv = sitrepCsv.replaceAll(",", "\t");
assert.deepEqual(withoutDetected(csvToEpiNow2Obs(tabCsv)), withoutDetected(obsDailyGap));
assert.equal(csvToEpiNow2Obs(tabCsv).detected.summary, "tab-separated, year-month-day dates");
const usCsv = ["date,cases", "11/28/2026,12", "11/30/2026,25", "12/3/2026,39", "12/5/2026,22"].join(
  "\n",
);
const obsUs = csvToEpiNow2Obs(usCsv);
assert.deepEqual(withoutDetected(obsUs), withoutDetected(obsDailyGap), "MM/DD/YYYY CSV");
assert.equal(obsUs.detected.dateOrder, "mdy");

// An order no date proves is refused until `dateOrder` says which.
const ambiguousCsv = ["date;cas", "01/11/2026;5", "02/11/2026;7", "03/11/2026;4"].join("\n");
assert.throws(
  () => csvToEpiNow2Obs(ambiguousCsv),
  (err) => err.code === "ambiguous_date_order" && /dateOrder/.test(err.message),
);
const obsDmy = csvToEpiNow2Obs(ambiguousCsv, { dateOrder: "dmy" });
assert.deepEqual(obsDmy.dates, ["2026-11-01", "2026-11-02", "2026-11-03"]);
assert.equal(obsDmy.detected.dateOrder, "dmy");
const obsMdy = csvToEpiNow2Obs(ambiguousCsv, { dateOrder: "mdy" });
assert.equal(obsMdy.dates[0], "2026-01-11");
assert.equal(obsMdy.t_length, 60);
assert.deepEqual(
  parseCaseSeriesCsv(ambiguousCsv, { dateOrder: "dmy", fillGaps: "drop" }).map((r) => r.date),
  ["2026-11-01", "2026-11-02", "2026-11-03"],
);

// Refusals: contradictory day/month order, dates that are not calendar dates
// in the given order, two-digit years, `.`-grouped thousands beside a decimal
// comma, and unknown options.
assert.throws(
  () => csvToEpiNow2Obs(["date,cases", "13/11/2026,1", "11/14/2026,2"].join("\n")),
  /mix day\/month\/year \(row 2: "13\/11\/2026"\) and month\/day\/year \(row 3: "11\/14\/2026"\)/,
);
assert.throws(
  () => csvToEpiNow2Obs(["date;cas", "13/11/2026;1"].join("\n"), { dateOrder: "mdy" }),
  /row 2: date "13\/11\/2026" is not a calendar date when read as month\/day\/year/,
);
assert.throws(
  () => csvToEpiNow2Obs(["date;cas", "31/02/2026;1"].join("\n")),
  /not a calendar date when read as day\/month\/year/,
);
assert.throws(
  () => csvToEpiNow2Obs(["date;cas", "13/11/26;1"].join("\n")),
  /row 2: date "13\/11\/26" is not YYYY-MM-DD, DD\/MM\/YYYY or MM\/DD\/YYYY/,
);
assert.throws(
  () => csvToEpiNow2Obs(["date;cas", "13/11/2026;1.234"].join("\n")),
  /row 2: count "1\.234" is ambiguous in a semicolon-separated file/,
);
assert.throws(
  () => csvToEpiNow2Obs(["date;deces", "13/11/2026;1"].join("\n")),
  /columns found \(read as semicolon-separated\): date, deces/,
);
assert.throws(() => csvToEpiNow2Obs(sitrepCsv, { dateOrder: "dm" }), /dateOrder must be/);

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

// A preset PMF sits at the lags its `pmf_support` states: a generation time
// on lags 1..3 is the generic preset's [0, 0.2, 0.5, 0.3].
const fromPreset = (preset) => prepareEpiNow2Data({ data: obsCum, ...presetToOptions(preset) }).inputs;
assert.deepEqual(
  fromPreset({
    generation_time: { pmf: [0.2, 0.5, 0.3], pmf_support: "1..3" },
    delays: [{ pmf: [0.1, 0.5, 0.4], pmf_support: "0..2" }, { pmf: [0.2, 0.5, 0.3], pmf_support: "0..2" }],
    truncation: null,
  }),
  presetBuilt.inputs,
  "a generation time on lags 1..3 gets a zero at lag 0",
);
assert.deepEqual(
  fromPreset({ ...genericPreset, delays: [{ pmf: [0.1, 0.5, 0.4], pmf_support: "2..4" }] }),
  fromPreset({ ...genericPreset, delays: [{ pmf: [0, 0, 0.1, 0.5, 0.4] }] }),
  "a delay on lags 2..4 gets zeros at lags 0 and 1",
);
for (const support of ["1-3", "-1..1", "0..3"]) {
  assert.throws(
    () => presetToOptions({ generation_time: { pmf: [0.2, 0.5, 0.3], pmf_support: support } }),
    support === "1-3" ? /must read "lo\.\.hi"/ : support === "-1..1" ? /starts at lag -1/ : /has 3 entries/,
  );
}
// R's gt_opts() refuses a nonparametric generation time with mass at lag 0.
assert.throws(
  () => presetToOptions({ generation_time: { pmf: [0.2, 0.5, 0.3] } }),
  /must have zero as first element/,
);
assert.throws(() => gtOpts(NonParametric([0.2, 0.8])), /must have zero as first element/);

// Truncation is used unless `truncation_enabled` is false.
const truncated = { ...genericPreset, truncation: { pmf: [0.6, 0.3, 0.1], pmf_support: "0..2" } };
assert.ok(fromPreset(truncated).delay_id_truncation > 0, "truncation without truncation_enabled");
assert.ok(fromPreset({ ...truncated, truncation_enabled: true }).delay_id_truncation > 0);
assert.equal(
  fromPreset({ ...truncated, truncation_enabled: false }).delay_id_truncation,
  0,
  "no truncation when truncation_enabled is false",
);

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

// 4. Shifted parametric delays & Form-2 correlated log-scale priors
{
  const pmfUnshifted = discretisePrimaryCensored(2, 2.262, 0.126, 52, 0);
  const pmfDefault = discretisePrimaryCensored(2, 2.262, 0.126, 52);
  assert.deepEqual(pmfUnshifted, pmfDefault, "shift=0 matches default discretisePrimaryCensored");
  const pmfShifted = discretisePrimaryCensored(2, 2.262, 0.126, 52, -6);
  assert.equal(pmfShifted.length, 52);
  assert.ok(Math.abs(pmfShifted.reduce((a, b) => a + b, 0) - 1) < 1e-12, "shifted PMF sums to 1");
  const pmfPos = discretisePrimaryCensored(2, 2.0, 0.25, 21, 3);
  assert.deepEqual(pmfPos.slice(0, 3), [0, 0, 0], "shift=+3 zeros lags 0..2");
  assert.ok(Math.abs(pmfPos.reduce((a, b) => a + b, 0) - 1) < 1e-12, "shift=+3 sums to 1");

  const parametricPreset = {
    generation_time: {
      pmf: [0, 0.2, 0.5, 0.3],
      max: 51,
      shift: -6,
      prior: {
        dist: "gamma",
        mean: [2.262, 0.126],
        sd: [0.27985, 0.01786],
        log_mean: [0.816249, -2.071473],
        log_sd: [0.12437, 0.14315],
        log_correlation: 0.9031,
      },
    },
    delays: [
      {
        pmf: [0.1, 0.5, 0.4],
        max: 37,
        shift: 0,
        prior: {
          dist: "gamma",
          mean: [1.556, 0.157],
          sd: [0.335, 0.043],
          log_mean: [0.44212, -1.85151],
          log_sd: [0.218, 0.277],
          log_correlation: 0.916,
        },
      },
      {
        pmf: [0.2, 0.5, 0.3],
        max: 27,
        shift: 0,
        prior: {
          dist: "gamma",
          mean: [1.314, 0.268],
          sd: [0.165, 0.042],
          log_mean: [0.27308, -1.31677],
          log_sd: [0.126, 0.157],
          log_correlation: 0.892,
        },
      },
    ],
    truncation: null,
  };

  const form2 = prepareEpiNow2Data({
    data: obsCum,
    ...presetToOptions(parametricPreset, { weekEffect: false, horizon: 7, sampleDelays: true }),
  });
  assert.deepEqual(form2.inputs.delay_types_p, [1, 1, 1]);
  assert.deepEqual(form2.inputs.delay_weight, [1, 1, 1]);
  assert.deepEqual(form2.inputs.delay_shift, [-6, 0, 0]);
  assert.deepEqual(form2.inputs.delay_prior_log, [1, 1, 1]);
  assert.deepEqual(form2.inputs.delay_prior_corr, [0.9031, 0.916, 0.892]);
  assert.equal(form2.meta.dimension, presetBuilt.meta.dimension + 6);
  assert.deepEqual(form2.meta.coordinates.slice(-6), [
    "delays.delay_params.1",
    "delays.delay_params.2",
    "delays.delay_params.3",
    "delays.delay_params.4",
    "delays.delay_params.5",
    "delays.delay_params.6",
  ]);
  const draw = form2.createInitialUnconstrainedDraw(42);
  assert.equal(draw.length, form2.meta.dimension);
  assert.ok(draw.every(Number.isFinite), "Form-2 initial draw is finite");
  assert.ok(Math.abs(draw[draw.length - 6] - 0.816249) < 0.2, "Form-2 initial draw centred on log_mean");

  const form1 = prepareEpiNow2Data({
    data: obsCum,
    ...presetToOptions(parametricPreset, {
      weekEffect: false,
      horizon: 7,
      sampleDelays: true,
      delayPriorForm: "natural",
    }),
  });
  assert.deepEqual(form1.inputs.delay_shift, [-6, 0, 0]);
  assert.deepEqual(form1.inputs.delay_prior_log, []);
  assert.deepEqual(form1.inputs.delay_prior_corr, []);
  assert.deepEqual(form1.inputs.delay_weight, [1, 1, 1]);
}

console.log(
  `PASS prepare_data.mjs (epinow2_prepare.wasm): R example40 fields (${Object.keys(built.inputs).length}) and parity (dim=${built.meta.dimension}, gp_M=${built.inputs.gp_M}, gp_L=${built.inputs.gp_L.toFixed(6)}) + the model's coordinate names (${built.meta.dimension} and ${everyBlock.meta.dimension}) + R parity on reports covering 2, 3 and 7 days (filled rows and SitRep CSV) + epinow2_obs cumulative/gap conservation + preset pmf_support, truncation_enabled, shifted delays, and Form-2 priors + prepareInputs runner contract`,
);
