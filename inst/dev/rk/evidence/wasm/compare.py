"""Compare check outputs bitwise and by the gate's scaled error.
Usage: compare.py points.json out-a.txt out-b.txt [...]; the first output is
the baseline; each is also compared with the developer reference bits."""
import json
import math
import struct
import sys


def unbits(h):
    raw = bytes.fromhex(h)
    return [struct.unpack("<d", raw[k:k + 8])[0] for k in range(0, len(raw), 8)]


def scaled(xs, ys):
    worst = 0.0
    for x, y in zip(xs, ys):
        if (math.isnan(x) and math.isnan(y)) or x == y:
            continue
        worst = max(worst, abs(x - y) / (1 + abs(y)) if math.isfinite(x - y) else math.inf)
    return worst


def load(path):
    rows = {}
    for line in open(path):
        i, s, vn, g = line.split()
        v, n = unbits(vn)
        rows[int(i)] = {"status": int(s), "value": v, "norm": n, "grad": unbits(g),
                        "bits": vn[:16] + g}
    return rows


index = json.load(open(sys.argv[1]))
outs = [(p, load(p)) for p in sys.argv[2:]]
base_name, base = outs[0]
for name, rows in outs:
    ref_v = max(scaled([rows[i]["value"]], unbits(p["value_bits"])) for i, p in enumerate(index))
    ref_g = max(scaled(rows[i]["grad"], unbits(p["gradient_bits"])) for i, p in enumerate(index))
    ref_bits = sum(rows[i]["bits"] == p["value_bits"] + p["gradient_bits"]
                   for i, p in enumerate(index))
    line = (f"{name}: statuses {sorted(set(r['status'] for r in rows.values()))}; "
            f"vs developer reference: max value scaled error {ref_v:.3g}, "
            f"max gradient scaled error {ref_g:.3g}, bit-identical points {ref_bits}/{len(index)}")
    if name != base_name:
        same = sum(rows[i]["bits"] == base[i]["bits"] and rows[i]["norm"] == base[i]["norm"]
                   for i in rows)
        dv = max(scaled([rows[i]["value"]], [base[i]["value"]]) for i in rows)
        dg = max(scaled(rows[i]["grad"], base[i]["grad"]) for i in rows)
        line += (f"; vs {base_name}: bit-identical points {same}/{len(rows)}, "
                 f"max value scaled difference {dv:.3g}, max gradient scaled difference {dg:.3g}")
    print(line)
