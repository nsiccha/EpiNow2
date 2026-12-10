// R-free browser and Node input builder for EpiNow2's @rkppl `estimate_infections`
// model (`inst/dev/rk/generated/primary.jl`), backed by EpiNow2's compiled
// WebAssembly data-preparation kernels (`epinow2_prepare.wasm`, built from
// `inst/dev/rk/generated/prepare_data.jl` and `primary.jl`).
//
// Zero special-function or statistical equation code is duplicated in JavaScript:
// - Fixed parametric delay PMFs call `@kernel parametric_delay_pmf` (`primary.jl`)
// - Truncated / untruncated prior quantiles call `@kernel truncated_prior_quantiles`
// - Riutort-Mayol (2023) HSGP `(M, L)` settings call `@kernel gp_basis_settings`
//
// Also provides the single shared `csvToEpiNow2Obs(csvText, options)` parser implementing
// the `epinow2_obs` multi-day reporting accumulation and cumulative-vs-24h
// harmonisation-break contract, plus `prepareInputs(...)` for compiled
// WebAssembly model runners.

import { bind as bindPrepare } from "./epinow2_prepare.bindings.mjs";

const INF = Infinity;
let prepareRk = null;

/**
 * Asynchronously loads and binds `epinow2_prepare.wasm` (recommended at Web Worker
 * startup in browsers; also works in Node). Subsequent calls return the cached
 * bound module.
 */
export async function loadPrepareWasm({ wasmUrl = null, wasmBytes = null } = {}) {
  if (prepareRk) return prepareRk;
  let bytes = wasmBytes;
  if (!bytes) {
    const resolved = wasmUrl
      ? new URL(wasmUrl, import.meta.url)
      : new URL("./epinow2_prepare.wasm", import.meta.url);
    if (resolved.protocol === "file:") {
      const { readFile } = await import("node:fs/promises");
      bytes = new Uint8Array(await readFile(resolved));
    } else {
      const resp = await fetch(resolved);
      if (!resp.ok) {
        throw new Error(`Failed to fetch ${resolved.href}: ${resp.status} ${resp.statusText}`);
      }
      bytes = new Uint8Array(await resp.arrayBuffer());
    }
  }
  const { instance } = await WebAssembly.instantiate(bytes, {});
  prepareRk = bindPrepare(instance.exports);
  return prepareRk;
}

function getPrepareRk() {
  if (prepareRk) return prepareRk;
  if (typeof process !== "undefined" && typeof process.getBuiltinModule === "function") {
    const fs = process.getBuiltinModule("node:fs");
    const wasmPath = new URL("./epinow2_prepare.wasm", import.meta.url);
    const bytes = fs.readFileSync(wasmPath);
    const mod = new WebAssembly.Module(bytes);
    const instance = new WebAssembly.Instance(mod, {});
    prepareRk = bindPrepare(instance.exports);
    return prepareRk;
  }
  throw new Error(
    "epinow2_prepare.wasm is not loaded yet; call `await loadPrepareWasm()` before preparing parametric delays or GP basis settings in the browser",
  );
}

// --- Thin wrappers over EpiNow2's compiled @kernel wasm entries ---

/**
 * Primary-censored discrete PMF on lags `0 .. n-1` via `@kernel parametric_delay_pmf`
 * (or `shifted_parametric_delay_pmf` when `shift !== 0`) in `primary.jl`
 * (`distCode`: 1 = lognormal, 2 = gamma, 3 = weibull).
 */
export function discretisePrimaryCensored(distCode, a, b, n, shift = 0) {
  const bins = Math.round(n);
  if (bins <= 1) return [1.0];
  const rk = getPrepareRk();
  const sh = Math.round(shift || 0);
  // In primary.jl, `parametric_delay_pmf` returns `delay_max + 1` bins (0 .. delay_max),
  // whereas R's `distspec::discretise` with `max = n` produces `n` bins (0 .. n - 1).
  const out = sh !== 0
    ? rk.shifted_parametric_delay_pmf({
      delay_params: Float64Array.of(a, b),
      delay_max: [bins - 1],
      delay_dist: [distCode],
      delay_params_groups: [1, 3],
      delay_shift: [sh],
    })
    : rk.parametric_delay_pmf({
      delay_params: Float64Array.of(a, b),
      delay_max: [bins - 1],
      delay_dist: [distCode],
      delay_params_groups: [1, 3],
    });
  return Array.from(out);
}

/**
 * Quantiles of a prior truncated to `(0, upper]` via `@kernel truncated_prior_quantiles`
 * in `prepare_data.jl` (`distCode`: 0 = lognormal, 1 = gamma, 2 = normal).
 */
export function truncatedPriorQuantiles(distCode, p1, p2, upper, probs) {
  const rk = getPrepareRk();
  const out = rk.truncated_prior_quantiles({
    dist_code: distCode,
    p1: Number(p1),
    p2: Number(p2),
    upper: Number.isFinite(upper) ? Number(upper) : INF,
    probs: Float64Array.from(probs, Number),
  });
  return Array.from(out);
}

// --- Distribution constructors matching distspec / EpiNow2 ---

export function Fixed(value) {
  return { kind: "dist_spec", dist: "fixed", value: Number(value), max: Number(value) };
}

export function Normal({ mean = 0, sd = 1, max = INF } = {}) {
  return { kind: "dist_spec", dist: "normal", params: { mean, sd }, max };
}

export function LogNormal({ mean, sd, meanlog, sdlog, max = INF, shift = 0, priorLog = false, priorCorr = 0 } = {}) {
  if (meanlog === undefined || sdlog === undefined) {
    if (mean === undefined || sd === undefined) {
      throw new Error("LogNormal requires either (meanlog, sdlog) or (mean, sd)");
    }
    const s2 = Math.log(1 + (sd * sd) / (mean * mean));
    sdlog = Math.sqrt(s2);
    meanlog = Math.log(mean) - 0.5 * s2;
  }
  return { kind: "dist_spec", dist: "lognormal", params: { meanlog, sdlog }, max, shift, priorLog, priorCorr };
}

export function Gamma({ mean, sd, shape, rate, scale, max = INF, shift = 0, priorLog = false, priorCorr = 0 } = {}) {
  if (shape === undefined || (rate === undefined && scale === undefined)) {
    if (mean === undefined || sd === undefined) {
      throw new Error("Gamma requires either (shape, rate/scale) or (mean, sd)");
    }
    shape = (mean * mean) / (sd * sd);
    rate = mean / (sd * sd);
  } else if (rate === undefined) {
    rate = 1 / scale;
  }
  return { kind: "dist_spec", dist: "gamma", params: { shape, rate }, max, shift, priorLog, priorCorr };
}

export function Weibull({ shape, scale, max = INF, shift = 0, priorLog = false, priorCorr = 0 } = {}) {
  return { kind: "dist_spec", dist: "weibull", params: { shape, scale }, max, shift, priorLog, priorCorr };
}

export function NonParametric(pmf, { alpha = null } = {}) {
  const arr = Array.from(pmf, Number);
  return {
    kind: "dist_spec",
    dist: "nonparametric",
    pmf: arr,
    alpha: alpha ? Array.from(alpha, Number) : null,
    max: arr.length - 1,
  };
}

export function convolveSpecs(...specs) {
  const flat = [];
  for (const s of specs) {
    if (!s) continue;
    if (s.kind === "multi_dist_spec") flat.push(...s.components);
    else flat.push(s);
  }
  if (flat.length === 1) return flat[0];
  return { kind: "multi_dist_spec", components: flat };
}

function paramMean(p) {
  return typeof p === "number" ? p : Number(p.params.mean);
}

function paramSd(p) {
  return typeof p === "number" ? 0 : Number(p.params.sd);
}

function isParamUncertain(spec) {
  if (spec.dist === "nonparametric") return Array.isArray(spec.alpha);
  if (spec.dist === "fixed") return false;
  return Object.values(spec.params || {}).some((v) => typeof v === "object" && v !== null);
}

function distCodeAndParams(spec) {
  if (spec.dist === "lognormal") {
    return { code: 0, p1: paramMean(spec.params.meanlog), p2: paramMean(spec.params.sdlog) };
  }
  if (spec.dist === "gamma") {
    return { code: 1, p1: paramMean(spec.params.shape), p2: paramMean(spec.params.rate) };
  }
  if (spec.dist === "normal") {
    return { code: 2, p1: paramMean(spec.params.mean), p2: paramMean(spec.params.sd) };
  }
  throw new Error(`Unsupported prior distribution family: ${spec.dist}`);
}

function untruncatedQuantile(spec, p) {
  if (spec.dist === "weibull") {
    const a = paramMean(spec.params.shape);
    const b = paramMean(spec.params.scale);
    return b * Math.pow(-Math.log(1 - p), 1 / a);
  }
  const { code, p1, p2 } = distCodeAndParams(spec);
  return truncatedPriorQuantiles(code, p1, p2, INF, [p])[0];
}

export function gpLsQuantiles(ls, probs = [0.05, 0.95]) {
  const { code, p1, p2 } = distCodeAndParams(ls);
  const upper = Number.isFinite(ls.max) ? Number(ls.max) : INF;
  return truncatedPriorQuantiles(code, p1, p2, upper, probs);
}

function distMeanIgnoreUncertainty(spec) {
  if (!spec) return 0;
  if (spec.kind === "multi_dist_spec") {
    return spec.components.reduce((acc, c) => acc + distMeanIgnoreUncertainty(c), 0);
  }
  if (spec.dist === "fixed") return spec.value;
  if (spec.dist === "nonparametric") {
    return spec.pmf.reduce((acc, p, i) => acc + p * i, 0);
  }
  if (spec.dist === "lognormal") {
    const mu = spec.priorLog ? Math.exp(paramMean(spec.params.meanlog)) : paramMean(spec.params.meanlog);
    const sig = spec.priorLog ? Math.exp(paramMean(spec.params.sdlog)) : paramMean(spec.params.sdlog);
    const pmf = Number.isFinite(spec.max)
      ? discretisePrimaryCensored(1, mu, sig, Math.round(spec.max), spec.shift || 0)
      : null;
    return pmf ? pmf.reduce((acc, p, i) => acc + p * i, 0) : Math.exp(mu + 0.5 * sig * sig) + (spec.shift || 0);
  }
  if (spec.dist === "gamma") {
    const a = spec.priorLog ? Math.exp(paramMean(spec.params.shape)) : paramMean(spec.params.shape);
    const b = spec.priorLog ? Math.exp(paramMean(spec.params.rate)) : paramMean(spec.params.rate);
    const pmf = Number.isFinite(spec.max)
      ? discretisePrimaryCensored(2, a, b, Math.round(spec.max), spec.shift || 0)
      : null;
    return pmf ? pmf.reduce((acc, p, i) => acc + p * i, 0) : a / b + (spec.shift || 0);
  }
  if (spec.dist === "weibull") {
    const a = spec.priorLog ? Math.exp(paramMean(spec.params.shape)) : paramMean(spec.params.shape);
    const b = spec.priorLog ? Math.exp(paramMean(spec.params.scale)) : paramMean(spec.params.scale);
    const maxBins = Number.isFinite(spec.max)
      ? Math.round(spec.max)
      : Math.max(1, Math.ceil(untruncatedQuantile(spec, 0.9999)));
    const pmf = discretisePrimaryCensored(3, a, b, maxBins, spec.shift || 0);
    return pmf.reduce((acc, p, i) => acc + p * i, 0);
  }
  if (spec.dist === "normal") return paramMean(spec.params.mean);
  return 0;
}

