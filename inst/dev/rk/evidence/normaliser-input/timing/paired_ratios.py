"""Pool paired per-round ratios over every timing repeat present.

For each configuration and pair, prints the median paired ratio with a
distribution-free 95% interval for that median (binomial order statistics),
the quartiles, and the count. Usage: paired_ratios.py OUTPUT_DIR
"""
import json, math, statistics, sys
from pathlib import Path
O = Path(sys.argv[1])
dirs = sorted((O / "timing").glob("r*/results.json"), key=lambda p: int(p.parent.name[1:]))
runs = [json.loads(p.read_text()) for p in dirs]
def per_round(run, fixture, backend):
    return {t["round"]: t["elapsed"] / t["iterations"] for t in run["timings"]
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
    return f"{statistics.median(xs):.3f} (95% CI {lo:.3f}-{hi:.3f}; quartiles {q[0]:.3f}-{q[2]:.3f}; n={len(xs)})"
pairs = [("RK_normaliser_prepared", "RK_basis_staged"), ("RK_basis_staged", "RK_rk532_staged"),
         ("RK_normaliser_prepared", "RK_rk532_staged"),
         ("RK_normaliser_prepared", "Stan_cached_native"), ("RK_basis_staged", "Stan_cached_native")]
short = lambda b: b[3:] if b.startswith("RK_") else b
fixtures = list(dict.fromkeys(t["fixture"] for t in runs[0]["timings"]))
print(f"repeats: {len(runs)} ({', '.join(p.parent.name for p in dirs)}), five rounds each")
for fixture in fixtures:
    print(fixture)
    for a, b in pairs:
        ratios = []
        for run in runs:
            ra, rb = per_round(run, fixture, a), per_round(run, fixture, b)
            ratios += [ra[k] / rb[k] for k in ra]
        print(f"  {short(a)} / {short(b)}: {summary(ratios)}")
    for backend in ("Stan_cached_native", "RK_rk532_staged", "RK_basis_staged", "RK_normaliser_prepared"):
        xs = [1e6 * v for run in runs for v in per_round(run, fixture, backend).values()]
        print(f"  {backend}: median {statistics.median(xs):.2f} us over {len(xs)} rounds")
loads = [float(run["load_before"].split()[0]) for run in runs]
print(f"1-minute load before each repeat: {min(loads):.1f}-{max(loads):.1f}")
