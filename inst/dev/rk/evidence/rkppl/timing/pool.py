"""Pool paired per-round ratios over every timing repeat of run_timing.sh.

For each configuration and pair of backends, prints the median of the
per-round ratios with a distribution-free 95% interval for that median
(binomial order statistics), the quartiles and the count; then each
backend's median microseconds per gradient. Also writes pooled.json.

Usage: pool.py OUT_DIR
"""
import json
import math
import statistics
import sys
from pathlib import Path

PAIRS = [
    ("RK_package", "Stan_native"),
    ("RK_earlier", "Stan_native"),
    ("RK_package", "RK_earlier"),
    ("RK_package_call", "Stan_call"),
    ("RK_package_call", "RK_package"),
    ("Stan_call", "Stan_native"),
]
BACKENDS = ["RK_package", "RK_package_call", "RK_earlier", "Stan_native", "Stan_call"]

out = Path(sys.argv[1])
paths = sorted(out.glob("r*/results.json"), key=lambda p: int(p.parent.name[1:]))
runs = [json.loads(p.read_text()) for p in paths]


def per_round(run, fixture, backend):
    return {t["round"]: 1e6 * t["elapsed"] / t["iterations"] for t in run["timings"]
            if t["fixture"] == fixture and t["backend"] == backend}


def median_interval(xs):
    xs, n = sorted(xs), len(xs)
    cdf, k = 0.0, 0
    while True:
        p = math.comb(n, k) / 2 ** n
        if cdf + p > 0.025:
            break
        cdf += p
        k += 1
    return xs[max(k - 1, 0)], xs[n - k] if k > 0 else xs[-1]


def summary(xs):
    lo, hi = median_interval(xs)
    q = statistics.quantiles(xs, n=4, method="inclusive")
    return {"median": statistics.median(xs), "ci95": [lo, hi], "quartiles": [q[0], q[2]], "n": len(xs)}


pooled = {"repeats": [p.parent.name for p in paths], "fixtures": {}}
fixtures = list(dict.fromkeys(t["fixture"] for t in runs[0]["timings"]))
print(f"repeats: {len(runs)}, {runs[0]['rounds']} rounds each")
for fixture in fixtures:
    entry = {"ratios": {}, "median_us": {}, "differences_us": {}}
    print(fixture)
    for a, b in PAIRS:
        ratios, differences = [], []
        for run in runs:
            ra, rb = per_round(run, fixture, a), per_round(run, fixture, b)
            ratios += [ra[k] / rb[k] for k in ra]
            differences += [ra[k] - rb[k] for k in ra]
        s = summary(ratios)
        d = summary(differences)
        entry["ratios"][f"{a}/{b}"] = s
        entry["differences_us"][f"{a}-{b}"] = d
        print(f"  {a} / {b}: {s['median']:.3f} (95% CI {s['ci95'][0]:.3f}-{s['ci95'][1]:.3f};"
              f" quartiles {s['quartiles'][0]:.3f}-{s['quartiles'][1]:.3f}; n={s['n']});"
              f" difference {d['median']:+.2f} us")
    for backend in BACKENDS:
        xs = [v for run in runs for v in per_round(run, fixture, backend).values()]
        entry["median_us"][backend] = statistics.median(xs)
        print(f"  {backend}: median {statistics.median(xs):.2f} us over {len(xs)} rounds")
    pooled["fixtures"][fixture] = entry
loads = [float(run["load_before"].split()[0]) for run in runs]
pooled["load_before_range"] = [min(loads), max(loads)]
print(f"1-minute load before each repeat: {min(loads):.1f}-{max(loads):.1f}")
(out / "pooled.json").write_text(json.dumps(pooled, indent=2))

# run_binding.sh's repeats, when present: each part's median microseconds
# per call over every round, and the within-round remainder.
binding = sorted(out.glob("binding/r*/binding.json"), key=lambda p: int(p.parent.name[1:]))
if binding:
    runs = [json.loads(p.read_text()) for p in binding]
    parts = ["RK_package", "RK_read", "R_call_floor", "RK_package_call"]
    pooled["binding"] = {"repeats": [p.parent.name for p in binding], "fixtures": {}}
    print(f"binding: {len(runs)} repeats, {runs[0]['rounds']} rounds each; median us per call")
    for fixture in fixtures:
        entry = {}
        for part in parts:
            xs = [v for run in runs for v in per_round(run, fixture, part).values()]
            entry[part] = summary(xs)
        rest = [v for run in runs for s in run["summaries"] if s["fixture"] == fixture
                for v in s["remainder_us"]["per_round"]]
        entry["remainder"] = summary(rest)
        pooled["binding"]["fixtures"][fixture] = entry
        print(f"  {fixture}: " + ", ".join(f"{k} {v['median']:.2f}" for k, v in entry.items()))
    (out / "pooled.json").write_text(json.dumps(pooled, indent=2))
