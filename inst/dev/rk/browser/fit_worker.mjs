// Single Web Worker behind "Fit in this browser". Every numerical step
// (log density, static Enzyme gradient, trajectories, PreWarmupHMC online
// warm-up and evidence-ended sampling) comes from the upstream wasm32 module
// (`epinow2.wasm`, built by RK's export.py + RKM's wasm_sources), and the
// resumable loop is RKM's `resumable_driver.mjs` (`runResumable`). One worker
// runs all chains because PreWarmupHMC's pooled stream couples them.
//
// Messages from the page:
//   { type: 'check' }            evaluate all 12 draws (epinow2_vg) and one
//                                fixed-state online_step call from draws 1..4.
//   { type: 'fit', resume? }     run all chains until evidence ends the run
//                                (or until stopped); pass `resume` to continue
//                                a stopped run bit-for-bit.
//   { type: 'stop' }             stop between resumable calls.
// Messages to the page:
//   { type: 'checked', results, step1 }
//   { type: 'progress', calls, phase, learning, progress, kept, essBulk,
//                       essTail, rhat, elapsedMs, trace, look }
//   { type: 'finished', stopped, learned, status, calls, counted, cut,
//                       retained, divRetained, essBulk, essTail, rhat,
//                       elapsedMs, trajectories, resumeState }
//   { type: 'error', message }
import { bind, entries } from './bindings.mjs';
import { inputs as baseInputs } from './inputs.mjs';
import { meta } from './meta.mjs';
import { runResumable } from './resumable_driver.mjs';
import { unpackLayout } from './layout.mjs';

let stopRequested = false;
let cached = null;
// Accumulated kept draws across stop/resume within one worker lifetime.
let accCols = [];
let accChain = [];
let accDiv = [];
let accElapsedMs = 0;

self.onmessage = async ({ data }) => {
  try {
    if (data.type === 'check') await check();
    else if (data.type === 'fit') await fit(data);
    else if (data.type === 'stop') stopRequested = true;
    else throw new Error(`unknown message ${data.type}`);
  } catch (e) {
    self.postMessage({ type: 'error', message: String(e?.message ?? e) });
  }
};

const decodeVal = (v) =>
  v === 'Inf' ? Infinity : v === '-Inf' ? -Infinity : (v === 'NA' || v === 'NaN') ? NaN : v;

function decodeRawData(rawObj) {
  const fields = entries.epinow2_data.record.inputs.fields;
  const out = {};
  for (const [key, desc] of fields) {
    if (!(key in rawObj)) throw new Error(`inputs.json lacks raw field ${key}`);
    const v = rawObj[key];
    if (desc.dims === 1) {
      const arr = v === null ? [] : Array.isArray(v) ? v : [v];
      out[key] = desc.kind === 'f64'
        ? Float64Array.from(arr, (x) => Number(decodeVal(x)))
        : arr.map((x) => Number(x));
    } else {
      out[key] = desc.kind === 'bool' ? Boolean(v) : Number(decodeVal(v));
    }
  }
  return out;
}

const hex = (x) =>
  Array.from(new Uint8Array(x.buffer, x.byteOffset, x.byteLength),
    (b) => b.toString(16).padStart(2, '0')).join('');

async function loadState() {
  if (cached) return cached;
  const [inpResp, wasmResp] = await Promise.all([fetch('inputs.json'), fetch('epinow2.wasm')]);
  if (!inpResp.ok) throw new Error(`inputs.json: HTTP ${inpResp.status}`);
  if (!wasmResp.ok) throw new Error(`epinow2.wasm: HTTP ${wasmResp.status}`);
  const [inpJson, wasmBytes] = await Promise.all([inpResp.json(), wasmResp.arrayBuffer()]);
  const wasmMod = await WebAssembly.compile(wasmBytes);
  const instance = await WebAssembly.instantiate(wasmMod, {});
  const m = bind(instance.exports);
  const raw = decodeRawData(inpJson.inputs);
  const data = { ...raw, ...m.epinow2_data(raw) };
  const datasetInputs = m.online_inputs({ data });
  const runInputs = { ...baseInputs, ...datasetInputs, data };
  const d = meta.coordinates.length;
  const chains = meta.chains;
  const x0Buf = new Float64Array(d * chains);
  for (let c = 0; c < chains; c++) {
    for (let r = 0; r < d; r++) x0Buf[c * d + r] = inpJson.draws[c].q[r];
  }
  const X0 = { data: x0Buf, rows: d, cols: chains };
  cached = { inpJson, wasmMod, m, data, runInputs, X0, d, chains };
  return cached;
}

