// Node provenance & parity verification for epinow2_daily.wasm and
// daily_carry.mjs (compiled from ../generated/daily.jl).
//
// Usage:
//   node inst/dev/rk/browser/test_daily_wasm.mjs [PARITY_FIXTURE.json]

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

// 1. Structural checks: layout, disabled GP (gp_on = false, gp_L = 0), and refusals.
const baseDay = {
  week_effect: 7,
  params_lower: [0, 0, 0],
  params_upper: [Infinity, Infinity, Infinity],
  delay_params_lower: [],
  delay_np_est_alpha: [],
  gp_on: false,
  gp_type: 0,
  gp_M: 0,
  gp_L: 0.0,
  estimate_r: 1,
  gp_stationary: false,
  gp_future_fixed: false,
  seeding_time: 7,
  gp_fixed_from: 0,
  bp_prior_sd: 0.1,
  n_time: 30,
  n_centre: 23,
  bp_n: 0,
};
const noGpNext = { ...baseDay, n_time: 31, n_centre: 24, bp_n: 1 };
assert.equal(dailyCarryNNew(api, baseDay, noGpNext), 2);
const noGpLay = coordinateLayout(api, baseDay);
assert.equal(noGpLay.n, 11);
assert.deepEqual(Object.keys(noGpLay.blocks), [...COORDINATE_BLOCKS]);
const noGpCarry = dailyCarry(api, {
  srcData: baseDay,
  dstData: noGpNext,
  unconstrained: new Float64Array(noGpLay.n).fill(0.1),
  newNormals: [0.5, -0.25],
  evalSrcR: () => new Float64Array(baseDay.n_centre).fill(1.2),
  evalDstR: () => new Float64Array(noGpNext.n_centre).fill(1.2 * Math.exp(0.1)),
  lpSrc: -42.5,
});
assert.equal(noGpCarry.point.length, 13);
assert.ok(Math.abs(noGpCarry.point[noGpLay.starts.R_mean] - 0.0) < 1e-14);
assert.ok(Number.isFinite(noGpCarry.p0) && Math.abs(noGpCarry.p0 - (-42.5 + noGpCarry.logNew)) < 1e-14);

// Periodic GP is refused cleanly.
const periodicSrc = { ...baseDay, gp_on: true, gp_type: 1, gp_M: 4, gp_L: 1.5 };
const periodicDst = { ...periodicSrc, n_time: 31, n_centre: 24 };
assert.throws(
  () =>
    dailyCarry(api, {
      srcData: periodicSrc,
      dstData: periodicDst,
      unconstrained: new Float64Array(coordinateLayout(api, periodicSrc).n),
      newNormals: [],
      evalSrcR: () => new Float64Array(periodicSrc.n_centre).fill(1),
      evalDstR: () => new Float64Array(periodicDst.n_centre).fill(1),
    }),
  /daily carry failed/
);

// 2. Optional native Julia parity fixture (London days + widening + bp_sd).
const fixturePath = process.argv[2];
let maxCarried = 0;
let maxLogNew = 0;
let maxRecentered = 0;
let fixtureCount = 0;
if (fixturePath) {
  const cases = JSON.parse(fs.readFileSync(fixturePath, "utf8"));
  fixtureCount = cases.length;
  for (const c of cases) {
    const lay = Array.from(api.epinow2_coordinate_layout(c.src_layout_args), Number);
    assert.deepEqual(lay, c.src_layout, `layout mismatch at t=${c.t}`);
    const r = c.rotation_args;
    const srcData = {
      week_effect: r.week_effect,
      params_lower: new Array(r.n_params).fill(0),
      params_upper: new Array(r.n_params).fill(Infinity),
      delay_params_lower: new Array(r.n_delay_params).fill(0),
      delay_np_est_alpha: new Array(r.n_delay_np_est).fill(1),
      gp_on: r.gp_on,
      gp_type: r.gp_type,
      estimate_r: r.estimate_r,
      gp_stationary: r.gp_stationary,
      gp_future_fixed: r.gp_future_fixed,
      seeding_time: r.seeding_time,
      gp_fixed_from: r.gp_fixed_from,
      bp_prior_sd: r.bp_prior_sd,
      gp_M: r.src_gp_M,
      gp_L: r.src_gp_L,
      n_time: r.src_n_time,
      n_centre: r.src_n_centre,
      bp_n: r.src_bp_n,
    };
    const dstData = {
      ...srcData,
      gp_M: r.dst_gp_M,
      gp_L: r.dst_gp_L,
      n_time: r.dst_n_time,
      n_centre: r.dst_n_centre,
      bp_n: r.dst_bp_n,
    };
    const res = dailyCarry(api, {
      srcData,
      dstData,
      unconstrained: r.unconstrained,
      newNormals: r.new_normals,
      evalSrcR: () => c.recentre_args.src_R,
      evalDstR: () => c.recentre_args.dst_R,
      lpSrc: -100.0,
      maxTerms: r.max_terms,
    });
    for (let i = 0; i < res.rotated.length; i++) {
      maxCarried = Math.max(maxCarried, Math.abs(res.rotated[i] - c.carried[i]));
    }
    maxLogNew = Math.max(maxLogNew, Math.abs(res.logNew - c.log_new));
    for (let i = 0; i < res.point.length; i++) {
      maxRecentered = Math.max(maxRecentered, Math.abs(res.point[i] - c.recentred[i]));
    }
    assert.ok(Math.abs(res.p0 - (-100.0 + c.log_new)) < 1e-13);
  }
  assert.ok(maxCarried < 1e-12, `maxCarried too large: ${maxCarried}`);
  assert.ok(maxLogNew < 1e-13, `maxLogNew too large: ${maxLogNew}`);
  assert.ok(maxRecentered < 1e-12, `maxRecentered too large: ${maxRecentered}`);
}

console.log(
  `DAILY_WASM_TEST_PASS provenance=ok structural=ok fixture_cases=${fixtureCount} maxCarried=${maxCarried} maxLogNew=${maxLogNew} maxRecentered=${maxRecentered}`
);
