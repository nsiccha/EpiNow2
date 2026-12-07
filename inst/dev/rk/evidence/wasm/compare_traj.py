"""Compare trajectory outputs (traj mode) bitwise and by the gate's scaled error.
Usage: compare_traj.py <abi header> out-a.txt out-b.txt [...]; the first
output is the baseline. Prints one summary line per later output and per
trajectory."""
import math
import re
import struct
import sys

ports = re.findall(r"\nuint32_t epinow2_(\w+)\(", open(sys.argv[1]).read())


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
        parts = line.split()
        i, port, status, length = map(int, parts[:4])
        rows[i, port] = (status, length, parts[4] if len(parts) > 4 else "")
    return rows


base_name, *others = sys.argv[2:]
base = load(base_name)
for name in others:
    rows = load(name)
    assert rows.keys() == base.keys(), name
    print(f"{name} against {base_name}:")
    for p, port in enumerate(ports):
        keys = [k for k in rows if k[1] == p]
        status = sum(rows[k][0] != base[k][0] for k in keys)
        length = sum(rows[k][0] == base[k][0] and rows[k][1] != base[k][1] for k in keys)
        same = sum(rows[k] == base[k] for k in keys)
        worst = max(scaled(unbits(rows[k][2]), unbits(base[k][2])) for k in keys
                    if rows[k][:2] == base[k][:2])
        print(f"  epinow2_{port}: {same}/{len(keys)} bit-identical, status mismatches {status}, "
              f"length mismatches {length}, max scaled difference {worst:.3g}")
