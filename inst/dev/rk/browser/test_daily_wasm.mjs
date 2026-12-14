// Node checks of epinow2_daily.wasm and daily_carry.mjs (compiled from
// ../generated/daily.jl): the module matches its build record, gives the R
// package's results on the recorded cases (daily_cases.R), and refuses what
// has no carry.
//
// Usage:
//   node inst/dev/rk/browser/test_daily_wasm.mjs

import assert from "node:assert/strict";
import { createHash } from "node:crypto";
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

import {
  COORDINATE_BLOCKS,
  coordinateLayout,
  dailyCarry,
  dailyCarryNNew,
  loadDailyCarryWasm,
} from "./daily_carry.mjs";

const here = path.dirname(fileURLToPath(import.meta.url));
const sha256 = (file) =>
  createHash("sha256").update(fs.readFileSync(path.join(here, file))).digest("hex");

// 0. Build record matches the committed wasm, bindings, and kernel sources.
const build = JSON.parse(
  fs.readFileSync(path.join(here, "epinow2_daily.build.json"), "utf8")
);
const rebuild = "rebuild it with build_daily_wasm.sh";
assert.equal(
  sha256("epinow2_daily.wasm"),
  build.wasm_sha256,
  `epinow2_daily.wasm differs from epinow2_daily.build.json; ${rebuild}`
);
assert.equal(
  sha256("epinow2_daily.bindings.mjs"),
  build.bindings_sha256,
  `epinow2_daily.bindings.mjs differs from epinow2_daily.build.json; ${rebuild}`
);
for (const [file, recorded] of Object.entries(build.kernel_sources)) {
  assert.equal(
    sha256(file),
    recorded,
    `${file} changed since epinow2_daily.wasm was built; ${rebuild}`
  );
}

const api = await loadDailyCarryWasm();

// 1. The R package's results.
const cases = JSON.parse(
  fs.readFileSync(path.join(here, "results/daily_cases.json"), "utf8"),
  (key, value) => value === "Inf" ? Infinity : value === "-Inf" ? -Infinity : value
);
const shared = {
  estimate_r: 1,
  gp_stationary: false,
  gp_future_fixed: false,
  seeding_time: 7,
  gp_fixed_from: 0,
  params_lower: [0, 0, 0, 0],
  params_upper: [Infinity, Infinity, Infinity, Infinity],
  delay_params_lower: [-Infinity, 0, 0],
  delay_np_est_alpha: [1, 1, 1],
};
const distance = (a, b) => {
  assert.equal(a.length, b.length);
  return a.reduce((most, x, i) => Math.max(most, Math.abs(x - b[i])), 0);
};
const carryCase = (c, changes = {}) =>
  dailyCarry(api, {
    srcData: { ...shared, ...c.src },
    dstData: { ...shared, ...c.dst },
    unconstrained: c.unconstrained,
    newNormals: c.new_normals,
    evalSrcR: () => c.src_R,
    evalDstR: () => c.dst_R,
    lpSrc: -100,
    ...changes,
  });
let largest = 0;
for (const [name, c] of Object.entries(cases)) {
  const layout = coordinateLayout(api, c.src);
  assert.deepEqual(Object.keys(layout.blocks), [...COORDINATE_BLOCKS]);
  assert.deepEqual(Object.values(layout.blocks), c.src_layout, name);
  assert.equal(layout.names.length, layout.n);
  assert.equal(dailyCarryNNew(api, c.src, c.dst), c.new_normals.length);
  const step = carryCase(c);
  largest = Math.max(
    largest,
    distance(step.rotated, c.carried),
    distance(step.point, c.recentred),
    Math.abs(step.logNew - c.log_new),
    Math.abs(step.logJacobian - c.log_jacobian),
    Math.abs(step.p0 - (-100 + c.log_new - c.log_jacobian))
  );
}
assert.ok(largest < 1e-12, `largest difference ${largest}`);

// 2. Without a GP only the walk grows.
const first = cases.first_step;
const without = { gp_on: false, gp_type: 0, gp_M: 0, gp_dim: 0, gp_L: 0 };
const noGp = { src: { ...first.src, ...without }, dst: { ...first.dst, ...without } };
const start = coordinateLayout(api, noGp.src);
const grown = carryCase({
  ...first,
  ...noGp,
  unconstrained: new Array(start.n).fill(0.1),
  new_normals: [0.5, -0.25],
  src_R: new Array(first.src.n_centre).fill(1.2),
  dst_R: new Array(first.dst.n_centre).fill(1.2 * Math.exp(0.1)),
});
assert.equal(grown.point.length, start.n + 2);
assert.ok(Math.abs(grown.point[start.starts.R0]) < 1e-14);
assert.equal(grown.logJacobian, 0);

// 3. Refusals.
const periodic = (d) => ({ ...d, gp_type: 1 });
const twice = coordinateLayout(api, periodic(first.src)).n;
const added = dailyCarryNNew(api, periodic(first.src), periodic(first.dst));
assert.throws(
  () => carryCase({
    ...first,
    src: periodic(first.src),
    dst: periodic(first.dst),
    unconstrained: new Array(twice).fill(0),
    new_normals: new Array(added).fill(0.1),
  }),
  /daily carry failed/
);
assert.throws(() => carryCase(first, { newNormals: [] }), RangeError);
assert.throws(() => dailyCarryNNew(api, first.dst, first.src), RangeError);
assert.throws(
  () => carryCase({ ...first, dst: { ...first.dst, bp_prior_sd: 0.2 } }),
  /differ in bp_prior_sd/
);
const outside = carryCase({
  ...cases.upper,
  src_R: cases.upper.src_R.map((r) => 100 * r),
});
assert.ok(Number.isNaN(outside.p0));

console.log(
  `DAILY_WASM_TEST_PASS cases=${Object.keys(cases).length} largest=${largest}`
);
