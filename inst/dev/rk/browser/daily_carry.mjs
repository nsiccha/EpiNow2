// Browser / Node host wrapper for EpiNow2's compiled daily-update carry
// kernels (epinow2_daily.wasm, compiled from ../generated/daily.jl by
// build_daily_wasm.sh). Performs no duplicated math in JavaScript: coordinate
// layouts, FFT basis rotation, prior draws' log density, and log-R re-centring
// all execute inside the WebAssembly module.

import { bind } from "./epinow2_daily.bindings.mjs";

export const COORDINATE_BLOCKS = Object.freeze([
  "day_of_week_simplex",
  "params",
  "eta",
  "R_mean",
  "initial_infections",
  "bp_sd",
  "bp_effects",
  "delay_params",
  "delay_np_est_raw",
]);

const SHARED_SCALARS = [
  "week_effect",
  "gp_on",
  "gp_type",
  "estimate_r",
  "gp_stationary",
  "gp_future_fixed",
  "seeding_time",
  "gp_fixed_from",
  "bp_prior_sd",
];

const SHARED_VECTORS = [
  "params_lower",
  "params_upper",
  "delay_params_lower",
  "delay_np_est_alpha",
];

function vectorsEqual(a, b) {
  if (!a || !b || a.length !== b.length) return false;
  for (let i = 0; i < a.length; i++) {
    if (Number(a[i]) !== Number(b[i])) return false;
  }
  return true;
}

function defaultWasiImports(module) {
  const wasi = {};
  for (const imp of WebAssembly.Module.imports(module)) {
    if (imp.module === "wasi_snapshot_preview1") {
      wasi[imp.name] = (...args) => {
        if (imp.name === "proc_exit") {
          throw new Error(`epinow2_daily.wasm called proc_exit(${args[0]})`);
        }
        return 0;
      };
    }
  }
  return { wasi_snapshot_preview1: wasi };
}

/**
 * Instantiate epinow2_daily.wasm from raw bytes (BufferSource) or a URL/path.
 * In Node without explicit bytes, reads epinow2_daily.wasm beside this file.
 */
export async function loadDailyCarryWasm(bytesOrUrl = null) {
  let bytes;
  if (bytesOrUrl instanceof ArrayBuffer || ArrayBuffer.isView(bytesOrUrl)) {
    bytes = bytesOrUrl;
  } else if (bytesOrUrl === null && typeof process !== "undefined" && process.versions?.node) {
    const fs = await import("node:fs");
    const { fileURLToPath } = await import("node:url");
    bytes = fs.readFileSync(fileURLToPath(new URL("./epinow2_daily.wasm", import.meta.url)));
  } else {
    const url = bytesOrUrl ?? new URL("./epinow2_daily.wasm", import.meta.url);
    const resp = await fetch(url);
    if (!resp.ok) throw new Error(`Failed to fetch ${url}: ${resp.status}`);
    bytes = await resp.arrayBuffer();
  }
  const mod = await WebAssembly.compile(bytes);
  const instance = await WebAssembly.instantiate(mod, defaultWasiImports(mod));
  return bind(instance.exports);
}

/**
 * Compute the coordinate block layout of one day's RK data record as data.
 */
export function coordinateLayout(api, data) {
  const raw = api.epinow2_coordinate_layout({
    week_effect: data.week_effect,
    n_params: data.params_lower.length,
    gp_on: Boolean(data.gp_on),
    gp_type: data.gp_type,
    gp_M: data.gp_M,
    estimate_r: data.estimate_r,
    bp_n: data.bp_n,
    n_delay_params: data.delay_params_lower.length,
    n_delay_np_est: data.delay_np_est_alpha.length,
  });
  const lengths = Array.from(raw, Number);
  const blocks = {};
  const starts = {};
  const names = [];
  let offset = 0;
  for (let i = 0; i < COORDINATE_BLOCKS.length; i++) {
    const name = COORDINATE_BLOCKS[i];
    const k = lengths[i];
    blocks[name] = k;
    starts[name] = k > 0 ? offset : -1;
    if (k === 1) {
      names.push(name);
    } else {
      for (let j = 1; j <= k; j++) names.push(`${name}[${j}]`);
    }
    offset += k;
  }
  return { blocks, starts, names, n: offset };
}

