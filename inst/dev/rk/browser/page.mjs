// The browser page for EpiNow2's emitted model and PreWarmupHMC online sampler.
// Uses ReactiveKernels' generated ./bindings.mjs directly (no custom model.mjs)
// and delegates sampling to ./fit_worker.mjs (one Web Worker running all chains
// through ReactiveKernelMethods' resumable_driver.mjs).
//
// Query flags:
//   ?report=<tag>          post load/check/step1 summary to /result and mark done
//   ?report=<tag>&autofit=1  also run the full browser fit to completion before posting
import { bind, entries } from './bindings.mjs';
import { meta } from './meta.mjs';

const $ = (id) => document.getElementById(id);
const params = new URLSearchParams(location.search);
const reportTag = params.get('report');
const autoFit = params.get('autofit') === '1';
const statusLine = $('status');
const svgNS = 'http://www.w3.org/2000/svg';
const DAY = 86400000;
const dateFormat = new Intl.DateTimeFormat('en-GB', { day: 'numeric', month: 'short', timeZone: 'UTC' });
const longDate = new Intl.DateTimeFormat('en-GB', { weekday: 'short', day: 'numeric', month: 'long', year: 'numeric', timeZone: 'UTC' });

const number = (x, digits = 3) =>
  !Number.isFinite(x) ? String(x)
    : Math.abs(x) >= 1e4 ? new Intl.NumberFormat('en-GB', { notation: 'compact', maximumSignificantDigits: 3 }).format(x)
      : Math.abs(x) >= 100 ? Math.round(x).toLocaleString('en-GB')
        : x.toPrecision(digits);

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

function scaledDifference(ours, reference, names) {
  let worst = 0;
  for (const name of names) {
    const x = ours[name];
    const y = reference[name];
    if (!x || !y || x.length !== y.length)
      throw new Error(`${name}: length ${x?.length} here, ${y?.length} in Stan`);
    for (let k = 0; k < x.length; k++)
      worst = Math.max(worst, Math.abs(x[k] - decodeVal(y[k])) / (1 + Math.abs(decodeVal(y[k]))));
  }
  return worst;
}

const hex = (x) =>
  Array.from(new Uint8Array(x.buffer, x.byteOffset, x.byteLength),
    (b) => b.toString(16).padStart(2, '0')).join('');

function el(name, attrs = {}, parent) {
  const node = document.createElementNS(svgNS, name);
  for (const [k, v] of Object.entries(attrs)) node.setAttribute(k, v);
  if (parent) parent.appendChild(node);
  return node;
}

async function post(kind, body) {
  if (!reportTag) return;
  await fetch(`/result?tag=${encodeURIComponent(reportTag)}&kind=${kind}`, { method: 'POST', body });
}

// Theme: follows the system until the reader picks one.
const root = document.documentElement;
const themeButton = $('theme');
const dark = () => root.dataset.theme ? root.dataset.theme === 'dark' : matchMedia('(prefers-color-scheme: dark)').matches;
const labelTheme = () => { themeButton.textContent = dark() ? 'Light mode' : 'Dark mode'; };
themeButton.addEventListener('click', () => { root.dataset.theme = dark() ? 'light' : 'dark'; labelTheme(); });
labelTheme();

try {
  await main();
} catch (e) {
  statusLine.textContent = `The model could not run here: ${e.message}`;
  statusLine.className = 'error';
  window.__pageError = String(e.stack || e);
  await post('error', String(e.stack || e));
  await post('done', '');
}

