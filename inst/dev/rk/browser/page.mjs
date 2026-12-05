// The page: evaluates every draw once, checks its trajectories against Stan's
// (recorded by prepare_inputs.R), and plots the selected draw against the
// others and the data. ?report=<tag> posts a summary to /result for the
// automated browser check (run_page_check.sh) and then marks it done.
import { instantiate, scaledDifference } from './model.mjs';

const $ = (id) => document.getElementById(id);
const reportTag = new URLSearchParams(location.search).get('report');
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
  const started = performance.now();
  const m = await instantiate(wasmBytes, model, inputs);
  const loadMs = performance.now() - started;

  const draws = inputs.draws.map((_, i) => ({ ...m.evaluate(i), traj: m.trajectories(i) }));
  const failed = draws.map((d, i) => (d.status ? `draw ${i + 1}: status ${d.status}` : null)).filter(Boolean);
  if (failed.length) throw new Error(`the density failed (${failed.join(', ')})`);
  const checked = ['R', 'infections', 'reports', 'obs_reports'];
  const differences = draws.map((d, i) => scaledDifference(d.traj, inputs.draws[i].stan, checked));
  const worst = Math.max(...differences);
  const evaluatedMs = performance.now() - started;

  // Time axis: the model's days start after the seeding days; infections
  // include them. Every trajectory's length is checked against that.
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
  const dateOf = (k) => start + k * DAY;              // k indexes the full axis
  const at = (name, traj, k) => {                     // value of `name` on axis day k
    const j = k - inputs.seeding_time - offsets[name];
    return j >= 0 && j < traj[name].length ? traj[name][j] : null;
  };
  const observed = new Map();
  inputs.inputs.case_times.forEach((t, j) => observed.set(inputs.seeding_time + t - 1, inputs.inputs.cases[j]));
  const lastObserved = inputs.seeding_time + inputs.observed_days - 1;

  const panels = [
    { name: 'obs_reports', title: 'Reported cases', unit: 'expected cases',
      sub: 'Expected reported cases per day and the reported counts they are compared with',
      data: true, zero: true },
    { name: 'infections', title: 'Infections', unit: 'infections',
      sub: 'New infections per day, including the seeding days before the data', zero: true },
    { name: 'R', title: 'Reproduction number', unit: 'Rt',
      sub: 'Time-varying reproduction number', zero: true },
  ];

  let selected = 0;
  const timings = new Map();
  const drawButtons = inputs.draws.map((_, i) => {
    const b = document.createElement('button');
    b.type = 'button';
    b.textContent = String(i + 1);
    b.setAttribute('aria-label', `Draw ${i + 1}`);
    b.addEventListener('click', () => select(i));
    $('draws').appendChild(b);
    return b;
  });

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
    const key = (draw, text) => {
      const li = document.createElement('li');
      const s = el('svg', { width: 18, height: 10, 'aria-hidden': 'true' });
      draw(s);
      li.append(s, document.createTextNode(text));
      legend.appendChild(li);
    };
    key((s) => el('line', { x1: 0, x2: 18, y1: 5, y2: 5, stroke: 'var(--series-1)', 'stroke-width': 2, 'stroke-linecap': 'round' }, s), 'Selected draw');
    key((s) => el('line', { x1: 0, x2: 18, y1: 5, y2: 5, stroke: 'var(--muted)', 'stroke-width': 1 }, s), 'Other draws');
    if (p.data) key((s) => el('circle', { cx: 9, cy: 5, r: 4, fill: 'var(--series-2)' }, s), 'Reported cases (data)');
    const clipNote = document.createElement('li');
    clipNote.hidden = true;
    legend.appendChild(clipNote);
    const svg = el('svg', { class: 'plot', role: 'img', tabindex: 0 });
    svg.setAttribute('aria-label', `${p.title}: line chart by date. Use the arrow keys to read values; the table view lists them all.`);
    fig.append(head, legend, svg);
    charts.appendChild(fig);
    return { p, svg, clipNote };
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

  function render() {
    const width = Math.max(320, charts.clientWidth - 30);
    const height = 220;
    const margin = { top: 22, right: 92, bottom: 26, left: 48 };
    const x = (k) => margin.left + (k / (days - 1)) * (width - margin.left - margin.right);
    for (const { p, svg, clipNote } of figures) {
      svg.replaceChildren();
      svg.setAttribute('viewBox', `0 0 ${width} ${height}`);
      const sel = draws[selected].traj;
      // The scale fits every draw and the data, unless another draw peaks above
      // three times the selected draw's peak: then that draw is clipped and the
      // legend row says so.
      let hi = 0;
      for (let k = 0; k < days; k++) {
        const v = at(p.name, sel, k);
        if (v !== null) hi = Math.max(hi, v);
        if (p.data && observed.has(k)) hi = Math.max(hi, observed.get(k));
      }
      const all = Math.max(hi, ...draws.map((d) => Math.max(...d.traj[p.name])));
      if (all <= 3 * hi) hi = all;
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
      // forecast boundary
      const fx = (x(lastObserved) + x(lastObserved + 1)) / 2;
      el('line', { class: 'grid', x1: fx, x2: fx, y1: margin.top, y2: y(0) }, svg);
      const ft = el('text', { x: fx + 4, y: 12 }, svg);
      ft.textContent = 'Forecast';
      const path = (traj) => {
        let d = '';
        for (let k = 0; k < days; k++) {
          const v = at(p.name, traj, k);
          if (v === null) continue;
          d += `${d ? 'L' : 'M'}${x(k).toFixed(1)},${y(v).toFixed(1)}`;
        }
        return d;
      };
      const lines = el('g', { 'clip-path': `url(#${clipId})` }, svg);
      let clipped = 0;
      draws.forEach((d, i) => {
        if (i === selected) return;
        el('path', { class: 'other', d: path(d.traj) }, lines);
        if (d.traj[p.name].some((v) => v > top)) clipped++;
      });
      el('path', { class: 'selected', d: path(sel) }, lines);
      const lastK = [...Array(days).keys()].reverse().find((k) => at(p.name, sel, k) !== null);
      const lastV = at(p.name, sel, lastK);
      el('circle', { class: 'end-dot', cx: x(lastK), cy: y(lastV), r: 4 }, svg);
      const endLabel = el('text', { class: 'direct', x: x(lastK) + 8, y: y(lastV) + 4 }, svg);
      endLabel.textContent = `Draw ${selected + 1}: ${number(lastV)}`;
      if (p.data) {
        let peak = null;
        for (const [k, v] of observed) {
          el('circle', { class: 'observed', cx: x(k), cy: y(v), r: 4 }, svg);
          if (!peak || v > peak[1]) peak = [k, v];
        }
        if (peak) {
          const t = el('text', { class: 'direct', x: x(peak[0]), y: y(peak[1]) - 9, 'text-anchor': 'middle' }, svg);
          t.textContent = 'Reported';
        }
      }
      clipNote.hidden = !clipped;
      clipNote.textContent = `${clipped} other draw${clipped > 1 ? 's' : ''} rise${clipped > 1 ? '' : 's'} above this scale`;
      const cross = el('line', { class: 'crosshair', y1: margin.top, y2: y(0), visibility: 'hidden' }, svg);
      // hit area: the whole plot, so the reader aims at a date, not a line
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
    const sel = draws[selected].traj;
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
    for (const p of panels) {
      const v = at(p.name, sel, k);
      if (v !== null) row('var(--series-1)', false, number(v), `${p.unit}, draw ${selected + 1}`);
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
    const sel = draws[selected].traj;
    const table = document.createElement('table');
    const caption = document.createElement('caption');
    caption.className = 'chart-sub';
    caption.style.textAlign = 'left';
    caption.style.padding = '8px 10px';
    caption.textContent = `Draw ${selected + 1}: every day of the model's time axis.`;
    const header = table.createTHead().insertRow();
    for (const t of ['Date', 'Reported cases (data)', 'Expected reported cases', 'Infections', 'Rt'])
      header.appendChild(Object.assign(document.createElement('th'), { textContent: t, scope: 'col' }));
    const body = table.createTBody();
    for (let k = 0; k < days; k++) {
      const r = body.insertRow();
      const cells = [
        dateFormat.format(dateOf(k)) + (k > lastObserved ? ' (forecast)' : ''),
        observed.has(k) ? String(observed.get(k)) : '',
        ...['obs_reports', 'infections', 'R'].map((name) => {
          const v = at(name, sel, k);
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
    m.time(i, 200, () => performance.now());          // warm the optimising tier
    let iters = 200;
    let ms = m.time(i, iters, () => performance.now());
    iters = Math.max(200, Math.ceil(300 / Math.max(ms, 1e-6)));
    ms = m.time(i, iters, () => performance.now());
    const result = { us: ms * 1000, iters };
    timings.set(i, result);
    return result;
  }

  function showTiles() {
    const d = draws[selected];
    $('tile-value').textContent = d.value.toFixed(2);
    $('tile-value-note').textContent = `up to a constant; gradient length ${Math.hypot(...d.gradient).toPrecision(3)} over ${d.gradient.length} parameters`;
    const t = timings.get(selected);
    $('tile-time').textContent = t ? `${t.us.toFixed(1)} µs` : 'measuring…';
    $('tile-time-note').textContent = t ? `per gradient at this draw, mean of ${t.iters.toLocaleString('en-GB')} repeats` : '';
  }

  function select(i) {
    selected = i;
    drawButtons.forEach((b, j) => b.setAttribute('aria-pressed', String(j === i)));
    render();
    if (!$('table-wrap').hidden) renderTable();
    showTiles();
    if (!timings.has(i)) setTimeout(() => { timeDraw(i); if (selected === i) showTiles(); }, 30);
  }

  $('tile-stan').textContent = worst === 0 ? '0 (identical)' : worst.toExponential(1);
  $('tiles').hidden = false;
  statusLine.textContent = `Model loaded in ${loadMs.toFixed(0)} ms; all ${draws.length} draws evaluated, with their trajectories, in ${(evaluatedMs - loadMs).toFixed(0)} ms.`;
  writeAbout(model, inputs);
  new ResizeObserver(() => render()).observe(charts);
  select(0);
  const workerCheck = await checkWorker(draws);
  setUpFit(model, workerCheck);

  if (reportTag) {
    await new Promise((r) => setTimeout(r, 100));
    const t = timeDraw(0);
    await post('summary', JSON.stringify({
      userAgent: navigator.userAgent,
      loadMs, evaluateMs: evaluatedMs - loadMs,
      worstScaledDifferenceFromStan: worst, perDraw: differences,
      values: draws.map((d) => d.value),
      gradientBits: draws.map((d) => Array.from(new Uint8Array(d.gradient.buffer, d.gradient.byteOffset, d.gradient.byteLength), (b) => b.toString(16).padStart(2, '0')).join('')),
      trajectoryLengths: Object.fromEntries(Object.entries(draws[0].traj).map(([k, v]) => [k, v.length])),
      gradientMicroseconds: t.us, gradientRepeats: t.iters,
      chartWidth: charts.clientWidth,
      workerCheck,
      fitEnabled: Boolean(model.fit?.enabled),
    }, null, 1));
    await post('done', '');
  }
}

// The fit's worker evaluates the same fixed draws off the main thread, with no
// sampling, and must give the same status, value and gradient bits as the
// page's own evaluation.
function checkWorker(draws) {
  const hex = (x) =>
    Array.from(new Uint8Array(x.buffer, x.byteOffset, x.byteLength), (b) => b.toString(16).padStart(2, '0')).join('');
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
      finish({ ok: mismatches.length === 0, draws: data.results.length, mismatches });
    };
    worker.postMessage({ type: 'check' });
  });
}

// "Fit in this browser": one worker per chain, each running segments of
// transitions and returning their draws. Switched off unless model.json says
// otherwise, which build_page.sh does not do yet.
function setUpFit(model, workerCheck) {
  const fit = model.fit ?? { enabled: false, reason: 'this build has no sampler module' };
  const button = $('fit-button');
  const progress = $('fit-progress');
  const status = $('fit-status');
  $('fit').hidden = false;
  $('fit-note').textContent = fit.enabled
    ? `Runs ${fit.plan.chains} chains of ${fit.plan.warmup} warm-up and ${fit.plan.kept} kept transitions on this computer, one Web Worker per chain.`
    : `Switched off: ${fit.reason}`;
  $('worker-note').textContent = workerCheck.ok
    ? `The fit's worker loads here: it evaluated all ${workerCheck.draws} draws with the same values and gradient bits as this page (${workerCheck.ms.toFixed(0)} ms).`
    : `The fit's worker does not work here: ${workerCheck.error ?? `draws ${workerCheck.mismatches.join(', ')} differ from this page`}.`;
  button.disabled = !(fit.enabled && workerCheck.ok);
  if (button.disabled) return;
  const draws = [];
  let running = [];
  button.addEventListener('click', () => {
    if (running.length) {
      running.forEach((w) => w.postMessage({ type: 'stop' }));
      return;
    }
    const plan = fit.plan;
    const total = plan.chains * (plan.warmup + plan.kept);
    const done = new Array(plan.chains).fill(0);
    let finished = 0;
    draws.length = 0;
    progress.hidden = false;
    progress.value = 0;
    button.textContent = 'Stop the fit';
    running = Array.from({ length: plan.chains }, (_, chain) => {
      const w = new Worker('fit_worker.mjs', { type: 'module' });
      w.onmessage = ({ data }) => {
        if (data.type === 'segment') {
          done[chain] = data.done;
          if (data.phase === 'sampling') draws.push({ chain, positions: data.positions, stats: data.stats });
          const sum = done.reduce((a, b) => a + b, 0);
          progress.value = sum / total;
          status.textContent = `${sum.toLocaleString('en-GB')} of ${total.toLocaleString('en-GB')} transitions (chain ${chain + 1}: ${data.phase}).`;
        } else if (data.type === 'finished' || data.type === 'error') {
          if (data.type === 'error') status.textContent = `Chain ${chain + 1} stopped: ${data.message}`;
          w.terminate();
          if (++finished === plan.chains) {
            running = [];
            button.textContent = 'Fit in this browser';
            if (data.type === 'finished')
              status.textContent = `${data.stopped ? 'Stopped' : 'Done'}: ${draws.length} segments of kept draws from ${plan.chains} chains.`;
          }
        }
      };
      w.postMessage({ type: 'fit', chain, plan: { ...plan, seed: plan.seed + chain } });
      return w;
    });
  });
}

function writeAbout(model, inputs) {
  const about = $('about');
  const build = model.build;
  const heading = document.createElement('h2');
  heading.textContent = 'About this page';
  const list = document.createElement('ul');
  for (const text of [
    `Data and settings: ${inputs.description}`,
    `EpiNow2 ${inputs.epinow2_version} prepared the data; ${inputs.observed_days} days of data from ${inputs.first_date}, a ${inputs.horizon}-day forecast and ${inputs.seeding_time} seeding days.`,
    `Model: the ReactiveKernels ${build.rk_version} emission with static Enzyme gradients (plugin SHA-256 ${build.enzyme_plugin_sha256.slice(0, 12)}…), compiled to wasm32 (${(model.wasm_bytes / 1024).toFixed(0)} KB, SHA-256 ${model.wasm_sha256.slice(0, 12)}…). It imports nothing: the maths library (openlibm) and the allocator are compiled in.`,
    'The comparison with Stan uses Stan\'s own trajectories (R, infections, reports, obs_reports) at the same parameter values, recorded when the inputs were prepared.',
    ...(build.realloc === 'measurement-shim'
      ? ['Measurement build: this Enzyme declares realloc with a 64-bit size, which 32-bit WebAssembly rejects, so those calls go through a labelled measurement shim.']
      : []),
    'Development build: its digamma is a test implementation, not R\'s.',
  ]) {
    const item = document.createElement('li');
    item.textContent = text;
    list.appendChild(item);
  }
  about.replaceChildren(heading, list);
}
