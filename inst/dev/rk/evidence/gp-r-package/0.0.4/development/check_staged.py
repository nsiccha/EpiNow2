#!/usr/bin/env python3
"""Check the staged cut against the full cut, bit for bit, with the prepared basis.

Usage: check_staged.py LIBRARY SCHEMA_JSON REFERENCE_JSON [REGRESSION_REFERENCE_JSON] OUTPUT_JSON

For every reference point (and, with every new observation input at its off
value, every combined regression point) the basis comes from gp_basis; then
gp_staged's value and q gradient must equal gp_full's bit for bit, the inputs
and the basis must be unchanged, and a basis one entry short must give a
nonzero status when the GP is on. Nothing is compiled, fitted or sampled here.
"""
import ctypes as C
import json
import math
import struct
import sys

library, schema_path, reference_path = sys.argv[1:4]
regression_path = sys.argv[4] if len(sys.argv) == 6 else None
output = sys.argv[-1]
lib = C.CDLL(library)
schema = json.load(open(schema_path))
inputs = schema["inputs"]
f, i = C.c_double, C.c_int64
pf, pi = C.POINTER(f), C.POINTER(i)
scalars = {"Float64": f, "Int64": i, "Bool": C.c_bool}


def signature(fields):
    out = []
    for _, typ in fields:
        out += [pf if "Float64" in typ else pi, i] if typ.startswith("Vector") else [scalars[typ]]
    return out


full_sig = signature(inputs)
staged_sig = full_sig + [pf, i]
lib.gp_full.argtypes = full_sig + [pf]; lib.gp_full.restype = C.c_int
lib.gp_full_gradient.argtypes = full_sig + [pf]; lib.gp_full_gradient.restype = None
lib.gp_staged.argtypes = staged_sig + [pf]; lib.gp_staged.restype = C.c_int
lib.gp_staged_gradient.argtypes = staged_sig + [pf]; lib.gp_staged_gradient.restype = None
basis_fields = schema["basis_have"]
types = dict(inputs)
lib.gp_basis.argtypes = [scalars[types[k]] for k in basis_fields] + [pf, i, pi]
lib.gp_basis.restype = C.c_int
defaults = {"params_lower": [], "params_upper": [], "prior_dist": [], "prior_dist_params": [],
            "overdispersion_index": 0, "week_effect": 1, "obs_scale": False,
            "fraction_observed": 1.0, "fraction_index": 0}


def number(v):
    return math.inf if v in (None, "Inf") else (-math.inf if v == "-Inf" else v)


def bind(d):
    args, arrays = [], []
    for name, typ in inputs:
        v = d[name]
        if typ.startswith("Vector"):
            kind = f if "Float64" in typ else i
            v = v if isinstance(v, list) else [v]
            a = (kind * len(v))(*([float(number(x)) for x in v] if kind is f else [int(x) for x in v]))
            arrays.append(a); args += [a, len(a)]
        else:
            args.append({"Float64": lambda x: float(number(x)), "Bool": bool, "Int64": int}[typ](v))
    return args, arrays


def bits(x):
    return struct.pack("<d", x).hex()


def basis_of(d):
    scalar_args = [{"Float64": float, "Bool": bool, "Int64": int}[types[k]](number(d[k])) for k in basis_fields]
    n = i(0)
    assert lib.gp_basis(*scalar_args, None, 0, C.byref(n)) == 0
    table = (f * max(n.value, 1))()
    filled = i(0)
    assert lib.gp_basis(*scalar_args, table, n.value, C.byref(filled)) == 0 and filled.value == n.value
    return table, n.value


def check(d):
    args, arrays = bind(d)
    before = [bytes(a) for a in arrays]
    nq = len(d["q"]) if isinstance(d["q"], list) else 1
    value, staged_value = f(), f()
    gradient, staged_gradient = (f * nq)(), (f * nq)()
    table, n = basis_of(d)
    table_before = bytes(table)
    status = lib.gp_full(*args, C.byref(value))
    lib.gp_full_gradient(*args, gradient)
    staged_status = lib.gp_staged(*args, table, n, C.byref(staged_value))
    lib.gp_staged_gradient(*args, table, n, staged_gradient)
    assert status == 0 and staged_status == 0, (status, staged_status)
    assert [bytes(a) for a in arrays] == before and bytes(table) == table_before, "inputs changed"
    short = None
    if d["gp_on"] and n > 0:
        probe = f()
        short = lib.gp_staged(*args, table, n - 1, C.byref(probe))
        assert short != 0, "a short basis was accepted"
        again = f()
        assert lib.gp_staged(*args, table, n, C.byref(again)) == 0 and bits(again.value) == bits(staged_value.value)
    same = bits(value.value) == bits(staged_value.value) and \
        [bits(x) for x in gradient] == [bits(x) for x in staged_gradient]
    return {"basis_length": n, "bit_identical": same, "short_basis_status": short,
            "value_bits": bits(value.value), "gradient_bits": [bits(x) for x in gradient]}


results, total, same = [], 0, 0
sources = [("reference", reference_path)] + ([("regression", regression_path)] if regression_path else [])
for label, path in sources:
    for group in json.load(open(path))["groups"]:
        for k, p in enumerate(group["points"]):
            d = dict(group["data"]); d["q"] = p["q"]
            for key, v in defaults.items():
                d.setdefault(key, v)
            d.setdefault("day_of_week", [1] * int(d["n_time"]))
            r = check(d)
            r.update({"source": label, "group": group["name"], "point": k + 1})
            results.append(r); total += 1; same += r["bit_identical"]
json.dump({"status": "PASS" if same == total else "FAIL", "points": total, "staged_equals_full": same,
           "results": results, "fits": 0, "chains": 0}, open(output, "w"), indent=1)
print(f"staged cut bit-identical to the full cut at {same} of {total} points")
sys.exit(0 if same == total else 1)
