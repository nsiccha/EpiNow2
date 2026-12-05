// The Web Worker behind "Fit in this browser". It keeps the page responsive
// and passes messages between the page and the sampler. Every numerical step
// (the transitions, the step size, the chart and its refit, the random
// variates) and the loop over segments of transitions belong to
// ReactiveKernelMethods: its emitted sampler module and the JavaScript driver
// shipped with it. This file only loads them and relays their progress.
//
// Messages from the page:
//   { type: 'check' }  evaluate the model at the fixed draws, no sampling,
//                      so the page can compare values and gradient bits with
//                      its own evaluation on the main thread.
//   { type: 'fit', chain, plan }  run one chain with plan = { warmup, kept,
//                      segment, maxDepth, seed }.
//   { type: 'stop' }   ask the driver to stop after its current segment.
// Messages to the page:
//   { type: 'checked', results }   per draw: status, value, gradient bits.
//   { type: 'segment', chain, done, total, phase, positions, stats }
//   { type: 'finished', chain, stopped }
//   { type: 'error', message }
import { instantiate } from './model.mjs';

let stopRequested = false;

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

async function load(url, as) {
  const r = await fetch(url);
  if (!r.ok) throw new Error(`${url}: HTTP ${r.status}`);
  return as === 'json' ? r.json() : r.arrayBuffer();
}

async function check() {
  const [model, inputs, wasmBytes] = await Promise.all([
    load('model.json', 'json'), load('inputs.json', 'json'), load('epinow2.wasm'),
  ]);
  const m = await instantiate(wasmBytes, model, inputs);
  const results = inputs.draws.map((_, i) => {
    const r = m.evaluate(i);
    return { status: r.status, value: r.value, gradientBits: hex(r.gradient) };
  });
  self.postMessage({ type: 'checked', results });
}

const hex = (x) =>
  Array.from(new Uint8Array(x.buffer, x.byteOffset, x.byteLength), (b) => b.toString(16).padStart(2, '0')).join('');

// One chain through the driver that ReactiveKernelMethods ships with the
// sampler module (model.json names both). Neither exists yet: the segment
// entry is ReactiveKernelMethods:c-sampler's todo 04cd14b, and how it calls
// EpiNow2's gradient is snag portable-nuts-ta-e6ba139e.
async function fit({ chain, plan }) {
  const model = await load('model.json', 'json');
  if (!model.fit?.enabled) throw new Error(`the fit is switched off: ${model.fit?.reason ?? 'no sampler module'}`);
  const { runChain } = await import(new URL(model.fit.driver, self.location.href).href);
  stopRequested = false;
  const result = await runChain({
    module: await load(model.fit.module),
    chain, plan,
    stopRequested: () => stopRequested,
    onSegment: (segment) => self.postMessage({ type: 'segment', chain, ...segment }, [segment.positions.buffer]),
  });
  self.postMessage({ type: 'finished', chain, stopped: Boolean(result?.stopped) });
}