function distStdUnbounded(spec) {
  if (spec.dist === "fixed") return 0;
  if (spec.dist === "normal") return paramMean(spec.params.sd);
  if (spec.dist === "lognormal") {
    const mu = paramMean(spec.params.meanlog);
    const s2 = Math.pow(paramMean(spec.params.sdlog), 2);
    return Math.sqrt((Math.exp(s2) - 1) * Math.exp(2 * mu + s2));
  }
  if (spec.dist === "gamma") {
    const a = paramMean(spec.params.shape);
    const b = paramMean(spec.params.rate);
    return Math.sqrt(a) / b;
  }
  return 0.1;
}

function distMeanUnbounded(spec) {
  if (spec.dist === "fixed") return spec.value;
  if (spec.dist === "normal") return paramMean(spec.params.mean);
  if (spec.dist === "lognormal") {
    const mu = paramMean(spec.params.meanlog);
    const s2 = Math.pow(paramMean(spec.params.sdlog), 2);
    return Math.exp(mu + 0.5 * s2);
  }
  if (spec.dist === "gamma") {
    return paramMean(spec.params.shape) / paramMean(spec.params.rate);
  }
  return 1.0;
}

function distMaxTotal(spec) {
  if (spec.kind === "multi_dist_spec") {
    return spec.components.reduce((acc, c) => acc + distMaxTotal(c), 0);
  }
  return Number(spec.max || 0);
}

function applyDefaultCdfMaxSingle(spec, defaultCdfMax) {
  if (spec.dist === "fixed" || spec.dist === "nonparametric" || Number.isFinite(spec.max)) {
    return spec;
  }
  const q = Math.ceil(untruncatedQuantile(spec, defaultCdfMax));
  return { ...spec, max: Math.max(1, q) };
}

function applyDefaultCdfMax(spec, defaultCdfMax) {
  if (spec.kind === "multi_dist_spec") {
    return {
      ...spec,
      components: spec.components.map((c) => applyDefaultCdfMaxSingle(c, defaultCdfMax)),
    };
  }
  return applyDefaultCdfMaxSingle(spec, defaultCdfMax);
}

// --- Option constructors matching R/opts.R ---

// R's check_generation_time(): the renewal equation has no zero generation
// time, so a nonparametric generation time with mass at lag 0 (at its prior
// mean, for an estimated one) is refused, unless another component is not
// nonparametric.
function checkGenerationTime(spec) {
  const components = spec.kind === "multi_dist_spec" ? spec.components : [spec];
  const nonzeroFirst = components.map((c) =>
    c.dist === "nonparametric" && (c.alpha ? c.alpha[0] : c.pmf[0]) > 0,
  );
  if (nonzeroFirst.every(Boolean)) {
    throw new RangeError(
      "Nonparametric generation times must have zero as first element: zero generation times are not supported by the model.",
    );
  }
}

export function gtOpts(dist = Fixed(1), { defaultCdfMax = 0.999, weightPrior = true } = {}) {
  const spec = applyDefaultCdfMax(dist, defaultCdfMax);
  checkGenerationTime(spec);
  return { optType: "gt_opts", spec, weightPrior };
}

export function delayOpts(dist = Fixed(0), { defaultCdfMax = 0.999, weightPrior = true } = {}) {
  return {
    optType: "delay_opts",
    spec: dist === null ? null : applyDefaultCdfMax(dist, defaultCdfMax),
    weightPrior,
  };
}

export function truncOpts(dist = Fixed(0), { defaultCdfMax = 0.999, weightPrior = false } = {}) {
  return {
    optType: "trunc_opts",
    spec: dist === null ? null : applyDefaultCdfMax(dist, defaultCdfMax),
    weightPrior,
  };
}

export function rtOpts({
  prior = LogNormal({ mean: 1, sd: 1 }),
  useRt = true,
  rw = 0,
  useBreakpoints = true,
  future = "latest",
  gpOn = "R_t-1",
  pop = Fixed(0),
  popPeriod = "forecast",
  popFloor = 1.0,
  growthMethod = "infections",
} = {}) {
  return {
    optType: "rt_opts",
    prior,
    useRt,
    rw,
    useBreakpoints: rw > 0 ? true : useBreakpoints,
    future,
    gpOn,
    pop,
    popPeriod,
    popFloor,
    growthMethod,
  };
}

export function gpOpts({
  basisProp = null,
  boundaryScale = null,
  ls = LogNormal({ mean: 21, sd: 7, max: 60 }),
  alpha = Normal({ mean: 0, sd: 0.01 }),
  kernel = "matern",
  maternOrder = 1.5,
  w0 = 1.0,
} = {}) {
  if (kernel === "se") maternOrder = INF;
  else if (kernel === "ou") maternOrder = 0.5;
  return { optType: "gp_opts", basisProp, boundaryScale, ls, alpha, kernel, maternOrder, w0 };
}

export function obsOpts({
  family = "negbin",
  dispersion = Normal({ mean: 0, sd: 0.25 }),
  weight = 1.0,
  weekEffect = true,
  weekLength = 7,
  scale = Fixed(1),
} = {}) {
  return {
    optType: "obs_opts",
    family,
    dispersion: family === "negbin" ? dispersion : null,
    weight,
    weekEffect,
    weekLength,
    scale,
  };
}

export function backcalcOpts({ prior = "reports", priorWindow = 14, rtWindow = 1 } = {}) {
  return { optType: "backcalc_opts", prior, priorWindow, rtWindow };
}

export function forecastOpts({ horizon = 7, accumulate = null } = {}) {
  return { optType: "forecast_opts", horizon, accumulate };
}

// --- Delay flattening and primary.jl layout (R/create.R create_stan_delays) ---

function discretiseFixedComponent(comp) {
  if (comp.dist === "nonparametric") return comp;
  if (comp.dist === "fixed") {
    const v = Math.max(0, Math.round(comp.value));
    const pmf = new Array(v + 1).fill(0);
    pmf[v] = 1.0;
    return NonParametric(pmf);
  }
  if (isParamUncertain(comp)) return comp;
  const n = Math.max(1, Math.round(comp.max));
  const sh = comp.shift || 0;
  if (comp.dist === "lognormal") {
    return NonParametric(
      discretisePrimaryCensored(1, paramMean(comp.params.meanlog), paramMean(comp.params.sdlog), n, sh),
    );
  }
  if (comp.dist === "gamma") {
    return NonParametric(
      discretisePrimaryCensored(2, paramMean(comp.params.shape), paramMean(comp.params.rate), n, sh),
    );
  }
  if (comp.dist === "weibull") {
    return NonParametric(
      discretisePrimaryCensored(3, paramMean(comp.params.shape), paramMean(comp.params.scale), n, sh),
    );
  }
  throw new Error(`Unsupported delay distribution: ${comp.dist}`);
}

function flattenAndDiscretiseDelayOpt(opt) {
  if (!opt || opt.spec === null) {
    return { components: [], weightPrior: Boolean(opt?.weightPrior) };
  }
  const raw = opt.spec.kind === "multi_dist_spec" ? opt.spec.components : [opt.spec];
  const disc = raw.map(discretiseFixedComponent);
  const collapsed = [];
  for (const c of disc) {
    const prev = collapsed[collapsed.length - 1];
    if (
      prev &&
      prev.dist === "nonparametric" &&
      !prev.alpha &&
      c.dist === "nonparametric" &&
      !c.alpha
    ) {
      const conv = new Array(prev.pmf.length + c.pmf.length - 1).fill(0);
      for (let i = 0; i < prev.pmf.length; i++) {
        for (let j = 0; j < c.pmf.length; j++) {
          conv[i + j] += prev.pmf[i] * c.pmf[j];
        }
      }
      collapsed[collapsed.length - 1] = NonParametric(conv);
    } else {
      collapsed.push(c);
    }
  }
  return { components: collapsed, weightPrior: Boolean(opt.weightPrior) };
}

