#!/usr/bin/env python3
"""Gate the prepared count-normaliser layout at the retained developer points.

Usage: gate_normaliser_input.py NEW_LIB NEW_SCHEMA OLD_LIB OLD_SCHEMA REFERENCE OUTPUT

NEW_LIB's density takes the prepared GP basis and the prepared weighted count
normaliser; its count_log_normaliser cut prepares the latter. OLD_LIB is the
same RK/Enzyme generation in the basis-input layout, whose density computes
the normaliser itself. Checks, per point:
- the normaliser against an independent sum of -lgamma(y + 1) in Python;
- the density gradient bits against OLD_LIB's (the normaliser is constant in
  q, so the gradient must not change) and the density value against OLD_LIB's
  at a scaled tolerance, since the sum is regrouped;
- value and gradient against the accepted developer reference (scaled error);
- every trajectory's status, length and bits against OLD_LIB's;
- three-repeat identity of every cut and input preservation.
"""
import ctypes as C
import hashlib
import json
import math
import struct
import sys
from pathlib import Path

new_path, new_schema_path, old_path, old_schema_path, reference_path, output = map(Path, sys.argv[1:])
schema = json.loads(new_schema_path.read_text())
old_schema = json.loads(old_schema_path.read_text())
assert schema["inputs"] == old_schema["inputs"], "layouts must share one model input list"
assert schema["basis_have"] == old_schema["basis_have"]
assert schema["trajectories"] == old_schema["trajectories"]
inputs, basis_have, trajectories = schema["inputs"], schema["basis_have"], schema["trajectories"]
normaliser_have = schema["normaliser_have"]
types = dict(inputs)
reference = json.loads(reference_path.read_text())
assert reference["schema"] == inputs
new, old = C.CDLL(str(new_path.resolve())), C.CDLL(str(old_path.resolve()))
f, i64, b = C.c_double, C.c_int64, C.c_bool
pf, pi = C.POINTER(f), C.POINTER(i64)
scalar = {"Float64": f, "Int64": i64, "Bool": b}
VALUE_TOLERANCE = 1e-13


def sig(names):
    out = []
    for n in names:
        t = types[n]
        out += [pf if "Float64" in t else pi, i64] if t.startswith("Vector") else [scalar[t]]
    return out


model = sig([n for n, _ in inputs])
new.gp_staged.argtypes = model + [pf, i64, f, pf]
new.gp_staged_gradient.argtypes = model + [pf, i64, f, pf]
new.count_log_normaliser.argtypes = sig(normaliser_have) + [pf]
new.count_log_normaliser.restype = C.c_int
old.gp_staged.argtypes = model + [pf, i64, pf]
old.gp_staged_gradient.argtypes = model + [pf, i64, pf]
for lib in (new, old):
    lib.gp_staged.restype = C.c_int
    lib.gp_staged_gradient.restype = None
    lib.gp_basis.argtypes = sig(basis_have) + [pf, i64, pi]
    lib.gp_basis.restype = C.c_int
    for port in trajectories:
        fn = getattr(lib, f"epinow2_{port}")
        fn.argtypes, fn.restype = model + [pf, i64, pf, i64, pi], C.c_int


def number(x):
    if isinstance(x, str):
        return {"Inf": float("inf"), "-Inf": float("-inf"), "NaN": float("nan")}[x]
    return x


def bind(data, names):
    args, keep = [], []
    for n in names:
        t, x = types[n], data[n]
        if t.startswith("Vector"):
            xs = x if isinstance(x, list) else [x]
            arr = (f * len(xs))(*[float(number(v)) for v in xs]) if "Float64" in t \
                else (i64 * len(xs))(*[int(number(v)) for v in xs])
            keep.append(arr)
            args += [arr, len(xs)]
        elif t == "Bool":
            args.append(bool(number(x)))
        elif t == "Int64":
            args.append(int(number(x)))
        else:
            args.append(float(number(x)))
    return args, keep


def bits(xs):
    return b"".join(struct.pack("<d", x) for x in xs).hex()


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


def density(lib, args, prepared, nq):
    out, dq = f(), (f * nq)()
    status = lib.gp_staged(*args, *prepared, C.byref(out))
    lib.gp_staged_gradient(*args, *prepared, dq)
    return status, bits([out.value]), bits(list(dq)), out.value, list(dq)


def normaliser(nargs):
    out = f()
    status = new.count_log_normaliser(*nargs, C.byref(out))
    return status, out.value


def vector_cut(call):
    n = i64(-1)
    status = call(None, 0, C.byref(n))
    if status != 0:
        return status, None
    values = (f * n.value)()
    filled = i64(n.value)
    status = call(values, n.value, C.byref(filled))
    assert status != 0 or filled.value == n.value
    return status, (list(values) if status == 0 else None)


