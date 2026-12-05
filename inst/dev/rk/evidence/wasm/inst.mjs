import fs from 'node:fs'; import { performance } from 'node:perf_hooks';
const b = fs.readFileSync(process.argv[2]);
const a = performance.now(); const m = await WebAssembly.compile(b); const c = performance.now();
await WebAssembly.instantiate(m, {}); const d = performance.now();
console.log(`compile ${(c-a).toFixed(1)} ms, instantiate ${(d-c).toFixed(1)} ms`);