function buildDelaysBlock(namedOpts, timePoints) {
  const entries = [
    ["generation_time", flattenAndDiscretiseDelayOpt(namedOpts.generation_time)],
    ["reporting", flattenAndDiscretiseDelayOpt(namedOpts.reporting)],
    ["truncation", flattenAndDiscretiseDelayOpt(namedOpts.truncation)],
  ];
  const delayIds = {};
  let activeTypeCount = 0;
  const typeCounts = [];
  const flat = [];
  for (const [name, entry] of entries) {
    const nComp = entry.components.length;
    if (nComp > 0) {
      activeTypeCount += 1;
      delayIds[`delay_id_${name}`] = activeTypeCount;
      typeCounts.push(nComp);
      for (const comp of entry.components) {
        flat.push({ comp, weightPrior: entry.weightPrior });
      }
    } else {
      delayIds[`delay_id_${name}`] = 0;
    }
  }

  const delayTypesGroups = [1];
  for (const c of typeCounts) {
    delayTypesGroups.push(delayTypesGroups[delayTypesGroups.length - 1] + c);
  }

  const delayTypesP = [];
  const delayTypesId = [];
  const delayNpPmf = [];
  const delayNpPmfGroups = [1];
  const delayNpEstAlpha = [];
  const delayNpEstPos = [];
  const delayNpEstGroups = [1];

  const delayMax = [];
  const delayDist = [];
  const delayParamsMean = [];
  const delayParamsSd = [];
  const delayParamsLower = [];
  const delayParamsGroups = [1];
  const delayWeight = [];
  const delayShiftRaw = [];
  const delayPriorLogRaw = [];
  const delayPriorCorrRaw = [];

  let pIdx = 0;
  let npIdx = 0;

  for (const { comp, weightPrior } of flat) {
    if (comp.dist === "nonparametric") {
      npIdx += 1;
      delayTypesP.push(0);
      delayTypesId.push(npIdx);
      const pmfStart = delayNpPmfGroups[delayNpPmfGroups.length - 1];
      let pmf = comp.pmf;
      if (comp.alpha) {
        const sumA = comp.alpha.reduce((a, b) => a + b, 0);
        pmf = comp.alpha.map((a) => (sumA > 0 ? a / sumA : 0));
        let posCount = 0;
        for (let j = 0; j < comp.alpha.length; j++) {
          if (comp.alpha[j] > 0) {
            delayNpEstAlpha.push(comp.alpha[j]);
            delayNpEstPos.push(pmfStart + j);
            posCount += 1;
          }
        }
        if (posCount > 0) {
          delayNpEstGroups.push(delayNpEstGroups[delayNpEstGroups.length - 1] + posCount);
        }
      }
      delayNpPmf.push(...pmf);
      delayNpPmfGroups.push(pmfStart + pmf.length);
    } else {
      pIdx += 1;
      delayTypesP.push(1);
      delayTypesId.push(pIdx);
      delayMax.push(Math.round(comp.max));
      let code;
      let paramList;
      let lowers;
      if (comp.dist === "lognormal") {
        code = 1;
        paramList = [comp.params.meanlog, comp.params.sdlog];
        lowers = [-INF, 0];
      } else if (comp.dist === "gamma") {
        code = 2;
        paramList = [comp.params.shape, comp.params.rate];
        lowers = [0, 0];
      } else if (comp.dist === "weibull") {
        code = 3;
        paramList = [comp.params.shape, comp.params.scale];
        lowers = [0, 0];
      } else {
        throw new Error(`Unsupported parametric delay dist: ${comp.dist}`);
      }
      delayDist.push(code);
      for (let k = 0; k < paramList.length; k++) {
        delayParamsMean.push(paramMean(paramList[k]));
        delayParamsSd.push(paramSd(paramList[k]));
        delayParamsLower.push(lowers[k]);
      }
      delayParamsGroups.push(delayParamsGroups[delayParamsGroups.length - 1] + paramList.length);
      delayWeight.push(weightPrior ? timePoints : 1);
      delayShiftRaw.push(Math.round(comp.shift || 0));
      delayPriorLogRaw.push(comp.priorLog ? 1 : 0);
      delayPriorCorrRaw.push(Number(comp.priorCorr || 0));
    }
  }

  const delayShift = delayShiftRaw.some((s) => s !== 0) ? delayShiftRaw : [];
  const hasPriorLog = delayPriorLogRaw.some((f) => f !== 0);
  const delayPriorLog = hasPriorLog ? delayPriorLogRaw : [];
  const delayPriorCorr = hasPriorLog ? delayPriorCorrRaw : [];

  // Upstream R/create.R keeps one [1.0] sentinel in delay_np_pmf when all delays are parametric or empty
  if (delayNpPmf.length === 0) {
    delayNpPmf.push(1.0);
    delayNpPmfGroups.push(2);
  }

  return {
    ...delayIds,
    delay_types_groups: delayTypesGroups,
    delay_types_id: delayTypesId,
    delay_types_p: delayTypesP,
    delay_np_pmf: delayNpPmf,
    delay_np_pmf_groups: delayNpPmfGroups,
    delay_np_est_groups: delayNpEstGroups,
    delay_np_est_alpha: delayNpEstAlpha,
    delay_np_est_pos: delayNpEstPos,
    delay_max: delayMax,
    delay_dist: delayDist,
    delay_params_lower: delayParamsLower,
    delay_params_mean: delayParamsMean,
    delay_params_sd: delayParamsSd,
    delay_params_groups: delayParamsGroups,
    delay_weight: delayWeight,
    delay_shift: delayShift,
    delay_prior_log: delayPriorLog,
    delay_prior_corr: delayPriorCorr,
  };
}

// --- Date helpers (UTC ISO YYYY-MM-DD, Monday = 1 .. Sunday = 7) ---

function parseIsoDateUtc(iso) {
  if (!/^\d{4}-\d{2}-\d{2}$/.test(iso ?? "")) {
    throw new Error(`Date "${iso}" is not YYYY-MM-DD`);
  }
  const [y, m, d] = iso.split("-").map(Number);
  const ms = Date.UTC(y, m - 1, d);
  if (Number.isNaN(ms) || formatIsoDateUtc(ms) !== iso) {
    throw new Error(`Invalid calendar date "${iso}"`);
  }
  return ms;
}

function formatIsoDateUtc(ms) {
  const dt = new Date(ms);
  const y = dt.getUTCFullYear();
  const m = String(dt.getUTCMonth() + 1).padStart(2, "0");
  const d = String(dt.getUTCDate()).padStart(2, "0");
  return `${y}-${m}-${d}`;
}

function addDaysIso(iso, days) {
  return formatIsoDateUtc(parseIsoDateUtc(iso) + days * 86400000);
}

function dayDiffIso(a, b) {
  return Math.round((parseIsoDateUtc(b) - parseIsoDateUtc(a)) / 86400000);
}

function addDayOfWeek(isoDates, weekEffect) {
  if (weekEffect === 7) {
    return isoDates.map((iso) => {
      const jsDay = new Date(parseIsoDateUtc(iso)).getUTCDay();
      return jsDay === 0 ? 7 : jsDay;
    });
  }
  const minMs = parseIsoDateUtc(isoDates[0]);
  return isoDates.map((iso) => {
    const rem = Math.round((parseIsoDateUtc(iso) - minMs) / 86400000) % weekEffect;
    return rem === 0 ? weekEffect : rem;
  });
}

// --- Shared `csvToEpiNow2Obs` (`epinow2_obs` multi-day & cumulative series parser) ---

const CSV_DELIMITER_NAMES = { ",": "comma", ";": "semicolon", "\t": "tab" };
const DATE_ORDER_NAMES = {
  ymd: "year-month-day",
  dmy: "day/month/year",
  mdy: "month/day/year",
};

// Column aliases, compared after `normaliseCsvHeader` (case, accents, spaces
// and hyphens ignored); the first alias present in the header wins.
const DATE_HEADERS = ["date", "report_date", "day", "jour", "date_rapport", "date_notification"];
const COUNT_HEADERS = [
  "confirm",
  "cases",
  "count",
  "confirmed",
  "new_confirmed_24h",
  "new_cases",
  "cases_24h",
  "cas_confirmes",
  "confirmes",
  "nouveaux_cas_confirmes",
  "nouveaux_cas",
  "cas",
];
const CUMULATIVE_HEADERS = [
  "cumulative_confirmed",
  "cum_confirmed",
  "confirmed_cum",
  "cumulative",
  "total_cases",
  "cases_cum",
  "cumul_confirmes",
  "cas_confirmes_cumules",
  "cas_cumules",
  "cumul_cas",
  "cumul",
  "total_cas",
];

const YEAR_FIRST_DATE = /^(\d{4})([-/.])(\d{1,2})\2(\d{1,2})$/;
const YEAR_LAST_DATE = /^(\d{1,2})([-/.])(\d{1,2})\2(\d{4})$/;
// Spreadsheet and ISO date-time cells keep only their calendar date.
const TIME_OF_DAY = /[ T]\d{1,2}:\d{2}(?::\d{2}(?:\.\d+)?)?(?:Z|[+-]\d{2}:?\d{2})?$/;
// Thousands grouped with a space, no-break space or narrow no-break space, as
// French-locale spreadsheets write them.
const SPACE_GROUPED = /^\d{1,3}(?:[   ]\d{3})+(?:[.,]\d+)?$/;
const DOT_GROUPED = /^\d{1,3}(?:\.\d{3})+$/;

function normaliseCsvHeader(name) {
  return name
    .normalize("NFD")
    .replace(/[̀-ͯ]/g, "")
    .toLowerCase()
    .trim()
    .replace(/[\s-]+/g, "_");
}

// Splits one CSV record, honouring double-quoted fields (`""` is a literal quote).
function splitCsvLine(line, delimiter) {
  const fields = [];
  let field = "";
  let quoted = false;
  for (let i = 0; i < line.length; i++) {
    const c = line[i];
    if (quoted) {
      if (c !== '"') {
        field += c;
      } else if (line[i + 1] === '"') {
        field += '"';
        i++;
      } else {
        quoted = false;
      }
    } else if (c === '"') {
      quoted = true;
    } else if (c === delimiter) {
      fields.push(field.trim());
      field = "";
    } else {
      field += c;
    }
  }
  fields.push(field.trim());
  return fields;
}

// The candidate splitting the header into the most columns; ties keep the
// earlier candidate.
function sniffCsvDelimiter(header) {
  let best = ",";
  let bestColumns = 1;
  for (const d of [",", ";", "\t"]) {
    const n = splitCsvLine(header, d).length;
    if (n > bestColumns) {
      best = d;
      bestColumns = n;
    }
  }
  return best;
}

function splitCsvDate(raw) {
  const s = raw.replace(TIME_OF_DAY, "");
  let m = YEAR_FIRST_DATE.exec(s);
  if (m) return { y: Number(m[1]), m: Number(m[3]), d: Number(m[4]) };
  m = YEAR_LAST_DATE.exec(s);
  if (m) return { y: Number(m[4]), a: Number(m[1]), b: Number(m[3]) };
  return null;
}

// Day/month order of the year-last dates: the caller's `dateOrder`, else the
// order any field above 12 proves. An order the data cannot prove is refused,
// because reading 01/11 as 11 January instead of 1 November moves the series
// by months without any other sign.
function resolveDateOrder(rows, dateOrder) {
  const yearLast = rows.filter((r) => r.parts.a !== undefined);
  if (yearLast.length === 0) return "ymd";
  if (dateOrder) return dateOrder;
  const dayFirst = yearLast.find((r) => r.parts.a > 12);
  const monthFirst = yearLast.find((r) => r.parts.b > 12);
  if (dayFirst && monthFirst) {
    throw new Error(
      `dates mix day/month/year (row ${dayFirst.lineNo}: "${dayFirst.rawDate}") ` +
        `and month/day/year (row ${monthFirst.lineNo}: "${monthFirst.rawDate}")`,
    );
  }
  if (dayFirst) return "dmy";
  if (monthFirst) return "mdy";
  const err = new Error(
    `every date (such as "${yearLast[0].rawDate}") reads as both day/month/year and ` +
      `month/day/year; say which with { dateOrder: "dmy" } (day/month) or ` +
      `{ dateOrder: "mdy" } (month/day)`,
  );
  err.code = "ambiguous_date_order";
  throw err;
}

function csvDateToIso({ parts, rawDate, lineNo }, order) {
  let { y, m, d } = parts;
  if (parts.a !== undefined) {
    [d, m] = order === "dmy" ? [parts.a, parts.b] : [parts.b, parts.a];
  }
  const iso = `${y}-${String(m).padStart(2, "0")}-${String(d).padStart(2, "0")}`;
  try {
    parseIsoDateUtc(iso);
  } catch {
    throw new Error(
      `row ${lineNo}: date "${rawDate}" is not a calendar date when read as ` +
        DATE_ORDER_NAMES[order],
    );
  }
  return iso;
}

