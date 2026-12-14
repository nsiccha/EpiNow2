// Browser / Node host wrapper for EpiNow2's compiled daily-update carry
// kernels (epinow2_daily.wasm, compiled from ../generated/daily.jl by
// build_daily_wasm.sh). Performs no duplicated math in JavaScript: coordinate
// layouts, FFT basis rotation, prior draws' log density, and log-R re-centring
// all execute inside the WebAssembly module.

import { bind } from "./epinow2_daily.bindings.mjs";

// A day's data here are the model's inputs by name: upstream's data joined
// with the results of the program's `epinow2_inputs` entry.

// The blocks of the program's unconstrained point, in its order
// (COORDINATE_BLOCKS in ../generated/daily.jl).
export const COORDINATE_BLOCKS = Object.freeze([
  "day_of_week_simplex",
  "delay_params_free",
  "delay_params_pos",
  "delay_params_flat",
  "delay_params_bvn_z",
  "delay_np_est_raw",
  "params",
  "R0",
  "initial_infections",
  "bp_sd",
  "gp_noise",
  "bp_raw",
]);

const LAYOUT_INPUTS = [
  "week_effect",
  "delay_params_free_length",
  "delay_params_pos_length",
  "delay_params_flat_length",
  "delay_params_bvn_z_length",
  "delay_np_est_raw_length",
  "params_length",
  "n_rt",
  "n_bp_sd",
  "bp_n",
  "gp_on",
  "gp_type",
  "gp_M",
];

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
  "rt_prior_lower",
  "rt_prior_upper",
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
 * The coordinate blocks of one day's model: the compiled kernel's `lengths`,
 * the same by name (`blocks`), each block's first position (`starts`, -1 when
 * empty), a label per coordinate and their number `n`.
 */
export function coordinateLayout(api, data) {
  const lengths = api.epinow2_coordinate_layout(
    Object.fromEntries(LAYOUT_INPUTS.map((name) => [name, data[name]]))
  );
  const blocks = {};
  const starts = {};
  const names = [];
  let offset = 0;
  for (let i = 0; i < COORDINATE_BLOCKS.length; i++) {
    const name = COORDINATE_BLOCKS[i];
    const k = Number(lengths[i]);
    blocks[name] = k;
    starts[name] = k > 0 ? offset : -1;
    if (k === 1) {
      names.push(name);
    } else {
      for (let j = 1; j <= k; j++) names.push(`${name}[${j}]`);
    }
    offset += k;
  }
  return { lengths, blocks, starts, names, n: offset };
}

/**
 * The number of standard normal draws a carry from srcData to dstData takes:
 * one per coordinate the later day adds.
 */
export function dailyCarryNNew(api, srcData, dstData) {
  const nNew = coordinateLayout(api, dstData).n - coordinateLayout(api, srcData).n;
  if (nNew < 0) {
    throw new RangeError("destination day has fewer coordinates than source day");
  }
  return nNew;
}

/**
 * Carry a draw of one day's model to a later day's:
 *   1. epinow2_daily_carry_rotation (GP basis rotation and new prior draws),
 *   2. R of both days through the caller's evalSrcR and evalDstR,
 *   3. epinow2_daily_carry_recentre (shift log R0 to keep the mean of log R
 *      over the source's days).
 * p0 = lpSrc + logNew - logJacobian is the proposal's log density at `point`.
 * logJacobian is zero when the initial Rt prior is on (0, Infinity). Where
 * re-centring leaves the prior's bounds, the later day has no density and
 * logJacobian, p0 and that coordinate are NaN.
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
  const src = coordinateLayout(api, srcData);
  const dst = coordinateLayout(api, dstData);
  const nNew = dailyCarryNNew(api, srcData, dstData);
  if (!newNormals || newNormals.length !== nNew) {
    throw new RangeError(`newNormals must have length ${nNew}`);
  }
  const rotation = api.epinow2_daily_carry_rotation({
    unconstrained: Float64Array.from(unconstrained),
    new_normals: Float64Array.from(newNormals),
    src_layout: src.lengths,
    dst_layout: dst.lengths,
    gp_on: srcData.gp_on,
    gp_type: srcData.gp_type,
    bp_prior_sd: srcData.bp_prior_sd,
    max_terms: maxTerms,
    src_gp_dim: srcData.gp_dim,
    src_gp_L: srcData.gp_L,
    dst_gp_dim: dstData.gp_dim,
    dst_gp_L: dstData.gp_L,
  });
  const carried = rotation.carried;
  const logNew = Number(rotation.log_new);
  if (!Number.isFinite(logNew) || carried.some((x) => Number.isNaN(x))) {
    throw new Error(
      "daily carry failed: incompatible days, unsupported model (periodic GP or estimate_r == 0), or rotation did not converge"
    );
  }
  const { recentred, log_jacobian } = api.epinow2_daily_carry_recentre({
    carried,
    src_R: Float64Array.from(evalSrcR(unconstrained)),
    dst_R: Float64Array.from(evalDstR(carried)),
    src_n_centre: srcData.n_centre,
    dst_layout: dst.lengths,
    rt_prior_lower: srcData.rt_prior_lower,
    rt_prior_upper: srcData.rt_prior_upper,
  });
  const logJacobian = Number(log_jacobian);
  const p0 = lpSrc === null ? null : Number(lpSrc) + logNew - logJacobian;
  return { point: recentred, rotated: carried, logNew, logJacobian, p0 };
}