async function check() {
  const { inpJson, m, data, runInputs, X0 } = await loadState();
  const results = inpJson.draws.map((draw) => {
    const x = Float64Array.from(draw.q);
    const vg = m.epinow2_vg({ x, data });
    return { status: 0, value: vg.lp, gradientBits: hex(vg.gx) };
  });
  // Fixed-state online_start + one online_step call for cross-engine parity.
  const s0 = m.online_start({ ...runInputs, X0 });
  const s1 = m.online_step({ ...runInputs, ...s0 });
  const step1 = {
    startLP: Array.from(s0.LP),
    phase: Number(s1.phase),
    finished: Boolean(s1.finished),
    keptCount: Number(s1.kept_count),
    learning: s1.learning,
    progress: s1.progress,
    LP: Array.from(s1.LP),
    xBits: hex(s1.X.data),
    lpBits: hex(s1.LP),
  };
  self.postMessage({ type: 'checked', results, step1 });
}

function quantilesSorted(sorted, probs) {
  return probs.map((p) => {
    const idx = p * (sorted.length - 1);
    const lo = Math.floor(idx), hi = Math.ceil(idx);
    return lo === hi ? sorted[lo] : sorted[lo] + (idx - lo) * (sorted[hi] - sorted[lo]);
  });
}

function summarizeTrajectories(m, data, retainedCols) {
  const names = ['R', 'infections', 'reports', 'obs_reports'];
  const all = Object.fromEntries(names.map((nm) => [nm, []]));
  for (const col of retainedCols) {
    const tr = m.epinow2_trajectories({ unconstrained: col, data });
    for (const nm of names) all[nm].push(tr[nm]);
  }
  const out = {};
  for (const nm of names) {
    const rows = all[nm];
    const L = rows[0].length;
    const q05 = new Array(L), q25 = new Array(L), q50 = new Array(L),
          q75 = new Array(L), q95 = new Array(L), mean = new Array(L);
    const tmp = new Float64Array(rows.length);
    for (let i = 0; i < L; i++) {
      let sum = 0;
      for (let k = 0; k < rows.length; k++) {
        const v = rows[k][i];
        tmp[k] = v;
        sum += v;
      }
      tmp.sort();
      const qs = quantilesSorted(tmp, [0.05, 0.25, 0.50, 0.75, 0.95]);
      q05[i] = qs[0]; q25[i] = qs[1]; q50[i] = qs[2]; q75[i] = qs[3]; q95[i] = qs[4];
      mean[i] = sum / rows.length;
    }
    out[nm] = { q05, q25, q50, q75, q95, mean };
  }
  return out;
}

async function fit({ resume }) {
  const { wasmMod, m, data, runInputs, X0, d, chains } = await loadState();
  stopRequested = false;
  if (!resume) {
    accCols = [];
    accChain = [];
    accDiv = [];
    accElapsedMs = 0;
  }
  const started = performance.now();
  let lastPost = 0;
  const opts = resume
    ? { module: wasmMod, entry: 'online_step', resume, inputs: runInputs }
    : { module: wasmMod, entry: 'online_step', start: 'online_start', inputs: runInputs, startInputs: { X0 } };

  const res = await runResumable({
    ...opts,
    stopRequested: () => stopRequested,
    onCall: (o, calls) => {
      const kc = Number(o.kept_count);
      for (let j = 0; j < kc; j++) {
        const col = new Float64Array(d);
        for (let r = 0; r < d; r++) col[r] = o.kept_X.data[j * d + r];
        accCols.push(col);
        accChain.push(Number(o.kept_chain[j]));
        accDiv.push(Number(o.kept_div[j]));
      }
      const now = performance.now();
      if (calls <= 2 || o.finished || now - lastPost >= 150) {
        lastPost = now;
        self.postMessage({
          type: 'progress',
          calls,
          phase: Number(o.phase),
          learning: o.learning,
          progress: o.progress,
          kept: accCols.length,
          essBulk: o.ess_bulk,
          essTail: o.ess_tail,
          rhat: o.rhat,
          elapsedMs: accElapsedMs + (now - started),
          trace: o.has_trace ? unpackLayout(meta.trace, o.trace) : null,
          look: o.has_look ? unpackLayout(meta.look, o.look_row) : null,
        });
      }
    },
  });

  accElapsedMs += performance.now() - started;
  const o = res.outputs;
  const counted = Array.from(o.counted, Boolean);
  const cut = Number(o.cut);
  const perChain = Array.from({ length: chains }, () => []);
  accChain.forEach((c, idx) => perChain[c - 1].push(idx));
  const retainedIdx = [];
  for (let c = 0; c < chains; c++) {
    if (counted[c]) retainedIdx.push(...perChain[c].slice(0, cut));
  }
  const retainedCols = retainedIdx.map((i) => accCols[i]);
  const divRetained = retainedIdx.filter((i) => accDiv[i] > 0.5).length;
  const trajectories = retainedCols.length > 0 ? summarizeTrajectories(m, data, retainedCols) : null;

  self.postMessage({
    type: 'finished',
    stopped: Boolean(res.stopped || o.stopped),
    learned: Boolean(o.learned),
    status: Number(o.status),
    calls: res.calls,
    counted,
    cut,
    retained: retainedCols.length,
    divRetained,
    essBulk: o.ess_bulk,
    essTail: o.ess_tail,
    rhat: o.rhat,
    elapsedMs: accElapsedMs,
    trajectories,
    resumeState: res.stopped ? o : null,
  });
}
