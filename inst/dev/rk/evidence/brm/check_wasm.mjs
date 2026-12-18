// Check one program of the full BRM Wasm module against the Stan reference
// points that check_compiled.R reads. Usage:
//   node check_wasm.mjs UNIT_DIR POINTS.json PROGRAM
// UNIT_DIR holds bindings.mjs and wasm/model.wasm from the shared export.
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { pathToFileURL } from "node:url";
const [dir, pointsFile, prefix] = process.argv.slice(2);
const secondary = prefix === "epinow2_secondary";
const { bind } = await import(pathToFileURL(dir + "/bindings.mjs"));
const source = readFileSync(dir + "/wasm/model.wasm");
const { instance, module } = await WebAssembly.instantiate(source, {});
assert.equal(WebAssembly.Module.imports(module).length, 0);
const api = bind(instance.exports);
const groups = JSON.parse(readFileSync(pointsFile, "utf8"),
  (k, v) => v === "Inf" ? Infinity : v === "-Inf" ? -Infinity :
    v === "NaN" ? NaN : v);
const known = new Set(["R_adj", "gen_R", "infections", "r", "secondary",
  "truncation_cmf", "trunc_obs", "recon_obs", "pointwise"]);
let spread = 0, grad = 0, rel = 0, cut = 0, points = 0, oracle = 0;
let spreadExcepted = 0, gradExcepted = 0;
// A value or vector with plain numbers, whatever array type holds it.
const plain = (x) => typeof x === "bigint" ? Number(x) :
  x?.data !== undefined ? { ...x, data: Array.from(x.data, Number) } :
    typeof x === "object" ? Array.from(x, Number) : x;
// The inputs as the page derives them: from upstream's fields by the compiled
// input entry, equal to those the points record.
const readData = (g) => {
  const made = { ...g.upstream, ...api[prefix + "_inputs"](g.upstream) };
  return Object.fromEntries(Object.keys(g.data).map((name) => {
    assert.deepEqual(plain(made[name]), plain(g.data[name]), name);
    return [name, made[name]];
  }));
};
for (const g of groups) {
  let base = null, groupSpread = 0;
  const raw = readData(g);
  const prepared = api[prefix + "_data"](raw);
  for (const p of g.points) {
    const inputs = { ...raw, ...prepared, unconstrained: p.unconstrained };
    const before = structuredClone(inputs);
    const out = api[prefix + "_lp_gradient"](inputs);
    assert.deepEqual(out, api[prefix + "_lp_gradient"](inputs));
    assert.deepEqual(inputs, before);
    assert.equal(out.value, api[prefix + "_lp"](inputs));
    const off = p.stan_value - out.value;
    base ??= off;
    groupSpread = Math.max(groupSpread, Math.abs(off - base));
    if (p.oracle_value !== undefined) {
      oracle = Math.max(oracle, Math.abs(out.value - p.oracle_value) /
        (1 + Math.abs(p.oracle_value)));
    }
    for (const [i, index] of g.old_to_program.entries()) {
      const diff = Math.abs(p.stan_gradient[i] -
        out.gradient.unconstrained[index - 1] - p.predicted[i]);
      if (g.gradient_exception) {
        gradExcepted = Math.max(gradExcepted, diff);
      } else {
        grad = Math.max(grad, diff);
        rel = Math.max(rel, diff / (1 + Math.abs(p.stan_gradient[i])));
      }
    }
    const val = api[prefix + "_paths"](inputs);
    const traj = secondary ? { secondary: val } : val;
    // `pointwise` holds one array per observed site; these programs observe
    // `cases` alone.
    if ("pointwise" in traj) {
      assert.deepEqual(Object.keys(traj.pointwise), ["cases"], "pointwise");
      traj.pointwise = traj.pointwise.cases;
    }
    for (const [k, ref] of Object.entries(p.cuts)) {
      if (!known.has(k)) continue;
      assert.ok(k in traj, k);
      assert.equal(traj[k].length, ref.length, k);
      for (const [i, r] of ref.entries()) {
        const x = traj[k][i];
        assert.equal(Number.isNaN(x), Number.isNaN(r));
        if (!Number.isNaN(x)) {
          cut = Math.max(cut, Math.abs(r - x) / (1 + Math.abs(r)));
        }
      }
    }
    points++;
  }
  if (g.value_exception) {
    spreadExcepted = Math.max(spreadExcepted, groupSpread);
  } else {
    spread = Math.max(spread, groupSpread);
  }
}
console.log(JSON.stringify({ program: prefix, groups: groups.length, points,
  spread, grad, rel, cut, oracle, spreadExcepted, gradExcepted }));
assert.ok(spread < 1e-9 && grad < 5e-7 && rel < 2e-7 && cut <= 1e-10 &&
  oracle <= 1e-10);