async function main() {
  const fetchOk = async (url) => {
    const r = await fetch(url);
    if (!r.ok) throw new Error(`${url}: HTTP ${r.status}`);
    return r;
  };
  const [model, inputs, wasmBytes] = await Promise.all([
    fetchOk('model.json').then((r) => r.json()),
    fetchOk('inputs.json').then((r) => r.json()),
    fetchOk('epinow2.wasm').then((r) => r.arrayBuffer()),
  ]);
  let stanRef = null;
  if (model.hasStanRef) {
    try {
      const r = await fetch('stan_ref.json');
      if (r.ok) stanRef = await r.json();
    } catch { /* optional reference overlay */ }
  }

  const started = performance.now();
  const { instance } = await WebAssembly.instantiate(wasmBytes, {});
  const m = bind(instance.exports);
  const raw = decodeRawData(inputs.inputs);
  const data = { ...raw, ...m.epinow2_data(raw) };
  const loadMs = performance.now() - started;

  const draws = inputs.draws.map((d) => {
    const x = Float64Array.from(d.q);
    const vg = m.epinow2_vg({ x, data });
    const traj = m.epinow2_trajectories({ unconstrained: x, data });
    return { status: 0, value: vg.lp, gradient: vg.gx, x, traj };
  });
  const checked = ['R', 'infections', 'reports', 'obs_reports'];
  const differences = draws.map((d, i) => scaledDifference(d.traj, inputs.draws[i].stan, checked));
  const worst = Math.max(...differences);
  const evaluatedMs = performance.now() - started;

  // Time axis: model days start after seeding days; infections include seeding days.
  const first = Date.parse(inputs.first_date + 'T00:00:00Z');
  const n = inputs.observed_days + inputs.horizon;
  const offsets = { R: 0, reports: 0, obs_reports: 0, infections: -inputs.seeding_time };
  const lengths = { R: n, reports: n, obs_reports: inputs.observed_days, infections: n + inputs.seeding_time };
  for (const [name, want] of Object.entries(lengths)) {
    const got = draws[0].traj[name].length;
    if (got !== want) throw new Error(`${name} has ${got} days, expected ${want}`);
  }
  const start = first - inputs.seeding_time * DAY;
  const days = n + inputs.seeding_time;
  const dateOf = (k) => start + k * DAY;
  const atArr = (name, arr, k) => {
    const j = k - inputs.seeding_time - offsets[name];
    return j >= 0 && j < arr.length ? arr[j] : null;
  };
  const observed = new Map();
  inputs.inputs.case_times.forEach((t, j) => observed.set(inputs.seeding_time + t - 1, inputs.inputs.cases[j]));
  const lastObserved = inputs.seeding_time + inputs.observed_days - 1;

  const panels = [
    { name: 'obs_reports', title: 'Reported cases', unit: 'expected cases',
      sub: 'Expected reported cases per day and the reported counts they are compared with', data: true },
    { name: 'infections', title: 'Infections', unit: 'infections',
      sub: 'New infections per day, including the seeding days before the data', data: false },
    { name: 'R', title: 'Reproduction number', unit: 'Rt',
      sub: 'Time-varying reproduction number', data: false },
  ];

  let viewMode = 'draws'; // 'draws' | 'fit'
  let selected = 0;
  let fitSummary = null;
  const timings = new Map();

  const modeDrawsBtn = $('mode-draws');
  const modeFitBtn = $('mode-fit');
  const drawButtons = inputs.draws.map((_, i) => {
    const b = document.createElement('button');
    b.type = 'button';
    b.textContent = String(i + 1);
    b.setAttribute('aria-label', `Initial draw ${i + 1}`);
    b.addEventListener('click', () => { viewMode = 'draws'; updateModeUI(); select(i); });
    $('draws').appendChild(b);
    return b;
  });

  function updateModeUI() {
    modeDrawsBtn.setAttribute('aria-pressed', String(viewMode === 'draws'));
    modeFitBtn.setAttribute('aria-pressed', String(viewMode === 'fit'));
    $('draw-label').hidden = viewMode === 'fit';
    $('draws').hidden = viewMode === 'fit';
  }
  modeDrawsBtn.addEventListener('click', () => { viewMode = 'draws'; updateModeUI(); render(); if (!$('table-wrap').hidden) renderTable(); });
  modeFitBtn.addEventListener('click', () => { if (!fitSummary?.trajectories) return; viewMode = 'fit'; updateModeUI(); render(); if (!$('table-wrap').hidden) renderTable(); });

  // Charts
  const charts = $('charts');
  const tooltip = $('tooltip');
  let hover = null;
  const figures = panels.map((p) => {
    const fig = document.createElement('figure');
    fig.className = 'chart';
    const head = document.createElement('div');
    head.className = 'chart-head';
    const h = document.createElement('h2');
    h.textContent = p.title;
    const sub = document.createElement('span');
    sub.className = 'chart-sub';
    sub.textContent = p.sub;
    head.append(h, sub);
    const legend = document.createElement('ul');
    legend.className = 'legend';
    const svg = el('svg', { class: 'plot', role: 'img', tabindex: 0 });
    svg.setAttribute('aria-label', `${p.title}: chart by date. Use the arrow keys to read values; the table view lists them all.`);
    fig.append(head, legend, svg);
    charts.appendChild(fig);
    return { p, svg, legend };
  });

  const tick = (t) => (t >= 1e4 ? number(t) : Number(t.toPrecision(12)).toLocaleString('en-GB'));

  function niceTicks(lo, hi, count = 4) {
    const span = hi - lo || 1;
    const step0 = span / count;
    const mag = 10 ** Math.floor(Math.log10(step0));
    const step = [1, 2, 2.5, 5, 10].map((f) => f * mag).find((s) => s >= step0);
    const ticks = [];
    for (let v = Math.ceil(lo / step) * step; v <= hi + 1e-9 * step; v += step) ticks.push(+v.toPrecision(12));
    return { ticks, top: Math.max(hi, ticks[ticks.length - 1]) };
  }

  function buildLegend(legend, p, clipped) {
    legend.replaceChildren();
    const key = (draw, text) => {
      const li = document.createElement('li');
      const s = el('svg', { width: 18, height: 10, 'aria-hidden': 'true' });
      draw(s);
      li.append(s, document.createTextNode(text));
      legend.appendChild(li);
    };
    if (viewMode === 'fit' && fitSummary?.trajectories) {
      key((s) => el('line', { x1: 0, x2: 18, y1: 5, y2: 5, stroke: 'var(--series-1)', 'stroke-width': 2, 'stroke-linecap': 'round' }, s), 'Browser fit median');
      key((s) => el('rect', { x: 0, y: 1, width: 18, height: 8, fill: 'var(--ribbon-50)' }, s), '50% credible interval');
      key((s) => el('rect', { x: 0, y: 1, width: 18, height: 8, fill: 'var(--ribbon-90)' }, s), '90% credible interval');
      if (stanRef) key((s) => el('line', { x1: 0, x2: 18, y1: 5, y2: 5, stroke: 'var(--stan-ref)', 'stroke-width': 1.5, 'stroke-dasharray': '4 3' }, s), 'Stan reference median');
    } else {
      key((s) => el('line', { x1: 0, x2: 18, y1: 5, y2: 5, stroke: 'var(--series-1)', 'stroke-width': 2, 'stroke-linecap': 'round' }, s), 'Selected draw');
      key((s) => el('line', { x1: 0, x2: 18, y1: 5, y2: 5, stroke: 'var(--muted)', 'stroke-width': 1 }, s), 'Other draws');
    }
    if (p.data) key((s) => el('circle', { cx: 9, cy: 5, r: 4, fill: 'var(--series-2)' }, s), 'Reported cases (data)');
    if (clipped > 0) {
      const li = document.createElement('li');
      li.textContent = `${clipped} other draw${clipped > 1 ? 's' : ''} rise${clipped > 1 ? '' : 's'} above this scale`;
      legend.appendChild(li);
    }
  }

  function render() {
    const width = Math.max(320, charts.clientWidth - 30);
    const height = 220;
    const margin = { top: 22, right: 102, bottom: 26, left: 48 };
    const x = (k) => margin.left + (k / (days - 1)) * (width - margin.left - margin.right);
    const showFit = viewMode === 'fit' && fitSummary?.trajectories;

    for (const { p, svg, legend } of figures) {
      svg.replaceChildren();
      svg.setAttribute('viewBox', `0 0 ${width} ${height}`);

      let hi = 0;
      let clipped = 0;
      if (showFit) {
        const ft = fitSummary.trajectories[p.name];
        for (let k = 0; k < days; k++) {
          const v = atArr(p.name, ft.q95, k);
          if (v !== null) hi = Math.max(hi, v);
          if (stanRef) {
            const sv = atArr(p.name, stanRef[p.name].q95, k);
            if (sv !== null) hi = Math.max(hi, sv);
          }
          if (p.data && observed.has(k)) hi = Math.max(hi, observed.get(k));
        }
      } else {
        const sel = draws[selected].traj[p.name];
        for (let k = 0; k < days; k++) {
          const v = atArr(p.name, sel, k);
          if (v !== null) hi = Math.max(hi, v);
          if (p.data && observed.has(k)) hi = Math.max(hi, observed.get(k));
        }
        const all = Math.max(hi, ...draws.map((d) => Math.max(...d.traj[p.name])));
        if (all <= 3 * hi) hi = all;
      }

      const { ticks, top } = niceTicks(0, hi * 1.05);
      const y = (v) => margin.top + (1 - v / top) * (height - margin.top - margin.bottom);
      const clipId = `clip-${p.name}`;
      const clip = el('clipPath', { id: clipId }, el('defs', {}, svg));
      el('rect', { x: margin.left, y: margin.top - 2, width: width - margin.left - margin.right + 2, height: height - margin.top - margin.bottom + 2 }, clip);

      for (const t of ticks) {
        el('line', { class: 'grid', x1: margin.left, x2: width - margin.right, y1: y(t), y2: y(t) }, svg);
        const label = el('text', { x: margin.left - 6, y: y(t) + 4, 'text-anchor': 'end' }, svg);
        label.textContent = tick(t);
      }
      el('line', { class: 'axis', x1: margin.left, x2: width - margin.right, y1: y(0), y2: y(0) }, svg);
      for (let k = 0; k < days; k++) {
        if ((days - 1 - k) % 14 !== 0) continue;
        el('line', { class: 'axis', x1: x(k), x2: x(k), y1: y(0), y2: y(0) + 4 }, svg);
        const label = el('text', { x: x(k), y: height - 6, 'text-anchor': 'middle' }, svg);
        label.textContent = dateFormat.format(dateOf(k));
      }

      const fx = (x(lastObserved) + x(lastObserved + 1)) / 2;
      el('line', { class: 'grid', x1: fx, x2: fx, y1: margin.top, y2: y(0) }, svg);
      const ftLabel = el('text', { x: fx + 4, y: 12 }, svg);
      ftLabel.textContent = 'Forecast';

      const linePath = (arr) => {
        let d = '';
        for (let k = 0; k < days; k++) {
          const v = atArr(p.name, arr, k);
          if (v === null) continue;
          d += `${d ? 'L' : 'M'}${x(k).toFixed(1)},${y(v).toFixed(1)}`;
        }
        return d;
      };
      const ribbonPath = (loArr, hiArr) => {
        const up = [], dn = [];
        for (let k = 0; k < days; k++) {
          const lo = atArr(p.name, loArr, k), hv = atArr(p.name, hiArr, k);
          if (lo === null || hv === null) continue;
          up.push(`${x(k).toFixed(1)},${y(hv).toFixed(1)}`);
          dn.push(`${x(k).toFixed(1)},${y(lo).toFixed(1)}`);
        }
        if (!up.length) return '';
        return `M${up.join('L')}L${dn.reverse().join('L')}Z`;
      };

      const lines = el('g', { 'clip-path': `url(#${clipId})` }, svg);
      let endLabelText = '';
      let lastK = null;
      let lastV = null;
      if (showFit) {
        const ft = fitSummary.trajectories[p.name];
        el('path', { class: 'ribbon90', d: ribbonPath(ft.q05, ft.q95) }, lines);
        el('path', { class: 'ribbon50', d: ribbonPath(ft.q25, ft.q75) }, lines);
        if (stanRef) el('path', { class: 'stan-ref', d: linePath(stanRef[p.name].q50) }, lines);
        el('path', { class: 'selected', d: linePath(ft.q50) }, lines);
        lastK = [...Array(days).keys()].reverse().find((k) => atArr(p.name, ft.q50, k) !== null);
        lastV = atArr(p.name, ft.q50, lastK);
        endLabelText = `Median: ${number(lastV)}`;
      } else {
        const sel = draws[selected].traj[p.name];
        draws.forEach((d, i) => {
          if (i === selected) return;
          el('path', { class: 'other', d: linePath(d.traj[p.name]) }, lines);
          if (d.traj[p.name].some((v) => v > top)) clipped++;
        });
        el('path', { class: 'selected', d: linePath(sel) }, lines);
        lastK = [...Array(days).keys()].reverse().find((k) => atArr(p.name, sel, k) !== null);
        lastV = atArr(p.name, sel, lastK);
        endLabelText = `Draw ${selected + 1}: ${number(lastV)}`;
      }
      el('circle', { class: 'end-dot', cx: x(lastK), cy: y(lastV), r: 4 }, svg);
      const endLabel = el('text', { class: 'direct', x: x(lastK) + 8, y: y(lastV) + 4 }, svg);
      endLabel.textContent = endLabelText;

      if (p.data) {
        let peak = null;
        for (const [k, v] of observed) {
          el('circle', { class: 'observed', cx: x(k), cy: y(v), r: 3.5 }, svg);
          if (!peak || v > peak[1]) peak = [k, v];
        }
        if (peak) {
          const t = el('text', { class: 'direct', x: x(peak[0]), y: y(peak[1]) - 9, 'text-anchor': 'middle' }, svg);
          t.textContent = 'Reported';
        }
      }
      buildLegend(legend, p, clipped);

      const cross = el('line', { class: 'crosshair', y1: margin.top, y2: y(0), visibility: 'hidden' }, svg);
      const hit = el('rect', { x: margin.left, y: 0, width: width - margin.left - margin.right, height, fill: 'transparent' }, svg);
      const toDay = (event) => {
        const box = svg.getBoundingClientRect();
        const px = ((event.clientX - box.left) / box.width) * width;
        return Math.max(0, Math.min(days - 1, Math.round(((px - margin.left) / (width - margin.left - margin.right)) * (days - 1))));
      };
      hit.addEventListener('pointermove', (event) => showAt(toDay(event), event.clientX, event.clientY));
      hit.addEventListener('pointerleave', hideTooltip);
      svg.onkeydown = (event) => {
        if (!['ArrowLeft', 'ArrowRight'].includes(event.key)) return;
        event.preventDefault();
        const k = Math.max(0, Math.min(days - 1, (hover ?? lastObserved) + (event.key === 'ArrowRight' ? 1 : -1)));
        const box = svg.getBoundingClientRect();
        showAt(k, box.left + (x(k) / width) * box.width, box.top + box.height / 3);
      };
      svg.onblur = hideTooltip;
      svg.cross = { line: cross, x };
    }
    if (hover !== null) moveCross(hover);
  }

  function moveCross(k) {
    for (const { svg } of figures) {
      svg.cross.line.setAttribute('x1', svg.cross.x(k));
      svg.cross.line.setAttribute('x2', svg.cross.x(k));
      svg.cross.line.setAttribute('visibility', 'visible');
    }
  }

  function showAt(k, cx, cy) {
    hover = k;
    moveCross(k);
    tooltip.replaceChildren();
    const head = document.createElement('div');
    head.className = 'tt-date';
    head.textContent = longDate.format(dateOf(k)) + (k > lastObserved ? ' · forecast' : '');
    tooltip.appendChild(head);
    const row = (colour, dot, value, label) => {
      const r = document.createElement('div');
      r.className = 'tt-row';
      const s = el('svg', { width: 14, height: 10, 'aria-hidden': 'true' });
      if (dot) el('circle', { cx: 7, cy: 5, r: 4, fill: colour }, s);
      else el('line', { x1: 0, x2: 14, y1: 5, y2: 5, stroke: colour, 'stroke-width': 2 }, s);
      const strong = document.createElement('strong');
      strong.textContent = value;
      const span = document.createElement('span');
      span.textContent = label;
      r.append(s, strong, span);
      tooltip.appendChild(r);
    };
    if (observed.has(k)) row('var(--series-2)', true, number(observed.get(k)), 'reported cases');
    const showFit = viewMode === 'fit' && fitSummary?.trajectories;
    for (const p of panels) {
      if (showFit) {
        const ft = fitSummary.trajectories[p.name];
        const med = atArr(p.name, ft.q50, k);
        const lo = atArr(p.name, ft.q05, k);
        const hi = atArr(p.name, ft.q95, k);
        if (med !== null) row('var(--series-1)', false, `${number(med)} (${number(lo)}–${number(hi)})`, `${p.unit}, median (90%)`);
      } else {
        const v = atArr(p.name, draws[selected].traj[p.name], k);
        if (v !== null) row('var(--series-1)', false, number(v), `${p.unit}, draw ${selected + 1}`);
      }
    }
    tooltip.style.display = 'block';
    const w = tooltip.offsetWidth;
    tooltip.style.left = `${Math.min(cx + 14, innerWidth - w - 8)}px`;
    tooltip.style.top = `${Math.max(8, cy - 20)}px`;
  }

  function hideTooltip() {
    hover = null;
    tooltip.style.display = 'none';
    for (const { svg } of figures) svg.cross?.line.setAttribute('visibility', 'hidden');
  }

  function renderTable() {
    const showFit = viewMode === 'fit' && fitSummary?.trajectories;
    const table = document.createElement('table');
    const caption = document.createElement('caption');
    caption.className = 'chart-sub';
    caption.style.textAlign = 'left';
    caption.style.padding = '8px 10px';
    caption.textContent = showFit
      ? `Posterior fit (${fitSummary.retained.toLocaleString('en-GB')} retained draws): median and 90% credible interval by day.`
      : `Initial draw ${selected + 1}: every day of the model's time axis.`;
    const header = table.createTHead().insertRow();
    const cols = showFit
      ? ['Date', 'Reported cases', 'Expected reports (50% [90%])', 'Infections (50% [90%])', 'Rt (50% [90%])']
      : ['Date', 'Reported cases (data)', 'Expected reported cases', 'Infections', 'Rt'];
    for (const t of cols) header.appendChild(Object.assign(document.createElement('th'), { textContent: t, scope: 'col' }));
    const body = table.createTBody();
    for (let k = 0; k < days; k++) {
      const r = body.insertRow();
      const cells = [
        dateFormat.format(dateOf(k)) + (k > lastObserved ? ' (forecast)' : ''),
        observed.has(k) ? String(observed.get(k)) : '',
        ...['obs_reports', 'infections', 'R'].map((name) => {
          if (showFit) {
            const ft = fitSummary.trajectories[name];
            const m50 = atArr(name, ft.q50, k);
            if (m50 === null) return '';
            return `${number(m50)} [${number(atArr(name, ft.q05, k))}–${number(atArr(name, ft.q95, k))}]`;
          }
          const v = atArr(name, draws[selected].traj[name], k);
          return v === null ? '' : v.toPrecision(4);
        }),
      ];
      cells.forEach((c, j) => {
        const cell = j === 0 ? Object.assign(document.createElement('th'), { scope: 'row' }) : document.createElement('td');
        cell.textContent = c;
        r.appendChild(cell);
      });
    }
    table.prepend(caption);
    $('table-wrap').replaceChildren(table);
  }

  const tableToggle = $('table-toggle');
  tableToggle.hidden = false;
  tableToggle.addEventListener('click', () => {
    const open = tableToggle.getAttribute('aria-expanded') !== 'true';
    tableToggle.setAttribute('aria-expanded', String(open));
    tableToggle.textContent = open ? 'Hide the table' : 'Show the values as a table';
    $('table-wrap').hidden = !open;
    if (open) renderTable();
  });

  function timeDraw(i) {
    if (timings.has(i)) return timings.get(i);
    const x = draws[i].x;
    for (let k = 0; k < 200; k++) m.epinow2_vg({ x, data }); // warm tier
    const t0 = performance.now();
    for (let k = 0; k < 200; k++) m.epinow2_vg({ x, data });
    let ms = (performance.now() - t0) / 200;
    const iters = Math.max(200, Math.ceil(250 / Math.max(ms, 1e-6)));
    const t1 = performance.now();
    for (let k = 0; k < iters; k++) m.epinow2_vg({ x, data });
    ms = (performance.now() - t1) / iters;
    const result = { us: ms * 1000, iters };
    timings.set(i, result);
    return result;
  }

  function showTiles() {
    const d = draws[selected];
    $('tile-value').textContent = d.value.toFixed(2);
    $('tile-value-note').textContent = `up to a constant; gradient norm ${Math.hypot(...d.gradient).toPrecision(3)} over ${d.gradient.length} parameters`;
    const t = timings.get(selected);
    $('tile-time').textContent = t ? `${t.us.toFixed(1)} µs` : 'measuring…';
    $('tile-time-note').textContent = t ? `per gradient at draw ${selected + 1}, mean of ${t.iters.toLocaleString('en-GB')} calls` : '';
  }

  function select(i) {
    selected = i;
    drawButtons.forEach((b, j) => b.setAttribute('aria-pressed', String(j === i)));
    render();
    if (!$('table-wrap').hidden) renderTable();
    showTiles();
    if (!timings.has(i)) setTimeout(() => { timeDraw(i); if (selected === i) showTiles(); }, 30);
  }

  function compareWithStan(trajectories) {
    if (!stanRef || !trajectories) return null;
    const out = {};
    for (const nm of ['R', 'infections', 'reports', 'obs_reports']) {
      let maxQFrac = 0, maxMedSd = 0;
      const ft = trajectories[nm], sr = stanRef[nm];
      for (let i = 0; i < sr.q50.length; i++) {
        const w = Math.max(1e-12, sr.q95[i] - sr.q05[i]);
        const sd = Math.max(1e-12, sr.sd[i]);
        for (const q of ['q05', 'q25', 'q50', 'q75', 'q95']) {
          maxQFrac = Math.max(maxQFrac, Math.abs(ft[q][i] - sr[q][i]) / w);
        }
        maxMedSd = Math.max(maxMedSd, Math.abs(ft.q50[i] - sr.q50[i]) / sd);
      }
      out[nm] = { maxQFracPct: 100 * maxQFrac, maxMedSd };
    }
    return out;
  }

  $('tile-stan').textContent = worst === 0 ? '0 (identical)' : worst.toExponential(1);
  $('tiles').hidden = false;
  statusLine.textContent = `Module loaded in ${loadMs.toFixed(0)} ms; all ${draws.length} initial draws evaluated against Stan in ${(evaluatedMs - loadMs).toFixed(0)} ms.`;
  writeAbout(model, inputs);
  new ResizeObserver(() => render()).observe(charts);
  select(0);

  const workerCheck = await checkWorker(draws);
  const fitHandle = setUpFit(model, workerCheck, (summary) => {
    fitSummary = summary;
    const vsStan = compareWithStan(summary.trajectories);
    if (vsStan) {
      $('diag-stan').textContent = `${vsStan.R.maxQFracPct.toFixed(2)}% (95%w)`;
      $('diag-stan-wrap').hidden = false;
    }
    if (summary.trajectories) {
      $('mode-tabs').hidden = false;
      modeFitBtn.disabled = false;
      viewMode = 'fit';
      updateModeUI();
      render();
      if (!$('table-wrap').hidden) renderTable();
    }
    window.__fitDone = true;
    window.__fitSummary = { ...summary, trajectories: undefined, vsStan };
  });
  window.__pageReady = true;

  if (reportTag) {
    await new Promise((r) => setTimeout(r, 80));
    const t = timeDraw(0);
    let fitReport = null;
    if (autoFit && fitHandle.canRun) {
      const done = await fitHandle.runToCompletion();
      const vsStan = compareWithStan(done.trajectories);
      fitReport = {
        stopped: done.stopped, learned: done.learned, status: done.status,
        calls: done.calls, counted: done.counted, cut: done.cut,
        retained: done.retained, divRetained: done.divRetained,
        divPct: 100 * done.divRetained / Math.max(1, done.retained),
        essBulk: done.essBulk, essTail: done.essTail, rhat: done.rhat,
        elapsedMs: done.elapsedMs, vsStan,
        rMedianEnd: done.trajectories?.R?.q50?.at(-1) ?? null,
        rMedianStart: done.trajectories?.R?.q50?.[0] ?? null,
      };
    }
    await post('summary', JSON.stringify({
      userAgent: navigator.userAgent,
      loadMs, evaluateMs: evaluatedMs - loadMs,
      worstScaledDifferenceFromStan: worst, perDraw: differences,
      values: draws.map((d) => d.value),
      gradientBits: draws.map((d) => hex(d.gradient)),
      trajectoryLengths: Object.fromEntries(Object.entries(draws[0].traj).map(([k, v]) => [k, v.length])),
      gradientMicroseconds: t.us, gradientRepeats: t.iters,
      chartWidth: charts.clientWidth,
      workerCheck,
      fitEnabled: Boolean(model.fit?.enabled),
      fitReport,
    }, null, 1));
    await post('done', '');
  }
}