// The spreadsheet-export reading both CSV parsers share: options checked, a
// byte-order mark, blank and `#` lines and an Excel `sep=` line dropped, the
// delimiter taken or sniffed, the header split and normalised. `col(names)`
// is the index of the first alias present in the header.
function readCsvTable(csvText, { delimiter: delimiterOption = null, dateOrder = null } = {}) {
  if (dateOrder !== null && dateOrder !== "dmy" && dateOrder !== "mdy") {
    throw new Error(`dateOrder must be "dmy" or "mdy", got ${JSON.stringify(dateOrder)}`);
  }
  const oneChar = typeof delimiterOption === "string" && delimiterOption.length === 1;
  if (delimiterOption !== null && !oneChar) {
    throw new Error(`delimiter must be one character, got ${JSON.stringify(delimiterOption)}`);
  }
  const lines = String(csvText ?? "")
    .replace(/^﻿/, "")
    .split(/\r?\n/)
    .map((text, i) => ({ text, lineNo: i + 1 }))
    .filter(({ text }) => text.trim() && !text.trim().startsWith("#"));
  const sepLine = lines.length > 0 ? /^sep=(.)$/i.exec(lines[0].text.replace(/ +$/, "")) : null;
  if (sepLine) lines.shift();
  if (lines.length < 2) {
    throw new Error("need a header line and at least one row");
  }
  const delimiter = delimiterOption ?? sepLine?.[1] ?? sniffCsvDelimiter(lines[0].text);
  const delimiterName = CSV_DELIMITER_NAMES[delimiter] ?? `"${delimiter}"`;
  const decimalSeparator = delimiter === ";" ? "," : ".";
  const headRaw = splitCsvLine(lines[0].text, delimiter);
  const head = headRaw.map(normaliseCsvHeader);
  const col = (names) => names.map((n) => head.indexOf(n)).find((i) => i >= 0);
  return { rows: lines.slice(1), delimiter, delimiterName, decimalSeparator, headRaw, col };
}

// One numeric cell: `null` when blank or `NA`; thousands grouped with spaces
// accepted; in a `;`-separated file `,` is the decimal separator and
// `.`-grouped thousands are refused as ambiguous. Throws on anything that is
// not a non-negative number.
function csvNumber(raw, { decimalSeparator, delimiterName }, lineNo, what) {
  if (raw === "" || /^na$/i.test(raw)) return null;
  let s = SPACE_GROUPED.test(raw) ? raw.replace(/[   ]/g, "") : raw;
  if (decimalSeparator === ",") {
    if (DOT_GROUPED.test(s)) {
      throw new Error(
        `row ${lineNo}: ${what} "${raw}" is ambiguous in a ${delimiterName}-separated file ` +
          `("." may group thousands); write it without a thousands separator`,
      );
    }
    s = s.replace(",", ".");
  }
  const x = Number(s);
  if (!Number.isFinite(x) || x < 0) {
    throw new Error(`row ${lineNo}: ${what} "${raw}" is not a non-negative number`);
  }
  return x;
}

/**
 * Parses a case-count CSV into the `epinow2_obs` observation contract
 * (`{ dates, t_length, case_times, cases, accumulate, any_accumulate,
 * accumulate_span, raw_cum_steps, harmonisation_breaks, detected }`):
 *
 * - Daily series (`confirm` / `cases` / `count` / `confirmed` / `new_confirmed_24h` /
 *   `new_cases`, or French `cas_confirmes` / `confirmes` / `nouveaux_cas` / `cas`):
 *   blank / `NA` cells or omitted calendar dates mark unreported days
 *   (`accumulate[t - 1] = 1`), rolling their modelled reports into the next report.
 * - Cumulative series (`cumulative_confirmed` / `cum_confirmed` / `confirmed_cum` /
 *   `cumulative`, or French `cumul_confirmes` / `cas_cumules` / `cumul_cas`, with
 *   optional printed 24h count):
 *   1. Single-day step (`gap === 1`) with a printed 24h count observes that count,
 *      recording any excess/deficit `step - obs` in `harmonisation_breaks`.
 *   2. Multi-day step (`gap > 1`) observes `step` unless a printed 24h count exceeds
 *      `step` (a downward cumulative correction), in which case it observes the
 *      printed count and records a `downward_correction` break.
 *   3. Step without a printed 24h count observes `max(0, step)`, recording a
 *      `downward_correction` break when `step < 0`.
 *   Conserves `cum_end - cum_baseline === sum(cases) + sum(harmonisation_backlog)`.
 *
 * Spreadsheet exports in other locales read as well:
 * - The delimiter (`,`, `;` or tab) is sniffed from the header, or taken from an
 *   Excel `sep=` first line or the `delimiter` option. Quoted fields and a UTF-8
 *   byte-order mark are accepted.
 * - Header names ignore case, accents, spaces and hyphens (`Cas confirmés`
 *   matches `cas_confirmes`).
 * - Dates are `YYYY-MM-DD` (or `/`, `.` separated), `DD/MM/YYYY` or `MM/DD/YYYY`
 *   (or `-`, `.` separated), optionally followed by a time of day. Day/month
 *   order is inferred from any field above 12; when no date proves it, the
 *   parser throws an error with `code === "ambiguous_date_order"` unless the
 *   `dateOrder` option (`"dmy"` or `"mdy"`) says which.
 * - In a `;`-separated file `,` is the decimal separator. Thousands grouped with
 *   spaces are accepted in any file; `.`-grouped thousands in a `;`-separated
 *   file are refused as ambiguous.
 *
 * `detected` records how the file was read: `{ delimiter, decimalSeparator,
 * dateOrder, columns: { date, count, cumulative }, summary }`, where `summary`
 * reads, for example, "semicolon-separated, day/month/year dates, decimal comma".
 */
export function csvToEpiNow2Obs(
  csvText,
  { source = "local", delimiter: delimiterOption = null, dateOrder = null } = {},
) {
  const table = readCsvTable(csvText, { delimiter: delimiterOption, dateOrder });
  const { delimiter, delimiterName, decimalSeparator, headRaw, col } = table;
  const di = col(DATE_HEADERS);
  const ci = col(COUNT_HEADERS);
  const ki = col(CUMULATIVE_HEADERS);
  if (di === undefined || (ci === undefined && ki === undefined)) {
    throw new Error(
      `columns found (read as ${delimiterName}-separated): ${headRaw.join(", ")}; need date and ` +
        `confirm (daily counts) or cumulative_confirmed (French: cas_confirmes or cumul_confirmes)`,
    );
  }

  const parseCell = (fields, idx, lineNo, what) => {
    const x = csvNumber(idx === undefined ? "" : (fields[idx] ?? ""), table, lineNo, what);
    return x === null ? null : Math.round(x);
  };

  const parsed = table.rows.map(({ text, lineNo }) => {
    const f = splitCsvLine(text, delimiter);
    const rawDate = f[di] ?? "";
    const parts = splitCsvDate(rawDate);
    if (parts === null) {
      throw new Error(
        `row ${lineNo}: date "${rawDate}" is not YYYY-MM-DD, DD/MM/YYYY or MM/DD/YYYY`,
      );
    }
    return {
      lineNo,
      rawDate,
      parts,
      count: parseCell(f, ci, lineNo, "count"),
      cum: parseCell(f, ki, lineNo, "cumulative count"),
    };
  });
  const order = resolveDateOrder(parsed, dateOrder);
  const rows = parsed
    .map((r) => ({ date: csvDateToIso(r, order), count: r.count, cum: r.cum }))
    .sort((a, b) => (a.date < b.date ? -1 : a.date > b.date ? 1 : 0));
  const detected = {
    delimiter,
    decimalSeparator,
    dateOrder: order,
    columns: {
      date: headRaw[di],
      count: ci === undefined ? null : headRaw[ci],
      cumulative: ki === undefined ? null : headRaw[ki],
    },
    summary:
      `${delimiterName}-separated, ${DATE_ORDER_NAMES[order]} dates` +
      (decimalSeparator === "," ? ", decimal comma" : ""),
  };

  const reports = [];
  const breaks = [];
  const raw_cum_steps = [];
  let first;

  if (ki === undefined) {
    for (const r of rows) {
      if (r.count !== null) reports.push([r.date, r.count]);
    }
    if (reports.length === 0) throw new Error("no counts in the file");
    // Unreported leading rows roll into the first reported count.
    first = rows[0].date;
  } else {
    let last = null;
    for (const r of rows) {
      if (r.cum === null) continue;
      if (last === null) {
        last = r;
        continue;
      }
      const gap = dayDiffIso(last.date, r.date);
      if (gap <= 0) {
        last = r;
        continue;
      }
      const step = r.cum - last.cum;
      let obs;
      if (gap === 1 && r.count !== null) {
        obs = r.count;
      } else if (r.count !== null && step < r.count) {
        obs = r.count;
      } else {
        obs = Math.max(0, step);
      }
      const backlog = step - obs;
      if (reports.length === 0) {
        // Grid begins on the day immediately after the cumulative baseline so
        // even a multi-day first interval rolls all gap days into reports[0].
        first = addDaysIso(last.date, 1);
      }
      reports.push([r.date, obs]);
      raw_cum_steps.push(step);
      if (backlog !== 0) {
        breaks.push({
          date: r.date,
          t: 0,
          gap_days: gap,
          cum_step: step,
          sitrep_new_24h: r.count,
          harmonisation_backlog: backlog,
          kind: backlog > 0 ? "backlog" : "downward_correction",
          source,
        });
      }
      last = r;
    }
    if (reports.length === 0) throw new Error("no cumulative intervals in the file");
  }

  const end = reports[reports.length - 1][0];
  const T = dayDiffIso(first, end) + 1;
  const dates = Array.from({ length: T }, (_, i) => addDaysIso(first, i));
  const accumulate = new Array(T).fill(1);
  const case_times = [];
  const cases = [];
  const accumulate_span = [];
  let prev = 0;

  for (const [date, count] of reports) {
    const t = dayDiffIso(first, date) + 1;
    accumulate[t - 1] = 0;
    case_times.push(t);
    cases.push(count);
    accumulate_span.push(t - prev);
    prev = t;
  }
  for (const b of breaks) {
    b.t = dayDiffIso(first, b.date) + 1;
  }

  const out = {
    dates,
    t_length: T,
    case_times,
    cases,
    accumulate,
    any_accumulate: accumulate.some((a) => a !== 0) ? 1 : 0,
    accumulate_span,
    harmonisation_breaks: breaks,
    detected,
  };
  if (raw_cum_steps.length > 0) out.raw_cum_steps = raw_cum_steps;
  return out;
}

// --- Line lists: `csvToLineList` and `lineListToDelayRows` (censored delays) ---

