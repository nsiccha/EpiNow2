// Bind the R-prepared inputs (prepare_inputs.R) to the wasm32 module built by
// ../evidence/wasm/build_w32.sh, whose harness (make_harness.py) prepares the
// basis and count normaliser inside the module and runs the density, its
// gradient and the trajectory cuts. Each draw is serialised once, in the
// schema order and layout of make_harness.py's points.bin.

const decode = (v) =>
  v === 'Inf' ? Infinity : v === '-Inf' ? -Infinity : v === 'NA' || v === 'NaN' ? NaN : v;

function serialise(schema, inputs, draw) {
  const words = [];
  const value = (name) => {
    if (name === 'q') return draw.q;
    if (name === 'delay_params_sample') return draw.delay_params_sample;
    if (!(name in inputs)) throw new Error(`inputs lack ${name}`);
    return inputs[name];
  };
  for (const [name, type] of schema) {
    let v = value(name);
    if (type.startsWith('Vector')) {
      v = v === null ? [] : Array.isArray(v) ? v : [v];
      words.push(['u', v.length]);
      const kind = type === 'Vector{Float64}' ? 'f' : 'i';
      for (const x of v) words.push([kind, decode(x)]);
    } else if (type === 'Float64') {
      words.push(['f', decode(v)]);
    } else if (type === 'Int64') {
      words.push(['i', v]);
    } else if (type === 'Bool') {
      words.push(['u', v ? 1 : 0]);
    } else {
      throw new Error(`unknown schema type ${type} for ${name}`);
    }
  }
  const bytes = new Uint8Array(8 * words.length);
  const view = new DataView(bytes.buffer);
  words.forEach(([kind, x], k) => {
    if (kind === 'f') view.setFloat64(8 * k, Number(x), true);
    else {
      const n = Number(x);
      if (!Number.isInteger(n)) throw new Error(`non-integer ${x} in an integer field`);
      view.setBigInt64(8 * k, BigInt(n), true);
    }
  });
  return bytes;
}

export async function instantiate(wasmBytes, model, inputs) {
  const { instance } = await WebAssembly.instantiate(wasmBytes, {});
  const ex = instance.exports;
  const alloc = (n) => {
    const p = ex.malloc(n);
    if (!p) throw new Error(`module could not allocate ${n} bytes`);
    return p;
  };
  const blobs = inputs.draws.map((draw) => {
    const bytes = serialise(model.schema, inputs.inputs, draw);
    const ptr = alloc(bytes.length);
    new Uint8Array(ex.memory.buffer).set(bytes, ptr);
    return { ptr, qn: draw.q.length };
  });
  const capacity = 1 << 16;
  const out = alloc(8 * capacity);
  const lengthSlot = alloc(8);
  const f64 = (ptr, n) => new Float64Array(ex.memory.buffer, ptr, n).slice();
  return {
    ports: model.ports,
    // log density (without the constants the compiled model drops) and its
    // gradient with respect to the unconstrained parameters
    evaluate(i) {
      const status = ex.run_point(blobs[i].ptr, out);
      const r = f64(out, 2 + blobs[i].qn);
      return { status, value: r[0], normaliser: r[1], gradient: r.subarray(2) };
    },
    trajectories(i) {
      const result = {};
      model.ports.forEach((name, port) => {
        const status = ex.run_trajectory(blobs[i].ptr, port, out, BigInt(capacity), lengthSlot);
        if (status) throw new Error(`trajectory ${name} of draw ${i + 1}: status ${status}`);
        const n = Number(new DataView(ex.memory.buffer).getBigUint64(lengthSlot, true));
        result[name] = f64(out, n);
      });
      return result;
    },
    // milliseconds per gradient, over `iters` repeats on prepared inputs
    time(i, iters, now) {
      const a = now();
      ex.repeat_gradient(blobs[i].ptr, out, BigInt(iters));
      return (now() - a) / iters;
    },
  };
}

// Largest scaled difference |x - y| / (1 + |y|) over the named trajectories.
export function scaledDifference(ours, reference, names) {
  let worst = 0;
  for (const name of names) {
    const x = ours[name];
    const y = reference[name];
    if (!x || !y || x.length !== y.length)
      throw new Error(`${name}: length ${x?.length} here, ${y?.length} in Stan`);
    for (let k = 0; k < x.length; k++)
      worst = Math.max(worst, Math.abs(x[k] - decode(y[k])) / (1 + Math.abs(decode(y[k]))));
  }
  return worst;
}