function checkWorker(draws) {
  const started = performance.now();
  return new Promise((resolve) => {
    let worker;
    const finish = (result) => { worker?.terminate(); resolve({ ...result, ms: performance.now() - started }); };
    const timer = setTimeout(() => finish({ ok: false, error: 'no answer within 60 s' }), 60000);
    try {
      worker = new Worker('fit_worker.mjs', { type: 'module' });
    } catch (e) {
      clearTimeout(timer);
      finish({ ok: false, error: String(e.message || e) });
      return;
    }
    worker.onerror = (e) => { clearTimeout(timer); finish({ ok: false, error: e.message || 'worker failed to load' }); };
    worker.onmessage = ({ data }) => {
      clearTimeout(timer);
      if (data.type !== 'checked') return finish({ ok: false, error: data.message || data.type });
      const mismatches = data.results
        .map((r, i) => (r.status === draws[i].status && Object.is(r.value, draws[i].value)
          && r.gradientBits === hex(draws[i].gradient) ? null : i + 1))
        .filter(Boolean);
      finish({ ok: mismatches.length === 0, draws: data.results.length, mismatches, step1: data.step1 });
    };
    worker.postMessage({ type: 'check' });
  });
}

function setUpFit(model, workerCheck, onFinished) {
  const fit = model.fit ?? { enabled: false, reason: 'this build has no sampler module' };
  const button = $('fit-button');
  const resumeBtn = $('resume-button');
  const bars = $('fit-bars');
  const barLearn = $('bar-learn');
  const barLearnVal = $('bar-learn-val');
  const barSample = $('bar-sample');
  const barSampleVal = $('bar-sample-val');
  const status = $('fit-status');
  const diag = $('fit-diag');

  $('fit').hidden = false;
  $('fit-note').textContent = fit.enabled
    ? `Runs ${meta.chains} coupled chains in one Web Worker using PreWarmupHMC's ${meta.family} and ReactiveKernelMethods' runResumable driver. Warm-up ends when the chart stops improving; sampling ends when min bulk & tail ESS ≥ ${meta.ess} and max R-hat < ${meta.rhat}.`
    : `Switched off: ${fit.reason}`;
  $('worker-note').textContent = workerCheck.ok
    ? `Worker check passed (${workerCheck.ms.toFixed(0)} ms): all ${workerCheck.draws} draws match main-thread values and gradient bits; fixed-state online_step call 1 reached phase ${workerCheck.step1?.phase}.`
    : `Worker check failed: ${workerCheck.error ?? `draws ${workerCheck.mismatches.join(', ')} differ`}.`;

  const canRun = Boolean(fit.enabled && workerCheck.ok);
  button.disabled = !canRun;
  if (!canRun) return { canRun: false };

  let worker = null;
  let running = false;
  let savedResume = null;
  let completionResolvers = [];

  function ensureWorker() {
    if (!worker) worker = new Worker('fit_worker.mjs', { type: 'module' });
    return worker;
  }

  function startFit(resumeState = null) {
    const w = ensureWorker();
    running = true;
    savedResume = null;
    resumeBtn.hidden = true;
    bars.hidden = false;
    if (!resumeState) {
      diag.hidden = true;
      barLearn.value = 0; barLearnVal.textContent = '0%';
      barSample.value = 0; barSampleVal.textContent = '0%';
    }
    button.textContent = 'Stop fit';
    status.textContent = resumeState ? 'Resuming fit…' : 'Starting 4-chain evidence-ended fit…';

    w.onerror = (e) => {
      running = false;
      button.textContent = 'Fit in this browser';
      status.textContent = `Worker error: ${e.message || 'failed'}`;
      for (const r of completionResolvers.splice(0)) r.reject(new Error(status.textContent));
    };
    w.onmessage = ({ data }) => {
      if (data.type === 'progress') {
        const l = Math.max(0, Math.min(1, data.learning || 0));
        const p = Math.max(0, Math.min(1, data.progress || 0));
        barLearn.value = l;
        barLearnVal.textContent = `${(100 * l).toFixed(0)}%`;
        barSample.value = p;
        barSampleVal.textContent = `${(100 * p).toFixed(0)}%`;
        const essTxt = Number.isFinite(data.essBulk)
          ? `bulk ESS ${data.essBulk.toFixed(0)}, tail ESS ${data.essTail.toFixed(0)}, R-hat ${data.rhat.toFixed(4)}`
          : 'waiting for first ESS look';
        const phaseTxt = data.phase <= 1 ? 'learning chart' : 'sampling stream';
        status.textContent = `Call ${data.calls} (${phaseTxt}, ${(data.elapsedMs / 1000).toFixed(1)} s): ${data.kept.toLocaleString('en-GB')} kept draws · ${essTxt}.`;
      } else if (data.type === 'finished') {
        running = false;
        button.textContent = 'Fit in this browser';
        if (data.stopped && data.resumeState) {
          savedResume = data.resumeState;
          resumeBtn.hidden = false;
          status.textContent = `Stopped after ${(data.elapsedMs / 1000).toFixed(1)} s (${data.calls} calls). Click Resume fit to continue bit-for-bit.`;
        } else {
          barLearn.value = 1; barLearnVal.textContent = '100%';
          barSample.value = 1; barSampleVal.textContent = '100%';
          const countedN = data.counted.filter(Boolean).length;
          const divPct = (100 * data.divRetained / Math.max(1, data.retained)).toFixed(2);
          status.textContent = `Converged on evidence in ${(data.elapsedMs / 1000).toFixed(1)} s (${data.calls} calls, ${countedN}/${meta.chains} chains counted, ${data.retained.toLocaleString('en-GB')} retained draws).`;
          $('diag-rhat').textContent = Number.isFinite(data.rhat) ? data.rhat.toFixed(4) : '–';
          $('diag-bulk').textContent = Number.isFinite(data.essBulk) ? data.essBulk.toFixed(0) : '–';
          $('diag-tail').textContent = Number.isFinite(data.essTail) ? data.essTail.toFixed(0) : '–';
          $('diag-div').textContent = `${data.divRetained} (${divPct}%)`;
          $('diag-draws').textContent = `${data.retained.toLocaleString('en-GB')} (${countedN}×${data.cut})`;
          $('diag-time').textContent = `${(data.elapsedMs / 1000).toFixed(1)} s`;
          diag.hidden = false;
        }
        onFinished(data);
        for (const r of completionResolvers.splice(0)) r.resolve(data);
      } else if (data.type === 'error') {
        running = false;
        button.textContent = 'Fit in this browser';
        status.textContent = `Fit failed: ${data.message}`;
        for (const r of completionResolvers.splice(0)) r.reject(new Error(data.message));
      }
    };
    w.postMessage({ type: 'fit', resume: resumeState });
  }

  button.addEventListener('click', () => {
    if (running) {
      status.textContent = 'Stopping after current call…';
      worker?.postMessage({ type: 'stop' });
      return;
    }
    startFit(null);
  });
  resumeBtn.addEventListener('click', () => {
    if (!running && savedResume) startFit(savedResume);
  });

  return {
    canRun: true,
    runToCompletion() {
      return new Promise((resolve, reject) => {
        completionResolvers.push({ resolve, reject });
        if (!running) startFit(null);
      });
    },
  };
}