/**
 * Exact count of new standard-normal coordinates added between srcData and dstData.
 */
export function dailyCarryNNew(api, srcData, dstData) {
  const a = coordinateLayout(api, srcData).blocks;
  const b = coordinateLayout(api, dstData).blocks;
  const nNew = (b.eta - a.eta) + (b.bp_sd - a.bp_sd) + (b.bp_effects - a.bp_effects);
  if (nNew < 0) {
    throw new RangeError("destination day has fewer coordinates than source day");
  }
  return nNew;
}

/**
 * Execute the unit-Jacobian daily carry in RK coordinate order:
 *   1. epinow2_daily_carry_rotation (FFT GP basis rotation + new prior draws),
 *   2. evaluate R(srcData, uSrc) and R(dstData, carried) via caller-supplied hooks,
 *   3. epinow2_daily_carry_recentre (shift log R_mean to preserve log R on src days),
 *   4. p0 = lpSrc + logNew (exact proposal log density because Jacobian = 1).
 */
export function dailyCarry(api, {
  srcData,
  dstData,
  unconstrained,
  newNormals,
  evalSrcR,
  evalDstR,
  lpSrc = null,
  maxTerms = 400,
}) {
  for (const field of SHARED_SCALARS) {
    if (srcData[field] !== dstData[field]) {
      throw new Error(`source and destination days differ in ${field}`);
    }
  }
  for (const field of SHARED_VECTORS) {
    if (!vectorsEqual(srcData[field], dstData[field])) {
      throw new Error(`source and destination days differ in ${field}`);
    }
  }
  const nNew = dailyCarryNNew(api, srcData, dstData);
  if (!newNormals || newNormals.length !== nNew) {
    throw new RangeError(`newNormals must have length ${nNew}`);
  }
  const rot = api.epinow2_daily_carry_rotation({
    unconstrained: Float64Array.from(unconstrained),
    new_normals: Float64Array.from(newNormals),
    week_effect: srcData.week_effect,
    n_params: srcData.params_lower.length,
    gp_on: Boolean(srcData.gp_on),
    gp_type: srcData.gp_type,
    estimate_r: srcData.estimate_r,
    gp_stationary: Boolean(srcData.gp_stationary),
    gp_future_fixed: Boolean(srcData.gp_future_fixed),
    seeding_time: srcData.seeding_time,
    gp_fixed_from: srcData.gp_fixed_from,
    n_delay_params: srcData.delay_params_lower.length,
    n_delay_np_est: srcData.delay_np_est_alpha.length,
    bp_prior_sd: srcData.bp_prior_sd,
    max_terms: maxTerms,
    src_gp_M: srcData.gp_M,
    src_gp_L: srcData.gp_L,
    src_n_time: srcData.n_time,
    src_n_centre: srcData.n_centre,
    src_bp_n: srcData.bp_n,
    dst_gp_M: dstData.gp_M,
    dst_gp_L: dstData.gp_L,
    dst_n_time: dstData.n_time,
    dst_n_centre: dstData.n_centre,
    dst_bp_n: dstData.bp_n,
  });
  const carried = rot.carried;
  const logNew = Number(rot.log_new);
  if (!Number.isFinite(logNew) || carried.some((x) => Number.isNaN(x))) {
    throw new Error(
      "daily carry failed: incompatible days, unsupported model (periodic GP or estimate_r == 0), or rotation did not converge"
    );
  }
  const srcR = Float64Array.from(evalSrcR(unconstrained));
  const dstR = Float64Array.from(evalDstR(carried));
  const point = api.epinow2_daily_carry_recentre({
    carried,
    src_R: srcR,
    dst_R: dstR,
    src_n_centre: srcData.n_centre,
    week_effect: srcData.week_effect,
    n_params: srcData.params_lower.length,
    gp_on: Boolean(srcData.gp_on),
    gp_type: srcData.gp_type,
    dst_gp_M: dstData.gp_M,
  });
  const p0 = lpSrc === null ? null : Number(lpSrc) + logNew;
  return { point, rotated: carried, logNew, p0 };
}
