// Node (V8) driver, same output as main_native.c:
// node run.mjs <module.wasm> <points.bin> check|traj
// node run.mjs <module.wasm> <points.bin> time <index> <iterations> <repeats>
import fs from 'node:fs';
import { performance } from 'node:perf_hooks';
import { load } from './core.mjs';

const [wasmPath, binPath, mode, ...rest] = process.argv.slice(2);
const m = await load(fs.readFileSync(wasmPath), new Uint8Array(fs.readFileSync(binPath)),
                     /w64/.test(wasmPath));
if (mode === 'check') process.stdout.write(m.check());
else if (mode === 'traj') process.stdout.write(m.traj());
else {
  const [i, iters, reps] = rest.map(Number);
  for (const t of m.time(i, iters, reps, () => performance.now())) console.log(t);
}