function writeAbout(model, inputs) {
  const about = $('about');
  const build = model.build;
  const heading = document.createElement('h2');
  heading.textContent = 'About this page';
  const list = document.createElement('ul');
  const stepLines = build.cpp_sizes?.online_step?.lines;
  const items = [
    `Data and settings: ${inputs.description}`,
    `EpiNow2 ${inputs.epinow2_version} prepared the data; ${inputs.observed_days} days of observations from ${inputs.first_date}, a ${inputs.horizon}-day forecast and ${inputs.seeding_time} seeding days.`,
    `Upstream toolchain: ReactiveKernels ${build.rk_version} (${build.rk_commit.slice(0, 9)}), ReactiveKernelsPPL ${build.rkppl_version}, ReactiveKernelMethods ${build.rkm_version} (${build.rkm_commit.slice(0, 7)}), PreWarmupHMC ${build.prewarmuphmc_version} (${build.prewarmuphmc_commit.slice(0, 7)}), static Enzyme plugin SHA-256 ${build.enzyme_plugin_sha256.slice(0, 12)}…, Boost.Math digamma, ${build.clang}.`,
    `WebAssembly module: ${(model.wasm_bytes / 1024).toFixed(0)} KB (SHA-256 ${model.wasm_sha256.slice(0, 12)}…), 0 imports (wasi-libc and compiler-rt linked in), exporting ${build.entries.join(', ')}. Emitted online_step C++ is ${stepLines?.toLocaleString('en-GB') ?? '–'} lines against ${build.primary_jl_lines?.toLocaleString('en-GB') ?? '–'} lines in primary.jl.`,
    'No local wasm glue: bindings, driver (runResumable) and packed-layout reader (unpackLayout) come directly from ReactiveKernels and ReactiveKernelMethods.',
    'Stan comparison: initial-draw trajectories are compared with Stan at the same parameter vectors; the fitted posterior is compared against an 8,000-draw EpiNow2 estimate_infections Stan reference fit of the same data.',
  ];
  for (const text of items) {
    const item = document.createElement('li');
    item.textContent = text;
    list.appendChild(item);
  }
  about.replaceChildren(heading, list);
}
