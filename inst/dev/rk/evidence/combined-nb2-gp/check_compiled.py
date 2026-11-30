#!/usr/bin/env python3
"""Check a compiled shared-model GP library on combined NB2 reference points.

The library exports the frozen original, full and staged density cuts with
their static ordinary-Enzyme q gradients, and the data-only GP basis query.
Nothing is compiled, fitted or sampled here.
"""
import argparse
import ctypes as C
import hashlib
import json
import math
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--library", required=True, type=Path)
parser.add_argument("--reference", required=True, type=Path)
parser.add_argument("--schema", required=True, type=Path)
parser.add_argument("--output", required=True, type=Path)
options = parser.parse_args()

lib = C.CDLL(str(options.library.resolve(strict=True)))
reference = json.loads(options.reference.read_text())
schema = json.loads(options.schema.read_text())
typemap = dict(schema)
names = [name for name, _ in schema]
basis_names = ["gp_on", "gp_M", "gp_L", "n_time", "n_centre", "gp_stationary",
               "gp_future_fixed", "gp_fixed_from"]
f, i = C.c_double, C.c_int64
pf, pi = C.POINTER(f), C.POINTER(i)
scalars = {"Float64": f, "Int64": i, "Bool": C.c_bool}


def signature(selected):
    out = []
    for name in selected:
        typ = typemap.get(name, "Vector{Float64}")
        if typ.startswith("Vector"):
            out.extend([pf if "Float64" in typ else pi, i])
        else:
            out.append(scalars[typ])
    return out


cuts = {"gp_original": names, "gp_full": names, "gp_staged": names + ["gp_basis"]}
for cut, selected in cuts.items():
    for suffix, extra, restype in (("_value", [], f), ("_gradient", [pf], None),
                                   ("", [pf], C.c_int)):
        function = getattr(lib, cut + suffix)
        function.argtypes = signature(selected) + extra
        function.restype = restype
lib.gp_basis.argtypes = signature(basis_names) + [pf, i, pi]
lib.gp_basis.restype = C.c_int


def number(value):
    if value is None or value == "Inf":
        return math.inf
    if value == "-Inf":
        return -math.inf
    return value


def bind(data, selected):
    args, arrays = [], {}
    for name in selected:
        typ = typemap.get(name, "Vector{Float64}")
        value = data[name]
        if typ.startswith("Vector"):
            kind = f if "Float64" in typ else i
            value = value if isinstance(value, list) else [value]
            array = (kind * len(value))(*value)
            arrays[name] = array
            args.extend([array, len(array)])
        elif typ == "Float64":
            args.append(float(number(value)))
        elif typ == "Bool":
            args.append(bool(value))
        else:
            args.append(int(value))
    return args, arrays


def snapshot(arrays):
    return {name: bytes(array) for name, array in arrays.items()}


def basis_for(data):
    args, arrays = bind(data, basis_names)
    before = snapshot(arrays)
    size = i(-1)
    assert lib.gp_basis(*args, None, 0, C.byref(size)) == 0
    out = (f * size.value)()
    assert lib.gp_basis(*args, out, size.value, C.byref(size)) == 0
    assert snapshot(arrays) == before
    return list(out)


def evaluate(cut, data, basis=None, repeats=3):
    supplied = dict(data)
    if cut == "gp_staged":
        supplied["gp_basis"] = basis
    args, arrays = bind(supplied, cuts[cut])
    before = snapshot(arrays)
    results = []
    for _ in range(repeats):
        value = getattr(lib, cut + "_value")(*args)
        gradient = (f * len(data["q"]))()
        getattr(lib, cut + "_gradient")(*args, gradient)
        status_value = f(123456.0)
        status = getattr(lib, cut)(*args, C.byref(status_value))
        assert status == 0 and status_value.value == value, (cut, status)
        assert snapshot(arrays) == before, (cut, "input bytes changed")
        results.append((value, list(gradient)))
    assert all(r == results[0] for r in results), (cut, "repeat changed")
    return results[0]


def status_of(cut, data, basis=None):
    supplied = dict(data)
    if cut == "gp_staged":
        supplied["gp_basis"] = basis
    args, arrays = bind(supplied, cuts[cut])
    before = snapshot(arrays)
    out = f(123456.0)
    status = getattr(lib, cut)(*args, C.byref(out))
    assert snapshot(arrays) == before and out.value == 123456.0, (cut, "malformed call wrote")
    return status


def scaled(a, b):
    return max((abs(x - y) / (1 + abs(y)) for x, y in zip(a, b)), default=0.0)


def bits(x):
    return x.hex() if isinstance(x, float) else [v.hex() for v in x]


groups, worst = [], {}


def track(key, value):
    worst[key] = max(worst.get(key, 0.0), value)