// Line-list column aliases, compared after `normaliseCsvHeader`; the first
// alias present in the header wins.
const ZONE_HEADERS = [
  "zone",
  "health_zone",
  "zone_de_sante",
  "zone_sante",
  "zs",
  "region",
  "location",
];
const PRIMARY_HEADERS = [
  "primary_date",
  "pdate_lwr",
  "onset_date",
  "date_onset",
  "date_of_onset",
  "symptom_onset",
  "onset",
  "date_debut_symptomes",
  "date_debut_des_symptomes",
  "date_de_debut_des_symptomes",
  "debut_symptomes",
  "date_debut",
];
const SECONDARY_HEADERS = [
  "secondary_date",
  "sdate_lwr",
  "notification_date",
  "date_notification",
  "date_de_notification",
  "report_date",
  "date_report",
  "date_rapport",
  "result_date",
  "date_result",
  "lab_result_date",
  "date_resultat",
  "confirmation_date",
  "date_confirmation",
];
const PWINDOW_HEADERS = ["pwindow", "primary_window", "fenetre_primaire"];
const SWINDOW_HEADERS = ["swindow", "secondary_window", "fenetre_secondaire"];
const OBS_DATE_HEADERS = [
  "obs_date",
  "observation_date",
  "date_observation",
  "date_d'observation",
  "date_d’observation",
];

// Why a line-list row is refused, in words a reader is shown.
export const LINE_LIST_REFUSALS = {
  missing_primary: "no primary event date",
  missing_secondary: "no secondary event date",
  missing_zone: "no zone",
  missing_obs_date: "no observation date",
  unreadable_date: "a date that is not a calendar date",
  unreadable_window: "a window that is not a positive number of days",
  secondary_before_primary: "secondary event before the primary event",
  after_observation: "secondary event window ending after the observation date",
};

/**
 * Reads a line list, one case per row, for a censored-delay fit: a primary
 * event date (such as symptom onset) and a secondary event date (such as
 * notification or a laboratory result), optionally a zone, the width of each
 * event's window in days and the observation date. The observation date is
 * epidist's `obs_date`: the end of observation, the first day the list does
 * not cover, so a list extracted at the end of day D has observation date
 * D + 1. Returns `{ rows, refused, detected }`:
 *
 * - `rows`: `{ lineNo, zone, primary, secondary, pwindow, swindow, obs_date }`
 *   per usable case, dates as ISO `YYYY-MM-DD`. `zone` is `null` without a
 *   zone column; a blank or `NA` zone cell is refused, as brms (and so
 *   epidist) drops rows with a missing model variable. Windows default to 1
 *   day (dates recorded to the day).
 *   Without an observation-date column every row takes the latest end of a
 *   secondary window in the list (`secondary + swindow`), epidist's default
 *   (`as_epidist_linelist_data`'s `obs_date = max(sdate_upr)`).
 * - `refused`: `{ lineNo, reason }` per row that cannot be used, `reason` a key
 *   of `LINE_LIST_REFUSALS`: a missing date or zone, an unreadable date or
 *   window, a secondary event before its primary event, or a secondary
 *   window ending after the observation date (outside what the observation
 *   could see).
 * - `detected`: how the file was read, as `csvToEpiNow2Obs` reports it, with
 *   `columns: { zone, primary, secondary, pwindow, swindow, obs_date }` (the
 *   header names found, `null` when absent) and `obsDate: { date, from }`
 *   (`from` is `"column"` or `"latest secondary window"`).
 *
 * The file is read with the same rules as `csvToEpiNow2Obs`: delimiter,
 * French-locale exports, header aliases ignoring case, accents, spaces and
 * hyphens (`Date début symptômes`, `Zone de santé`), and the day/month order
 * of every date column resolved together, throwing `ambiguous_date_order`
 * unless `dateOrder` says which.
 */
export function csvToLineList(csvText, { delimiter = null, dateOrder = null } = {}) {
  const table = readCsvTable(csvText, { delimiter, dateOrder });
  const { headRaw, col, delimiterName } = table;
  const zi = col(ZONE_HEADERS);
  const pi = col(PRIMARY_HEADERS);
  const si = col(SECONDARY_HEADERS);
  const pwi = col(PWINDOW_HEADERS);
  const swi = col(SWINDOW_HEADERS);
  const oi = col(OBS_DATE_HEADERS);
  if (pi === undefined || si === undefined) {
    throw new Error(
      `columns found (read as ${delimiterName}-separated): ${headRaw.join(", ")}; need a primary ` +
        `event date (onset_date or primary_date; French: date_debut_symptomes) and a secondary ` +
        `event date (notification_date, result_date or secondary_date; French: date_notification ` +
        `or date_resultat), and optionally zone (French: zone_de_sante), pwindow, swindow and obs_date`,
    );
  }

  const blank = (raw) => raw === "" || /^na$/i.test(raw);
  const dateCell = (f, idx, lineNo) => {
    const rawDate = idx === undefined ? "" : (f[idx] ?? "");
    if (blank(rawDate)) return { missing: true };
    const parts = splitCsvDate(rawDate);
    return parts === null ? { unreadable: true } : { parts, rawDate, lineNo };
  };
  const parsed = table.rows.map(({ text, lineNo }) => {
    const f = splitCsvLine(text, table.delimiter);
    return {
      lineNo,
      f,
      primary: dateCell(f, pi, lineNo),
      secondary: dateCell(f, si, lineNo),
      obs: oi === undefined ? null : dateCell(f, oi, lineNo),
    };
  });
  // One day/month order for every date of the file.
  const dated = parsed.flatMap((r) => [r.primary, r.secondary, r.obs].filter((d) => d?.parts));
  const order = resolveDateOrder(dated, dateOrder);
  const iso = (d) => {
    try {
      return csvDateToIso(d, order);
    } catch {
      return null;
    }
  };
  const windowDays = (f, idx, lineNo) => {
    const raw = idx === undefined ? "" : (f[idx] ?? "");
    if (blank(raw)) return 1;
    try {
      const x = csvNumber(raw, table, lineNo, "window");
      return x > 0 ? x : null;
    } catch {
      return null;
    }
  };

  const rows = [];
  const refused = [];
  for (const r of parsed) {
    const refuse = (reason) => refused.push({ lineNo: r.lineNo, reason });
    const zone = zi === undefined ? null : (r.f[zi] ?? "");
    if (r.primary.missing) { refuse("missing_primary"); continue; }
    if (r.secondary.missing) { refuse("missing_secondary"); continue; }
    if (zone !== null && blank(zone)) { refuse("missing_zone"); continue; }
    if (r.obs?.missing) { refuse("missing_obs_date"); continue; }
    const primary = r.primary.parts ? iso(r.primary) : null;
    const secondary = r.secondary.parts ? iso(r.secondary) : null;
    const obs_date = r.obs ? (r.obs.parts ? iso(r.obs) : null) : undefined;
    if (primary === null || secondary === null || obs_date === null) { refuse("unreadable_date"); continue; }
    const pwindow = windowDays(r.f, pwi, r.lineNo);
    const swindow = windowDays(r.f, swi, r.lineNo);
    if (pwindow === null || swindow === null) { refuse("unreadable_window"); continue; }
    if (secondary < primary) { refuse("secondary_before_primary"); continue; }
    rows.push({ lineNo: r.lineNo, zone, primary, secondary, pwindow, swindow, obs_date });
  }
  // epidist's default observation date: the latest end of a secondary window.
  const sEnd = (r) => parseIsoDateUtc(r.secondary) + r.swindow * 86400000;
  let obsDate;
  if (oi === undefined) {
    const latest = rows.reduce((m, r) => Math.max(m, sEnd(r)), -Infinity);
    const date = Number.isFinite(latest) ? formatIsoDateUtc(Math.ceil(latest / 86400000) * 86400000) : null;
    for (const r of rows) r.obs_date = date;
    obsDate = { date, from: "latest secondary window" };
  } else {
    const dates = [...new Set(rows.map((r) => r.obs_date))].sort();
    obsDate = { date: dates.length === 1 ? dates[0] : null, from: "column" };
  }
  const kept = [];
  for (const r of rows) {
    if (sEnd(r) > parseIsoDateUtc(r.obs_date)) refused.push({ lineNo: r.lineNo, reason: "after_observation" });
    else kept.push(r);
  }
  refused.sort((a, b) => a.lineNo - b.lineNo);
  const name = (idx) => (idx === undefined ? null : headRaw[idx]);
  return {
    rows: kept,
    refused,
    detected: {
      delimiter: table.delimiter,
      decimalSeparator: table.decimalSeparator,
      dateOrder: order,
      columns: {
        zone: name(zi),
        primary: name(pi),
        secondary: name(si),
        pwindow: name(pwi),
        swindow: name(swi),
        obs_date: name(oi),
      },
      obsDate,
      summary:
        `${delimiterName}-separated, ${DATE_ORDER_NAMES[order]} dates` +
        (table.decimalSeparator === "," ? ", decimal comma" : ""),
    },
  };
}

/**
 * Merges a line list (`csvToLineList`'s `rows`) into the unique rows of a
 * censored-delay fit, each with how many cases it stands for: BRM's
 * `weighted(double_interval_censored(dist; primary_event = Uniform(0, pwindow),
 * upper = obs_time, interval = swindow), fweights(n))` and epidist's
 * aggregate data (`as_epidist_aggregate_data`). Per unique
 * `(zone, delay, pwindow, swindow, obs_time)`:
 *
 * - `delay`: days from the primary to the secondary event date, the start of
 *   the secondary window measured from the start of the primary window;
 * - `pwindow`, `swindow`: the windows' widths in days;
 * - `obs_time`: days from the primary event date to the observation date;
 * - `n`: the number of cases.
 *
 * Returns columns, sorted by zone, delay, pwindow, swindow and obs_time:
 * `{ length, zones, zone, delay, pwindow, swindow, obs_time, n }`, where
 * `zones` lists the zone names in order (`[null]` for a list without zones)
 * and `zone` is each row's 1-based index into it (Int32Array), `n` an
 * Int32Array and the others Float64Arrays.
 */
export function lineListToDelayRows(rows) {
  const zones = [...new Set(rows.map((r) => r.zone))].sort((a, b) =>
    a === null ? -1 : b === null ? 1 : a.localeCompare(b),
  );
  const zoneIndex = new Map(zones.map((z, i) => [z, i + 1]));
  const merged = new Map();
  for (const r of rows) {
    const key = [
      zoneIndex.get(r.zone),
      dayDiffIso(r.primary, r.secondary),
      r.pwindow,
      r.swindow,
      dayDiffIso(r.primary, r.obs_date),
    ];
    const k = key.join("|");
    const m = merged.get(k);
    if (m) m.n += 1;
    else merged.set(k, { key, n: 1 });
  }
  const sorted = [...merged.values()].sort((a, b) => {
    for (let i = 0; i < a.key.length; i++) if (a.key[i] !== b.key[i]) return a.key[i] - b.key[i];
    return 0;
  });
  const n = sorted.length;
  const out = {
    length: n,
    zones,
    zone: new Int32Array(n),
    delay: new Float64Array(n),
    pwindow: new Float64Array(n),
    swindow: new Float64Array(n),
    obs_time: new Float64Array(n),
    n: new Int32Array(n),
  };
  sorted.forEach(({ key, n: count }, i) => {
    [out.zone[i], out.delay[i], out.pwindow[i], out.swindow[i], out.obs_time[i]] = key;
    out.n[i] = count;
  });
  return out;
}

