// Line lists: `csvToLineList` reads one case per row and refuses what a delay
// fit cannot use; `lineListToDelayRows` merges the cases into the unique rows
// of BRM's censored-delay family (`weighted.(double_interval_censored.(...),
// fweights(n))`, epidist's aggregate data).
//
//   node test_line_list.mjs
import assert from "node:assert/strict";

import { LINE_LIST_REFUSALS, csvToLineList, lineListToDelayRows } from "./prepare_data.mjs";

const plain = (rows) => ({
  ...rows,
  zone: [...rows.zone],
  delay: [...rows.delay],
  pwindow: [...rows.pwindow],
  swindow: [...rows.swindow],
  obs_time: [...rows.obs_time],
  n: [...rows.n],
});

// 1. Every rule on a small list.
const list = csvToLineList(
  [
    "zone,onset_date,notification_date,pwindow,swindow,obs_date",
    "A,2026-01-01,2026-01-03,,,2026-01-10", // delay 2, obs_time 9
    "A,2026-01-02,2026-01-04,,,2026-01-10", // delay 2, obs_time 8
    "A,2026-01-01,2026-01-03,,,2026-01-10", // the first again: n = 2
    "B,2026-01-05,2026-01-05,2,1,2026-01-10", // delay 0, a two-day primary window
    "B,2026-01-06,2026-01-04,,,2026-01-10", // notified before onset
    "B,2026-01-08,2026-01-10,,,2026-01-10", // its window ends on 2026-01-11, after the observation
    ",2026-01-01,2026-01-02,,,2026-01-10", // no zone
    "A,,2026-01-02,,,2026-01-10", // no onset
    "A,2026-01-01,NA,,,2026-01-10", // no notification
    "A,2026-02-30,2026-03-02,,,2026-03-10", // not a calendar date
    "A,2026-01-01,2026-01-02,0,,2026-01-10", // a window of 0 days
    "A,2026-01-01,2026-01-02,,,", // no observation date
    "NA,2026-01-01,2026-01-02,,,2026-01-10", // an NA zone
  ].join("\n"),
);
assert.deepEqual(
  list.refused.map((r) => [r.lineNo, r.reason]),
  [
    [6, "secondary_before_primary"],
    [7, "after_observation"],
    [8, "missing_zone"],
    [9, "missing_primary"],
    [10, "missing_secondary"],
    [11, "unreadable_date"],
    [12, "unreadable_window"],
    [13, "missing_obs_date"],
    [14, "missing_zone"],
  ],
);
for (const r of list.refused) assert.ok(LINE_LIST_REFUSALS[r.reason], r.reason);
assert.equal(list.rows.length, 4);
assert.deepEqual(list.detected.columns, {
  zone: "zone",
  primary: "onset_date",
  secondary: "notification_date",
  pwindow: "pwindow",
  swindow: "swindow",
  obs_date: "obs_date",
});
assert.deepEqual(list.detected.obsDate, { date: "2026-01-10", from: "column" });
const merged = lineListToDelayRows(list.rows);
assert.equal(merged.zone.constructor, Int32Array);
assert.equal(merged.n.constructor, Int32Array);
assert.equal(merged.delay.constructor, Float64Array);
assert.deepEqual(plain(merged), {
  length: 3,
  zones: ["A", "B"],
  zone: [1, 1, 2],
  delay: [2, 2, 0],
  pwindow: [1, 1, 2],
  swindow: [1, 1, 1],
  obs_time: [8, 9, 5],
  n: [1, 2, 1],
});

// 2. Without an observation-date column, epidist's default: the latest end of
// a secondary window. Without a zone column, one group.
const noObs = csvToLineList(
  ["onset,secondary_date", "2026-01-01,2026-01-03", "2026-01-02,2026-01-06"].join("\n"),
);
assert.deepEqual(noObs.detected.obsDate, { date: "2026-01-07", from: "latest secondary window" });
assert.deepEqual(noObs.rows.map((r) => [r.zone, r.obs_date]), [[null, "2026-01-07"], [null, "2026-01-07"]]);
assert.deepEqual(plain(lineListToDelayRows(noObs.rows)), {
  length: 2,
  zones: [null],
  zone: [1, 1],
  delay: [2, 4],
  pwindow: [1, 1],
  swindow: [1, 1],
  obs_time: [6, 5],
  n: [1, 1],
});

// EpiNow2's own name for a zone, `region` (as in `regional_epinow()`), reads
// too.
const byRegion = csvToLineList("region,onset,notification_date\nX,2026-01-01,2026-01-02");
assert.equal(byRegion.detected.columns.zone, "region");
assert.deepEqual(byRegion.rows.map((r) => r.zone), ["X"]);

// 3. A French-locale export reads into the same rows: `;`, DD/MM/YYYY, French
// headers with accents, decimal commas in a window.
const fr = csvToLineList(
  [
    "Zone de santé;Date début symptômes;Date de notification;Fenêtre primaire;Date d'observation",
    "A;01/01/2026;03/01/2026;;10/01/2026",
    "A;02/01/2026;04/01/2026;;10/01/2026",
    "A;01/01/2026;03/01/2026;;10/01/2026",
    "B;05/01/2026;05/01/2026;2,0;10/01/2026",
    "B;13/01/2026;12/01/2026;;20/01/2026",
  ].join("\n"),
);
assert.equal(fr.detected.summary, "semicolon-separated, day/month/year dates, decimal comma");
assert.equal(fr.detected.columns.pwindow, "Fenêtre primaire");
assert.deepEqual(fr.refused, [{ lineNo: 6, reason: "secondary_before_primary" }]);
assert.deepEqual(plain(lineListToDelayRows(fr.rows)), plain(merged));

// 4. Every date column shares one day/month order; none proving it is refused
// until `dateOrder` says which.
const ambiguous = ["zone;date_debut;date_notification", "A;01/02/2026;03/02/2026"].join("\n");
assert.throws(() => csvToLineList(ambiguous), (err) => err.code === "ambiguous_date_order");
assert.deepEqual(csvToLineList(ambiguous, { dateOrder: "dmy" }).rows[0].primary, "2026-02-01");
assert.deepEqual(csvToLineList(ambiguous, { dateOrder: "mdy" }).rows[0].primary, "2026-01-02");
assert.throws(
  () => csvToLineList(["zone;date_debut;date_notification", "A;13/01/2026;01/14/2026"].join("\n")),
  /mix day\/month\/year/,
);

// 5. A file without the two dates names what it needs.
assert.throws(() => csvToLineList("date,confirm\n2026-01-01,3"), /need a primary event date/);

console.log("PASS line lists: refusals, merging, epidist's default observation date, French-locale exports, date order");