for group in reference["groups"]:
    data = dict(group["data"])
    data["rho_upper"] = number(data["rho_upper"])
    points, offsets = [], []
    for point in group["points"]:
        d = dict(data, q=point["q"])
        basis = basis_for(d)
        original = evaluate("gp_original", d)
        full = evaluate("gp_full", d)
        staged = evaluate("gp_staged", d, basis)
        surplus = evaluate("gp_staged", d, basis + [math.nan, -math.inf], repeats=1)
        assert surplus == staged, (group["name"], "surplus basis")
        for name, (value, gradient) in (("full", full), ("staged", staged)):
            assert abs(value - original[0]) < 3e-10, (group["name"], name, "value parity")
            assert scaled(gradient, original[1]) < 2e-11, (group["name"], name, "gradient parity")
        value, gradient = original
        oracle_error = abs(value - point["oracle_log_density"])
        fd_error = scaled(gradient, point["oracle_fd_gradient"])
        stan_difference = [s - g for s, g in zip(point["stan_gradient"], gradient)]
        residual = [a - p for a, p in zip(stan_difference,
                                          point["predicted_stan_minus_finite_newton"])]
        residual_abs = max((abs(x) for x in residual), default=0.0)
        residual_scaled = max((abs(x) / (1 + abs(s)) for x, s in
                               zip(residual, point["stan_gradient"])), default=0.0)
        assert math.isfinite(value) and all(map(math.isfinite, gradient))
        assert oracle_error < 1e-9, (group["name"], point["point"], "oracle", oracle_error)
        assert fd_error < 2e-7, (group["name"], point["point"], "finite differences", fd_error)
        assert residual_abs < 5e-7 and residual_scaled < 2e-7, (
            group["name"], point["point"], "attribution", residual_abs)
        track("oracle_abs_error", oracle_error)
        track("fd_scaled_error", fd_error)
        track("stan_raw_gradient_abs_difference", max(abs(x) for x in stan_difference))
        track("attribution_abs_residual", residual_abs)
        track("attribution_scaled_residual", residual_scaled)
        track("full_vs_original_scaled", scaled(full[1], original[1]))
        track("staged_vs_original_scaled", scaled(staged[1], original[1]))
        offsets.append(point["stan_value"] - value)
        points.append({"point": point["point"], "value": value, "gradient": gradient,
                       "value_bits": bits(value), "gradient_bits": bits(gradient),
                       "full_bits": bits(full[1]), "staged_bits": bits(staged[1]),
                       "basis_length": len(basis), "oracle_abs_error": oracle_error,
                       "fd_scaled_error": fd_error,
                       "stan_minus_compiled_gradient": stan_difference,
                       "attribution_residual": residual})
    track("stan_minus_compiled_spread", max(abs(x - offsets[0]) for x in offsets))
    # Malformed inputs must return a status without writing, then recover.
    d = dict(data, q=group["points"][0]["q"])
    basis = basis_for(d)
    expected = evaluate("gp_original", d, repeats=1)
    statuses = {"short_q": status_of("gp_original", dict(d, q=d["q"][:-1]))}
    breakpoints = d["breakpoints"] if isinstance(d["breakpoints"], list) else [d["breakpoints"]]
    statuses["short_breakpoints"] = status_of("gp_original", dict(d, breakpoints=breakpoints[:-1]))
    if d["gp_on"] and basis:
        statuses["short_basis"] = status_of("gp_staged", d, basis[:-1])
    for name, status in statuses.items():
        assert status != 0, (group["name"], name, "accepted malformed input")
    assert evaluate("gp_original", d, repeats=1) == expected, (group["name"], "recovery")
    groups.append({"name": group["name"], "observation_family": data["observation_family"],
                   "reporting_overdispersion": data["reporting_overdispersion"],
                   "gp_on": data["gp_on"], "gp_squared_exponential": data["gp_squared_exponential"],
                   "n_time": data["n_time"], "q_length": len(d["q"]),
                   "malformed_statuses": statuses, "points": points})
assert worst["stan_minus_compiled_spread"] < 1e-9, worst
digest = hashlib.sha256(options.library.read_bytes()).hexdigest()
record = {"status": "PASS", "library": str(options.library), "library_sha256": digest,
          "reference_sha256": hashlib.sha256(options.reference.read_bytes()).hexdigest(),
          "points": sum(len(g["points"]) for g in groups), "groups": len(groups),
          "repeats_per_cut": 3, "maxima": worst, "fits": 0, "chains": 0,
          "results": groups}
options.output.write_text(json.dumps(record, indent=1) + "\n")
print("PASS", record["points"], "points in", len(groups), "groups;",
      json.dumps({k: float(f"{v:.3g}") for k, v in worst.items()}))