/**
 * Converts an `epinow2_obs` object (from `csvToEpiNow2Obs` or a bundled JSON
 * series) into the contiguous daily `[{ date, confirm, accumulate, breakpoint }]`
 * array accepted by `prepareEpiNow2Data({ data })`.
 */
export function obsToDailyGrid(obs) {
  if (Array.isArray(obs)) return obs;
  if (!obs || !Array.isArray(obs.dates) || !Array.isArray(obs.case_times) || !Array.isArray(obs.cases)) {
    throw new Error("Expected either a daily row array or an epinow2_obs object");
  }
  const T = obs.dates.length;
  const countAt = new Map();
  for (let i = 0; i < obs.case_times.length; i++) {
    countAt.set(obs.case_times[i], obs.cases[i]);
  }
  // `obs.accumulate` can be either EpiNow2's length-T 0/1 mask
  // or per-observation span counts (`accumulate.length === case_times.length`).
  let mask;
  if (
    Array.isArray(obs.accumulate) &&
    obs.accumulate.length === T &&
    obs.case_times.every((t) => obs.accumulate[t - 1] === 0)
  ) {
    mask = obs.accumulate;
  } else {
    mask = new Array(T).fill(0);
    const spans = Array.isArray(obs.accumulate_span)
      ? obs.accumulate_span
      : Array.isArray(obs.accumulate) && obs.accumulate.length === obs.case_times.length
        ? obs.accumulate
        : null;
    if (spans) {
      for (let i = 0; i < obs.case_times.length; i++) {
        const ct = obs.case_times[i];
        const span = Math.max(1, Math.round(spans[i] ?? 1));
        for (let k = ct - span; k <= ct - 2; k++) {
          if (k >= 0 && k < T) mask[k] = 1;
        }
      }
    }
  }
  return obs.dates.map((date, idx) => ({
    date,
    confirm: countAt.has(idx + 1) ? countAt.get(idx + 1) : null,
    accumulate: Boolean(mask[idx]),
    breakpoint: 0,
  }));
}

export function parseCaseSeriesCsv(csvText, { fillGaps = "accumulate", ...csvOptions } = {}) {
  const obs = csvToEpiNow2Obs(csvText, csvOptions);
  const grid = obsToDailyGrid(obs);
  if (fillGaps === "accumulate") return grid;
  return grid.filter((r) => r.confirm !== null);
}

// --- Seeded PRNG & Unconstrain transforms matching Stan / RKPPL ---

