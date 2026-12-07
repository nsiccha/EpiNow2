#!/usr/bin/env python3
"""Check builder-coordinate marshalling against a retained accepted library.

This diagnostic precedes the installed-package comparison. It reports raw
Stan differences, including the already measured implicit-Newton difference.
It neither compiles nor samples anything.
"""
import ctypes as C
import json
from pathlib import Path
import sys

points, schema_path, library, output = map(Path, sys.argv[1:])
schema = json.loads(schema_path.read_text())
groups = json.loads(points.read_text())
lib = C.CDLL(str(library.resolve()))
types = {"Float64": C.c_double, "Int64": C.c_int64, "Bool": C.c_bool}
signature = []
for name, kind in schema:
    if kind.startswith("Vector"):
        element = C.c_double if "Float64" in kind else C.c_int64
        signature += [C.POINTER(element), C.c_int64]
    else:
        signature += [types[kind]]
value = lib.epinow2_observation
value.argtypes = signature + [C.POINTER(C.c_double)]
value.restype = C.c_int
gradient = lib.epinow2_observation_gradient
gradient.argtypes = signature + [C.POINTER(C.c_double)]
gradient.restype = None


def number(x):
    return float(x) if x in ("Inf", "-Inf", "NaN") else x


results = {}
for name, group in groups.items():
    results[name] = []
    for point in group["points"]:
        data = dict(group["data"], q=point["q"])
        args, arrays = [], []
        for field, kind in schema:
            x = data[field]
            if kind.startswith("Vector"):
                element = C.c_double if "Float64" in kind else C.c_int64
                x = x if isinstance(x, list) else [x]
                a = (element * len(x))(*map(number, x))
                arrays.append(a)
                args.extend([a, len(a)])
            else:
                args.append(number(x))
        target = C.c_double()
        status = value(*args, C.byref(target))
        if status != 0:
            print(name, "status", status)
            results[name].append({"status": status})
            continue
        dq = (C.c_double * len(point["q"]))()
        gradient(*args, dq)
        residual = [s - r for s, r in zip(point["gradient"], dq)]
        attribution = point.get("growth_attribution")
        if attribution is not None:
            attribution = attribution if isinstance(attribution, list) else [attribution]
            corrected = [r - a for r, a in zip(residual, attribution)]
            assert max(map(abs, corrected), default=0) <= 5e-7, name
            assert max((abs(a) / (1 + abs(b)) for a, b in
                        zip(corrected, point["gradient"])), default=0) <= 2e-7, name
        results[name].append({
            "value": target.value, "gradient": list(dq),
            "stan_minus_rk": residual,
            "stan_minus_rk_value": point["value"] - target.value,
            "gradient_scaled": max(
                (abs(a) / (1 + abs(b)) for a, b in
                 zip(residual, point["gradient"])), default=0),
        })
    successful = [p for p in results[name] if "value" in p]
    if successful:
        offsets = [p["stan_minus_rk_value"] for p in successful]
        assert max(offsets) - min(offsets) <= 1e-9, name
        print(name, "density_offset_spread", max(offsets) - min(offsets),
              "gradient_scaled", max(p["gradient_scaled"] for p in successful))
output.write_text(json.dumps(results, indent=2) + "\n")
assert all("status" not in p for group in results.values() for p in group)
