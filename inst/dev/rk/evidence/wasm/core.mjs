// Shared driver for Node and browsers: instantiate a module, load the serialised
// points, and run the check, trajectory or timing modes. Output lines match
// main_native.c's, so compare.py and compare_traj.py read all builds alike.
// wasm64 modules take i64 (BigInt) pointers and sizes; wasm32 ones i32.
export async function load(wasmBytes, pointBytes, wide) {
  const { instance } = await WebAssembly.instantiate(wasmBytes, {});
  const ex = instance.exports;
  const P = (x) => (wide ? BigInt(x) : Number(x));
  const N = (x) => Number(x);
  const all = new DataView(pointBytes.buffer, pointBytes.byteOffset, pointBytes.byteLength);
  const n = N(all.getBigUint64(0, true));
  const blobs = [];
  let off = 8;
  for (let i = 0; i < n; i++) {
    const len = N(all.getBigUint64(off, true));
    const ptr = N(ex.malloc(P(len)));
    new Uint8Array(ex.memory.buffer).set(pointBytes.subarray(off + 8, off + 8 + len), ptr);
    blobs.push({ ptr, qn: N(all.getBigUint64(off + 8, true)) });
    off += 8 + len;
  }
  const out = N(ex.malloc(P(8 * 4096)));
  const lenSlot = N(ex.malloc(P(8)));
  const hex = (ptr, k) => {
    const b = new Uint8Array(ex.memory.buffer, ptr, 8 * k);
    let s = '';
    for (let j = 0; j < b.length; j++) s += b[j].toString(16).padStart(2, '0');
    return s;
  };
  return {
    n,
    check() {
      const lines = [];
      for (let i = 0; i < n; i++) {
        const s = ex.run_point(P(blobs[i].ptr), P(out));
        lines.push(`${i} ${s} ${hex(out, 2)} ${hex(out + 16, blobs[i].qn)}`);
      }
      return lines.join('\n') + '\n';
    },
    traj() {
      const lines = [];
      for (let i = 0; i < n; i++) {
        for (let port = 0; port < ex.trajectory_count(); port++) {
          const s = ex.run_trajectory(P(blobs[i].ptr), port, P(out), 4096n, P(lenSlot));
          const k = N(new DataView(ex.memory.buffer).getBigUint64(lenSlot, true));
          lines.push(`${i} ${port} ${s} ${k} ${s ? '' : hex(out, k)}`);
        }
      }
      return lines.join('\n') + '\n';
    },
    // Nanoseconds per gradient for each of `reps` in-process repeats.
    time(i, iters, reps, now) {
      const res = [];
      for (let r = 0; r < reps; r++) {
        const a = now();
        ex.repeat_gradient(P(blobs[i].ptr), P(out), BigInt(iters));
        res.push(((now() - a) * 1e6 / iters).toFixed(1));
      }
      return res;
    },
  };
}