function mulberry32(seed) {
  let a = seed >>> 0;
  return function () {
    a |= 0;
    a = (a + 0x6d2b79f5) | 0;
    let t = Math.imul(a ^ (a >>> 15), 1 | a);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}

function randNormal(rng) {
  const u1 = Math.max(1e-12, rng());
  const u2 = rng();
  return Math.sqrt(-2 * Math.log(u1)) * Math.cos(2 * Math.PI * u2);
}

function unconstrainBounded(x, lower, upper) {
  const hasLow = Number.isFinite(lower);
  const hasHigh = Number.isFinite(upper);
  if (hasLow && hasHigh) {
    const p = Math.min(1 - 1e-9, Math.max(1e-9, (x - lower) / (upper - lower)));
    return Math.log(p / (1 - p));
  }
  if (hasLow) return Math.log(Math.max(1e-9, x - lower));
  if (hasHigh) return Math.log(Math.max(1e-9, upper - x));
  return x;
}

// --- Main R-free EpiNow2 data builder ---

export function prepareEpiNow2Data({
  data: rawData,
  generationTime = gtOpts(),
  delays = delayOpts(),
  truncation = truncOpts(),
  rt = rtOpts(),
  gp = gpOpts(),
  obs = obsOpts(),
  backcalc = backcalcOpts(),
  forecast = forecastOpts(),
  seedingTimeOverride = null,
} = {}) {
  const data = obsToDailyGrid(rawData);
  if (!Array.isArray(data) || data.length === 0) {
    throw new Error("prepareEpiNow2Data requires non-empty observations");
  }

  const effectiveRt = rt && rt.useRt === false ? null : rt;
  const horizon = forecast ? Number(forecast.horizon || 0) : 0;
  const meanDelay = distMeanIgnoreUncertainty(delays.spec);
  const maxGt = distMaxTotal(generationTime.spec);
  const seedingTime = seedingTimeOverride !== null
    ? Math.max(1, Math.round(seedingTimeOverride))
    : Math.max(1, Math.round(effectiveRt ? Math.max(meanDelay, maxGt) : meanDelay));

  const nCentre = data.length;
  const nTime = nCentre + horizon;
  const firstObservedDate = data[0].date;
  const lastObservedDate = data[nCentre - 1].date;

  const postSeedDates = [];
  const accumulate = [];
  const rawBp = [];
  const cases = [];
  const caseTimes = [];

  for (let i = 0; i < nCentre; i++) {
    const row = data[i];
    postSeedDates.push(row.date);
    const acc = Boolean(row.accumulate);
    accumulate.push(acc ? 1 : 0);
    rawBp.push(row.breakpoint ? 1 : 0);
    if (row.confirm !== null && row.confirm !== undefined && !Number.isNaN(row.confirm)) {
      cases.push(Math.round(Number(row.confirm)));
      caseTimes.push(i + 1);
    }
  }
  for (let h = 1; h <= horizon; h++) {
    postSeedDates.push(addDaysIso(lastObservedDate, h));
    accumulate.push(forecast && forecast.accumulate ? 1 : 0);
    rawBp.push(0);
  }
  const anyAccumulate = accumulate.some((v) => v !== 0);

  // Rt & breakpoints (R/create.R create_rt_data)
  const rtUse = effectiveRt || rtOpts({ useRt: false, future: "project", gpOn: "R0", rw: 0 });
  let futureFixed = false;
  let fixedFrom = 0;
  if (typeof rtUse.future === "string") {
    if (rtUse.future !== "project") {
      futureFixed = true;
      fixedFrom = rtUse.future === "latest" ? 0 : -seedingTime;
    }
  } else if (typeof rtUse.future === "number") {
    futureFixed = true;
    fixedFrom = Math.trunc(rtUse.future);
  }

  let bpVec;
  let useBreakpoints = Boolean(rtUse.useBreakpoints);
  if (rtUse.rw > 0) {
    bpVec = Array.from({ length: nTime }, (_, idx) => Math.floor((idx + 1) / rtUse.rw));
    if (rtUse.future !== "project") {
      const maxBps = nTime - horizon + fixedFrom;
      if (maxBps >= 1 && maxBps < nTime) {
        for (let idx = maxBps; idx < nTime; idx++) bpVec[idx] = bpVec[maxBps - 1];
      }
    }
  } else {
    let run = 0;
    bpVec = rawBp.map((b) => {
      run += b;
      return run;
    });
  }
  if (bpVec.every((b) => b === 0)) useBreakpoints = false;
  const breakpoints = bpVec.map((b) => b + 1);
  const bpN = useBreakpoints ? Math.max(...breakpoints) - 1 : 0;

  const estimateR = effectiveRt ? 1 : 0;
  const gpStationary = gp === null ? true : rtUse.gpOn === "R0";
  const popNonZero = !(rtUse.pop.dist === "fixed" && rtUse.pop.value === 0);
  const usePop = (popNonZero ? 1 : 0) + (rtUse.popPeriod === "all" ? 1 : 0);
  const futureTime = horizon - fixedFrom;
  const growthMethod = rtUse.growthMethod === "infectiousness" ? 1 : 0;

  // GP settings via EpiNow2's compiled `@kernel gp_basis_settings`
  const gpOn = gp !== null;
  const gpUse = gp || gpOpts();
  const gpType = gpUse.kernel === "se" ? 0 : gpUse.kernel === "periodic" ? 1 : 2;
  const lsInfo = distCodeAndParams(gpUse.ls);
  const nuArg = Number.isFinite(gpUse.maternOrder) ? Number(gpUse.maternOrder) : 1.5;
  const gpSettingsVec = getPrepareRk().gp_basis_settings({
    gp_on: gpOn,
    estimate_r: estimateR,
    gp_stationary: gpStationary,
    gp_future_fixed: futureFixed,
    n_time: nTime,
    n_centre: nCentre,
    seeding_time: seedingTime,
    gp_fixed_from: fixedFrom,
    gp_type: gpType === 2 && !Number.isFinite(gpUse.maternOrder) ? 0 : gpType,
    nu: nuArg,
    basis_prop: gpUse.basisProp === null || gpUse.basisProp === undefined ? -1.0 : Number(gpUse.basisProp),
    boundary_scale:
      gpUse.boundaryScale === null || gpUse.boundaryScale === undefined ? -1.0 : Number(gpUse.boundaryScale),
    ls_dist: lsInfo.code,
    ls_p1: lsInfo.p1,
    ls_p2: lsInfo.p2,
    ls_upper: Number.isFinite(gpUse.ls.max) ? Number(gpUse.ls.max) : INF,
  });
  const basis = { M: Math.round(gpSettingsVec[0]), L: Number(gpSettingsVec[1]) };

  // Observation settings (R/create.R create_obs_model)
  const observationFamily = obs.family === "negbin" ? 1 : 0;
  const weekEffect = obs.weekEffect ? Math.round(obs.weekLength) : 1;
  const dayOfWeek = addDayOfWeek(postSeedDates, weekEffect);
  const obsScale = !(obs.scale.dist === "fixed" && obs.scale.value === 1);

  // Back-calculation settings
  const rtHalfWindow = Math.trunc((backcalc.rtWindow - 1) / 2);
  const backcalcPrior = backcalc.prior === "none" ? 0 : backcalc.prior === "infections" ? 2 : 1;
  const shiftedCases = [];
  if (estimateR === 0) {
    const avg = cases.length > 0 ? cases.reduce((a, b) => a + b, 0) / cases.length : 1.0;
    for (let t = 0; t < seedingTime + nTime; t++) shiftedCases.push(Math.max(1, Math.ceil(avg)));
  }

  // Estimated vs fixed parameters in primary.jl (`params` vector order: alpha, rho, fraction, dispersion, pop)
  const paramDefs = [
    { key: "alpha", spec: gpOn ? gpUse.alpha : Fixed(0), fixedField: "alpha_value", idField: "param_id_alpha" },
    { key: "rho", spec: gpOn ? gpUse.ls : Fixed(1), fixedField: "rho_value", idField: "param_id_rho" },
    { key: "fraction", spec: obs.scale, fixedField: "fraction_observed", idField: "param_id_fraction" },
    {
      key: "dispersion",
      spec: observationFamily === 1 && obs.dispersion ? obs.dispersion : Fixed(0.25),
      fixedField: "reporting_overdispersion",
      idField: "param_id_dispersion",
    },
    { key: "pop", spec: rtUse.pop, fixedField: "pop", idField: "param_id_pop" },
  ];

  const paramsLower = [];
  const paramsUpper = [];
  const priorDist = [];
  const priorDistParams = [];
  const paramMeta = [];
  const paramScalars = {};

  for (const def of paramDefs) {
    if (!def.spec || def.spec.dist === "fixed") {
      paramScalars[def.idField] = 0;
      paramScalars[def.fixedField] = def.spec ? Number(def.spec.value) : 0;
    } else {
      const idx = paramsLower.length + 1;
      paramScalars[def.idField] = idx;
      paramScalars[def.fixedField] = 0;
      const lower = 0.0;
      const upper = Number.isFinite(def.spec.max) ? Number(def.spec.max) : INF;
      const { code, p1, p2 } = distCodeAndParams(def.spec);
      paramsLower.push(lower);
      paramsUpper.push(upper);
      priorDist.push(code);
      priorDistParams.push(p1, p2);
      paramMeta.push({
        key: def.key,
        index: idx,
        lower,
        upper,
        mean: distMeanUnbounded(def.spec),
        sd: distStdUnbounded(def.spec),
      });
    }
  }

  const rtPrior = effectiveRt ? distCodeAndParams(rtUse.prior) : { code: 0, p1: 0.0, p2: 1.0 };
  const rtPriorLower = 0.0;
  const rtPriorUpper = effectiveRt && Number.isFinite(rtUse.prior.max) ? Number(rtUse.prior.max) : INF;

  const delaysBlock = buildDelaysBlock(
    { generation_time: generationTime, reporting: delays, truncation },
    nCentre,
  );

  const inputs = {
    cases,
    case_times: caseTimes,
    delay_np_pmf_groups: delaysBlock.delay_np_pmf_groups,
    delay_types_groups: delaysBlock.delay_types_groups,
    delay_types_id: delaysBlock.delay_types_id,
    breakpoints,
    day_of_week: dayOfWeek,
    delay_np_est_groups: delaysBlock.delay_np_est_groups,
    delay_np_est_pos: delaysBlock.delay_np_est_pos,
    accumulate,
    delay_types_p: delaysBlock.delay_types_p,
    delay_max: delaysBlock.delay_max,
    delay_dist: delaysBlock.delay_dist,
    delay_params_groups: delaysBlock.delay_params_groups,
    delay_weight: delaysBlock.delay_weight,
    delay_shift: delaysBlock.delay_shift,
    delay_prior_log: delaysBlock.delay_prior_log,
    prior_dist: priorDist,

    delay_np_pmf: delaysBlock.delay_np_pmf,
    params_lower: paramsLower,
    params_upper: paramsUpper,
    prior_dist_params: priorDistParams,
    delay_np_est_alpha: delaysBlock.delay_np_est_alpha,
    delay_params_lower: delaysBlock.delay_params_lower,
    delay_params_mean: delaysBlock.delay_params_mean,
    delay_params_sd: delaysBlock.delay_params_sd,
    delay_prior_corr: delaysBlock.delay_prior_corr,
    shifted_cases: shiftedCases,
    delay_params_sample: [],

    delay_id_generation_time: delaysBlock.delay_id_generation_time,
    n_time: nTime,
    seeding_time: seedingTime,
    initial_window: 7,
    growth_max_steps: 100,
    bp_n: bpN,
    n_centre: nCentre,
    delay_id_reporting: delaysBlock.delay_id_reporting,
    gp_M: basis.M,
    gp_fixed_from: fixedFrom,
    observation_family: observationFamily,
    week_effect: weekEffect,
    delay_id_truncation: delaysBlock.delay_id_truncation,
    use_pop: usePop,
    future_time: futureTime,
    estimate_r: estimateR,
    backcalc_prior: backcalcPrior,
    rt_half_window: rtHalfWindow,
    growth_method: growthMethod,
    gp_type: gpType,
    param_id_alpha: paramScalars.param_id_alpha,
    param_id_rho: paramScalars.param_id_rho,
    param_id_dispersion: paramScalars.param_id_dispersion,
    param_id_fraction: paramScalars.param_id_fraction,
    param_id_pop: paramScalars.param_id_pop,
    rt_prior_dist: rtPrior.code,

    initial_sd: 2.0,
    growth_tolerance: 0.001,
    obs_weight: Number(obs.weight),
    bp_prior_sd: 0.1,
    gp_L: basis.L,
    rt_meanlog: rtPrior.p1,
    rt_sdlog: rtPrior.p2,
    rt_prior_lower: rtPriorLower,
    rt_prior_upper: rtPriorUpper,
    nu: nuArg,
    w0: Number(gpUse.w0),
    alpha_value: paramScalars.alpha_value,
    rho_value: paramScalars.rho_value,
    reporting_overdispersion: paramScalars.reporting_overdispersion,
    fraction_observed: paramScalars.fraction_observed,
    pop: paramScalars.pop,
    pop_floor: Number(rtUse.popFloor),

    gp_on: gpOn,
    gp_future_fixed: futureFixed,
    gp_stationary: gpStationary,
    obs_scale: obsScale,
    any_accumulate: anyAccumulate,
    // estimate_infections scales its initial infections back by the growth
    // rate, as R/rk.R sets it.
    initial_as_scale: true,
  };

  // Float64Array-backed view for direct ReactiveKernels `cpp_wasm_bindings` invocation
  const wasmData = {
    ...inputs,
    delay_np_pmf: Float64Array.from(inputs.delay_np_pmf),
    params_lower: Float64Array.from(inputs.params_lower),
    params_upper: Float64Array.from(inputs.params_upper),
    prior_dist_params: Float64Array.from(inputs.prior_dist_params),
    delay_np_est_alpha: Float64Array.from(inputs.delay_np_est_alpha),
    delay_params_lower: Float64Array.from(inputs.delay_params_lower),
    delay_params_mean: Float64Array.from(inputs.delay_params_mean),
    delay_params_sd: Float64Array.from(inputs.delay_params_sd),
    delay_prior_corr: Float64Array.from(inputs.delay_prior_corr),
    shifted_cases: Float64Array.from(inputs.shifted_cases),
    delay_params_sample: Float64Array.from(inputs.delay_params_sample),
  };

  const nEta = gpOn ? (gpType === 1 ? 2 * basis.M : basis.M) : 0;
  // The model's unconstrained coordinates as ReactiveKernelsPPL lays out
  // `epinow2` (../generated/primary.jl): its parameter blocks in this order,
  // with a block's coordinates named `<block>.<k>`. The estimated parameters
  // and the delays are declared in submodels (`params ~ bounded_parameters()`,
  // `delays ~ delay_distributions()`), so their names carry the call's path.
  // results/coordinates.json holds the names the model gives them.
  const blocks = [
    ["day_of_week_simplex", Math.max(0, weekEffect - 1)],
    ["params.params", paramsLower.length],
    ["eta", nEta],
    ["R_mean", estimateR],
    ["initial_infections", estimateR],
    ["bp_sd", bpN > 0 ? 1 : 0],
    ["bp_effects", bpN],
    ["delays.delay_params", delaysBlock.delay_params_lower.length],
    ["delays.delay_np_est_raw", delaysBlock.delay_np_est_alpha.length],
  ];
  const coordinates = blocks.flatMap(([block, size]) =>
    Array.from({ length: size }, (_, k) => `${block}.${k + 1}`),
  );

  const initCount = Math.min(cases.length, 7);
  const initCaseMean = initCount > 0
    ? cases.slice(0, initCount).reduce((a, b) => a + b, 0) / initCount
    : 0;
  const initialInfectionsGuess = initCount > 0 ? Math.max(0, Math.log(Math.max(1e-6, initCaseMean))) : 0;

  // A starting point in the model's coordinates (`meta.coordinates`). The
  // blocks are drawn from the seed's stream in an order of their own, the
  // simplex last, and then laid out in the model's order.
  function createInitialUnconstrainedDraw(seed = 1) {
    const rng = mulberry32(seed);
    const drawn = {};
    drawn["params.params"] = paramMeta.map((pm) => {
      let val = pm.mean + 0.1 * pm.sd * randNormal(rng);
      const lo = Number.isFinite(pm.lower) ? pm.lower + 1e-4 : -INF;
      const hi = Number.isFinite(pm.upper) ? pm.upper - 1e-4 : INF;
      val = Math.min(hi, Math.max(lo, val));
      return unconstrainBounded(val, pm.lower, pm.upper);
    });
    drawn.eta = Array.from({ length: nEta }, () => 0.1 * randNormal(rng));
    drawn.R_mean = [];
    drawn.initial_infections = [];
    if (estimateR === 1) {
      const r0Mean = effectiveRt ? distMeanUnbounded(rtUse.prior) : 1.0;
      const r0Draw = Math.max(0.1, r0Mean * Math.exp(0.05 * randNormal(rng)));
      drawn.R_mean.push(Math.log(r0Draw));
      drawn.initial_infections.push(
        initialInfectionsGuess + 0.25 * randNormal(rng),
      );
    }
    drawn.bp_sd = [];
    drawn.bp_effects = [];
    if (bpN > 0) {
      const sd = Math.max(0.02, Math.abs(0.05 * randNormal(rng)));
      drawn.bp_sd.push(Math.log(sd));
      for (let i = 0; i < bpN; i++) {
        drawn.bp_effects.push(0.05 * randNormal(rng));
      }
    }
    const {
      delay_params_lower: delayLower,
      delay_params_groups: delayGroups,
      delay_prior_log: delayPriorLog,
    } = delaysBlock;
    drawn["delays.delay_params"] = delayLower.map((lo, i) => {
      const m = delaysBlock.delay_params_mean[i];
      const s = delaysBlock.delay_params_sd[i];
      let dIdx = -1;
      for (let d = 0; d < delayGroups.length - 1; d++) {
        if (delayGroups[d] - 1 <= i && i < delayGroups[d + 1] - 1) {
          dIdx = d;
          break;
        }
      }
      if (dIdx >= 0 && dIdx < delayPriorLog.length && delayPriorLog[dIdx] !== 0) {
        const val = Math.exp(m + 0.1 * s * randNormal(rng));
        return unconstrainBounded(val, lo, INF);
      }
      let val = m + 0.1 * s * randNormal(rng);
      if (Number.isFinite(lo)) val = Math.max(lo + 1e-4, val);
      return unconstrainBounded(val, lo, INF);
    });
    drawn["delays.delay_np_est_raw"] = delaysBlock.delay_np_est_alpha.map(
      (alpha) => {
        const a = Math.max(0.1, alpha);
        return Math.log(a * Math.exp(0.05 * randNormal(rng)));
      },
    );
    drawn.day_of_week_simplex = Array.from(
      { length: Math.max(0, weekEffect - 1) },
      () => 0.02 * randNormal(rng),
    );
    return blocks.flatMap(([block, size]) => {
      if (drawn[block].length !== size) {
        throw new Error(
          `${block}: ${drawn[block].length} values for ${size} coordinates`,
        );
      }
      return Array.from(drawn[block]);
    });
  }

  const seedingDates = Array.from({ length: seedingTime }, (_, i) =>
    addDaysIso(firstObservedDate, -(seedingTime - i)),
  );
  const allDates = [...seedingDates, ...postSeedDates];

  return {
    inputs,
    data: wasmData,
    axis: {
      dates: allDates,
      seeding_time: seedingTime,
      n_time: nTime,
      n_centre: nCentre,
      horizon,
    },
    meta: {
      firstObservedDate,
      lastObservedDate,
      observedDays: nCentre,
      seedingTime,
      horizon,
      nTime,
      nCentre,
      dimension: coordinates.length,
      coordinates,
      dates: postSeedDates,
      seedingDates,
      allDates,
    },
    createInitialUnconstrainedDraw,
  };
}

/**
 * Convenience wrapper producing `{ inputs, data, axis, meta, createInitialUnconstrainedDraw }`
 * from `{ observations, generationTime, delays, truncation, horizon, weekEffect, ... }`
 * where delays may be passed either as `dist_spec` / `*_opts` objects or as
 * pre-discretized `{ pmf }` objects.
 */
export function prepareInputs({
  observations,
  generationTime,
  delays = [],
  truncation = null,
  horizon = 7,
  weekEffect = false,
  rtPrior = { mean: 1, sd: 1 },
  gp = {},
  family = "negbin",
  dispersionSd = 0.25,
  seedingTime = null,
} = {}) {
  const toSpec = (d) => {
    if (!d) return Fixed(0);
    if (d.kind === "dist_spec" || d.kind === "multi_dist_spec") return d;
    if (Array.isArray(d.pmf) || d.pmf instanceof Float64Array) return NonParametric(d.pmf);
    throw new TypeError("delay specification must be a dist_spec or { pmf }");
  };
  const gtOpt = generationTime?.optType === "gt_opts" ? generationTime : gtOpts(toSpec(generationTime));
  let delayOpt;
  if (delays?.optType === "delay_opts") {
    delayOpt = delays;
  } else if (Array.isArray(delays)) {
    delayOpt = delays.length === 0 ? delayOpts(null) : delayOpts(convolveSpecs(...delays.map(toSpec)));
  } else {
    delayOpt = delays ? delayOpts(toSpec(delays)) : delayOpts(null);
  }
  const truncOpt = truncation?.optType === "trunc_opts"
    ? truncation
    : truncation
      ? truncOpts(toSpec(truncation))
      : truncOpts(null);

  const gpOption = gp === null
    ? null
    : gp?.optType === "gp_opts"
      ? gp
      : gpOpts({
          basisProp: gp.basisProp ?? null,
          boundaryScale: gp.boundaryScale ?? null,
          ls: gp.ls?.kind === "dist_spec" ? gp.ls : LogNormal(gp.ls ?? { mean: 21, sd: 7, max: 60 }),
          alpha: gp.alpha?.kind === "dist_spec" ? gp.alpha : Normal({ mean: 0, sd: gp.alphaSd ?? 0.01 }),
          kernel: gp.kernel ?? "matern",
          maternOrder: gp.maternOrder ?? 1.5,
        });

  const rtPriorSpec = rtPrior?.kind === "dist_spec" ? rtPrior : LogNormal(rtPrior);

  return prepareEpiNow2Data({
    data: observations,
    generationTime: gtOpt,
    delays: delayOpt,
    truncation: truncOpt,
    rt: rtOpts({ prior: rtPriorSpec, future: "latest" }),
    gp: gpOption,
    obs: obsOpts({
      family,
      dispersion: family === "negbin" ? Normal({ mean: 0, sd: dispersionSd }) : null,
      weekEffect: Boolean(weekEffect),
    }),
    forecast: forecastOpts({ horizon }),
    seedingTimeOverride: seedingTime,
  });
}

export function dataToJSON(data) {
  const out = {};
  for (const [k, v] of Object.entries(data)) {
    out[k] = ArrayBuffer.isView(v)
      ? Array.from(v, (x) => (x === INF ? "Inf" : x === -INF ? "-Inf" : x))
      : Array.isArray(v)
        ? v.map((x) => (x === INF ? "Inf" : x === -INF ? "-Inf" : x))
        : v === INF
          ? "Inf"
          : v === -INF
            ? "-Inf"
            : v;
  }
  return out;
}

// A preset PMF's optional `pmf_support` ("lo..hi") names the lags its entries
// cover. NonParametric starts at lag 0, so a PMF from lag lo gets lo leading
// zeros; without `pmf_support` the PMF starts at lag 0.
function presetPmf(entry, what) {
  const pmf = Array.from(entry.pmf, Number);
  if (entry.pmf_support == null) return pmf;
  const m = /^(-?\d+)\.\.(-?\d+)$/.exec(String(entry.pmf_support));
  if (!m) {
    throw new TypeError(`${what}.pmf_support must read "lo..hi", not ${JSON.stringify(entry.pmf_support)}`);
  }
  const lo = Number(m[1]);
  const hi = Number(m[2]);
  if (lo < 0) {
    throw new RangeError(`${what}.pmf_support starts at lag ${lo}; a nonparametric distribution starts at lag 0`);
  }
  if (hi - lo + 1 !== pmf.length) {
    throw new RangeError(
      `${what}.pmf has ${pmf.length} entries, but its pmf_support ${entry.pmf_support} covers ${hi - lo + 1} lags`,
    );
  }
  return [...new Array(lo).fill(0), ...pmf];
}

function presetParametricSpec(entry, what, form) {
  const p = entry?.prior;
  if (!p || !["gamma", "lognormal", "weibull"].includes(p.dist)) {
    throw new TypeError(`${what}.prior must describe a gamma, lognormal, or weibull parametric prior when sampleDelays is true`);
  }
  const shift = Math.round(entry.shift || 0);
  const max = Math.round(entry.max);
  if (form !== "log" && form !== "natural") {
    throw new RangeError(`delayPriorForm must be "log" or "natural", got ${JSON.stringify(form)}`);
  }
  const useLog = form === "log";
  if (useLog && p.dist === "lognormal") {
    throw new RangeError(`${what}.prior: form="log" requires strictly positive parameters (not lognormal meanlog)`);
  }
  const means = useLog ? p.log_mean : p.mean;
  const sds = useLog ? p.log_sd : p.sd;
  if (!Array.isArray(means) || !Array.isArray(sds) || means.length < 2 || sds.length < 2) {
    throw new TypeError(`${what}.prior lacks ${useLog ? "log_mean/log_sd" : "mean/sd"} for form=${JSON.stringify(form)}`);
  }
  const extra = useLog ? { max, shift, priorLog: true, priorCorr: p.log_correlation } : { max, shift };
  if (useLog && !Number.isFinite(p.log_correlation)) {
    throw new TypeError(`${what}.prior lacks finite log_correlation for form="log"`);
  }
  const p1 = Normal({ mean: means[0], sd: sds[0] });
  const p2 = Normal({ mean: means[1], sd: sds[1] });
  if (p.dist === "gamma") return Gamma({ shape: p1, rate: p2, ...extra });
  if (p.dist === "weibull") return Weibull({ shape: p1, scale: p2, ...extra });
  return LogNormal({ meanlog: p1, sdlog: p2, ...extra });
}

/**
 * Converts a JSON delay preset `{ generation_time: { pmf, pmf_support?, prior? },
 * delays: [{ pmf, pmf_support?, prior? }], truncation?: { pmf, pmf_support?, prior? } | null,
 * truncation_enabled? }` into option objects accepted by `prepareEpiNow2Data`.
 * Each PMF is placed at the lags its `pmf_support` ("lo..hi") states, or from
 * lag 0 without one. When `sampleDelays` is true, each delay's `prior` is used
 * as a parametric delay with `weightPrior: false` (`delay_weight = 1`), in
 * Form 2 (`delayPriorForm = "log"`, bivariate normal on `(log shape, log rate)`)
 * or Form 1 (`delayPriorForm = "natural"`, independent normals). The truncation
 * is used unless `truncation_enabled` is `false`.
 */
export function presetToOptions(
  preset,
  {
    weekEffect = false,
    horizon = 7,
    rtPrior = { mean: 1.2, sd: 0.4 },
    gpLs = { mean: 21, sd: 7, max: 60 },
    gpAlphaSd = 0.05,
    sampleDelays = false,
    delayPriorForm = "log",
  } = {},
) {
  if (!preset || typeof preset !== "object" || !preset.generation_time?.pmf) {
    throw new TypeError(
      "presetToOptions expects { generation_time: { pmf, pmf_support? }, delays?: [{ pmf, pmf_support? }], truncation?: { pmf, pmf_support? } | null, truncation_enabled? }",
    );
  }
  const toSpec = (entry, what) =>
    sampleDelays
      ? presetParametricSpec(entry, what, delayPriorForm)
      : NonParametric(presetPmf(entry, what));
  const wOpt = sampleDelays ? { weightPrior: false } : {};
  const gt = gtOpts(toSpec(preset.generation_time, "generation_time"), wOpt);
  const delComps = (preset.delays ?? []).map((d, i) => toSpec(d, `delays[${i}]`));
  const del = delComps.length ? delayOpts(convolveSpecs(...delComps), wOpt) : delayOpts(null);
  const tr = preset.truncation_enabled !== false && preset.truncation?.pmf
    ? truncOpts(toSpec(preset.truncation, "truncation"), wOpt)
    : truncOpts(null);
  return {
    generationTime: gt,
    delays: del,
    truncation: tr,
    rt: rtOpts({ prior: rtPrior?.kind === "dist_spec" ? rtPrior : LogNormal(rtPrior), future: "latest" }),
    gp: gpOpts({ ls: LogNormal(gpLs), alpha: Normal({ mean: 0, sd: gpAlphaSd }) }),
    obs: obsOpts({ family: "negbin", weekEffect }),
    forecast: forecastOpts({ horizon }),
  };
}