results, counts = [], dict(points=0, nonzero_status=0, old_status_mismatches=0,
                          repeat_failures=0, input_mutations=0,
                          normaliser_nonzero_status=0, normaliser_repeat_failures=0,
                          old_gradient_bit_mismatches=0, old_value_identical=0,
                          old_value_beyond_tolerance=0, reference_bit_identical=0,
                          trajectory_calls=0, trajectory_status_mismatches=0,
                          trajectory_length_mismatches=0, trajectory_bit_mismatches=0)
worst = dict(normaliser=0.0, old_value=0.0, value=0.0, gradient=0.0)
for point in reference["points"]:
    data = dict(point["data"], q=point["q"])
    nq = len(point["q"])
    bargs, _ = bind(data, basis_have)
    status, basis_values = vector_cut(lambda r, c, l: new.gp_basis(*bargs, r, c, l))
    assert status == 0, ("basis", point["name"])
    _, old_basis = vector_cut(lambda r, c, l: old.gp_basis(*bargs, r, c, l))
    assert bits(basis_values) == bits(old_basis), ("basis differs", point["name"])
    basis = (f * len(basis_values))(*basis_values)
    nb = len(basis_values)
    nargs, nkeep = bind(data, normaliser_have)
    n_status, n_value = normaliser(nargs)
    counts["normaliser_nonzero_status"] += n_status != 0
    counts["normaliser_repeat_failures"] += any(
        bits([normaliser(nargs)[1]]) != bits([n_value]) for _ in range(3))
    cases = data["cases"] if isinstance(data["cases"], list) else [data["cases"]]
    expected = float(number(data["obs_weight"])) * sum(-math.lgamma(int(number(y)) + 1.0) for y in cases)
    worst["normaliser"] = max(worst["normaliser"], scaled([n_value], [expected]))
    args, keep = bind(data, [n for n, _ in inputs])
    before = [bytes(a) for a in keep + nkeep] + [bytes(basis)]
    status, vb, gb, value, gradient = density(new, args, (basis, nb, n_value), nq)
    repeat_ok = all(density(new, args, (basis, nb, n_value), nq)[:3] == (status, vb, gb) for _ in range(3))
    o_status, ovb, ogb, o_value, _ = density(old, args, (basis, nb), nq)
    old_value_error = scaled([value], [o_value])
    counts["points"] += 1
    counts["nonzero_status"] += status != 0
    counts["old_status_mismatches"] += status != o_status
    counts["repeat_failures"] += not repeat_ok
    counts["old_gradient_bit_mismatches"] += gb != ogb
    counts["old_value_identical"] += vb == ovb
    counts["old_value_beyond_tolerance"] += old_value_error > VALUE_TOLERANCE
    counts["reference_bit_identical"] += vb == point["value_bits"] and gb == point["gradient_bits"]
    worst["old_value"] = max(worst["old_value"], old_value_error)
    worst["value"] = max(worst["value"], scaled([value], unbits(point["value_bits"])))
    worst["gradient"] = max(worst["gradient"], scaled(gradient, unbits(point["gradient_bits"])))
    row = {"name": point["name"], "point": point["point"], "status": status,
           "normaliser": n_value, "old_value_scaled_error": old_value_error,
           "old_gradient_identical": gb == ogb, "trajectories": {}}
    for port in trajectories:
        nf, of = getattr(new, f"epinow2_{port}"), getattr(old, f"epinow2_{port}")
        ns, nv = vector_cut(lambda r, c, l: nf(*args, basis, nb, r, c, l))
        os_, ov = vector_cut(lambda r, c, l: of(*args, basis, nb, r, c, l))
        counts["trajectory_calls"] += 1
        same_status = ns == os_
        same_length = (nv is None) == (ov is None) and (nv is None or len(nv) == len(ov))
        same_bits = same_status and same_length and (nv is None or bits(nv) == bits(ov))
        counts["trajectory_status_mismatches"] += not same_status
        counts["trajectory_length_mismatches"] += same_status and not same_length
        counts["trajectory_bit_mismatches"] += not same_bits
        row["trajectories"][port] = {"status": ns, "old_status": os_, "bit_identical": same_bits}
    counts["input_mutations"] += [bytes(a) for a in keep + nkeep] + [bytes(basis)] != before
    results.append(row)

summary = {
    "new_library": str(new_path), "new_sha256": hashlib.sha256(new_path.read_bytes()).hexdigest(),
    "old_library": str(old_path), "old_sha256": hashlib.sha256(old_path.read_bytes()).hexdigest(),
    "reference_sha256": hashlib.sha256(reference_path.read_bytes()).hexdigest(),
    "value_tolerance": VALUE_TOLERANCE, **counts,
    "max_normaliser_scaled_error": worst["normaliser"],
    "max_old_value_scaled_error": worst["old_value"],
    "max_value_scaled_error": worst["value"], "max_gradient_scaled_error": worst["gradient"],
}
output.write_text(json.dumps({"summary": summary, "results": results}, indent=1) + "\n")
print("CHECK", json.dumps(summary))
