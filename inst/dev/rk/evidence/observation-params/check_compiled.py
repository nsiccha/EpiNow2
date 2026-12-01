#!/usr/bin/env python3
"""Check a compiled observation-model library against fixed reference points.

The library exports the emitted portable cut (epinow2_observation, or the
name given with --symbol) and its ordinary static-Enzyme wrapper (_value,
_gradient; only q active). Each
reference point is compared with the independent R oracle, its finite
differences and the cached upstream Stan gradient (after the attribution of
Stan's implicit-root growth derivative). Calls repeat with unchanged input
bytes; malformed inputs must return a nonzero status without writing, and the
next valid call must reproduce the earlier result.

With --regression, the accepted combined NB2/GP points are evaluated with every
new input at its default (off) and compared with their saved native outputs.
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
parser.add_argument("--regression", type=Path, help="combined-nb2-gp reference.json")
parser.add_argument("--regression-saved", type=Path, help="combined-nb2-gp llvm-results.json")
parser.add_argument("--symbol", default="epinow2_observation", help="exported name of the cut")
options = parser.parse_args()

lib = C.CDLL(str(options.library.resolve(strict=True)))
schema = json.loads(options.schema.read_text())
typemap = dict(schema)
names = [name for name, _ in schema]
f, i = C.c_double, C.c_int64
pf, pi = C.POINTER(f), C.POINTER(i)
scalars = {"Float64": f, "Int64": i, "Bool": C.c_bool}


def signature():
    out = []
    for name in names:
        typ = typemap[name]
        if typ.startswith("Vector"):
            out.extend([pf if "Float64" in typ else pi, i])
        else:
            out.append(scalars[typ])
    return out


for suffix, extra, restype in (("_value", [], f), ("_gradient", [pf], None), ("", [pf], C.c_int)):
    function = getattr(lib, options.symbol + suffix)
    function.argtypes = signature() + extra
    function.restype = restype


cut, cut_value, cut_gradient = (getattr(lib, options.symbol + suffix) for suffix in ("", "_value", "_gradient"))


def number(value):
    if value is None or value == "Inf":
        return math.inf
    if value == "-Inf":
        return -math.inf
    return value


def with_defaults(data):
    """Every new input at its off value unless the point supplies it."""
    d = dict(data)
    defaults = {"params_lower": [], "params_upper": [], "prior_dist": [],
                "prior_dist_params": [], "overdispersion_index": 0, "week_effect": 1,
                "day_of_week": [1] * int(d["n_time"]), "obs_scale": False,
                "fraction_observed": 1.0, "fraction_index": 0}
    for name, value in defaults.items():
        d.setdefault(name, value)
    return d


def bind(data):
    args, arrays = [], {}
    for name in names:
        typ = typemap[name]
        value = data[name]
        if typ.startswith("Vector"):
            kind = f if "Float64" in typ else i
            value = value if isinstance(value, list) else [value]
            value = [float(number(v)) for v in value] if kind is f else [int(v) for v in value]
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


def evaluate(data, repeats=3):
    args, arrays = bind(data)
    before = snapshot(arrays)
    q_length = len(data["q"]) if isinstance(data["q"], list) else 1
    results = []
    for _ in range(repeats):
        value = cut_value(*args)
        gradient = (f * q_length)()
        cut_gradient(*args, gradient)
        status_value = f(123456.0)
        status = cut(*args, C.byref(status_value))
        assert status == 0 and status_value.value == value, ("status", status)
        assert snapshot(arrays) == before, "input bytes changed"
        results.append((value, list(gradient)))
    assert all(r == results[0] for r in results), "repeat changed"
    return results[0]


def status_of(data):
    args, arrays = bind(data)
    before = snapshot(arrays)
    out = f(123456.0)
    status = cut(*args, C.byref(out))
    assert snapshot(arrays) == before and out.value == 123456.0, "malformed call wrote"
    return status


def as_list(value):
    return value if isinstance(value, list) else [value]


def scaled(a, b):
    return max((abs(x - y) / (1 + abs(y)) for x, y in zip(a, b)), default=0.0)


def bits(x):
    return x.hex() if isinstance(x, float) else [v.hex() for v in x]


worst = {}


def track(key, value):
    worst[key] = max(worst.get(key, 0.0), value)


def malformed(d):
    """Inputs too short for the declared sizes, and indices out of range."""
    cases = {"short_q": dict(d, q=as_list(d["q"])[:-1]),
             "short_breakpoints": dict(d, breakpoints=as_list(d["breakpoints"])[:-1])}
    n_params = len(as_list(d["params_lower"])) if d["params_lower"] != [] else 0
    if n_params:
        cases["short_params_upper"] = dict(d, params_upper=as_list(d["params_upper"])[:-1])
        cases["short_prior_dist_params"] = dict(
            d, prior_dist_params=as_list(d["prior_dist_params"])[:-1])
    if "overdispersion_index" in typemap and d["observation_family"] == 1:
        cases["overdispersion_index_past_params"] = dict(d, overdispersion_index=n_params + 1)
    if "week_effect" in typemap and d["week_effect"] > 1:
        cases["short_day_of_week"] = dict(d, day_of_week=as_list(d["day_of_week"])[:-1])
        cases["day_past_week"] = dict(
            d, day_of_week=as_list(d["day_of_week"])[:-1] + [d["week_effect"] + 1])
    if "fraction_index" in typemap and d.get("obs_scale"):
        cases["fraction_index_past_params"] = dict(d, fraction_index=n_params + 1)
    return {name: status_of(case) for name, case in cases.items()}


groups = []
reference = json.loads(options.reference.read_text())
for group in reference["groups"]:
    data = with_defaults(group["data"])
    points, offsets = [], []
    for point in group["points"]:
        d = dict(data, q=point["q"])
        value, gradient = evaluate(d)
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
        offsets.append(point["stan_value"] - value)
        points.append({"point": point["point"], "value": value, "gradient": gradient,
                       "value_bits": bits(value), "gradient_bits": bits(gradient),
                       "oracle_abs_error": oracle_error, "fd_scaled_error": fd_error,
                       "stan_minus_compiled_gradient": stan_difference,
                       "attribution_residual": residual})
    track("stan_minus_compiled_spread", max(abs(x - offsets[0]) for x in offsets))
    d = dict(data, q=group["points"][0]["q"])
    expected = evaluate(d, repeats=1)
    statuses = malformed(d)
    for name, status in statuses.items():
        assert status != 0, (group["name"], name, "accepted malformed input")
    assert evaluate(d, repeats=1) == expected, (group["name"], "recovery")
    groups.append({"name": group["name"], "stage": group.get("stage"),
                   "q_length": len(as_list(d["q"])), "malformed_statuses": statuses,
                   "points": points})
assert worst["stan_minus_compiled_spread"] < 1e-9, worst

regression = None
if options.regression:
    saved = json.loads(options.regression_saved.read_text())
    accepted = {g["name"]: g for g in saved["results"]}
    identical, compared, max_value, max_gradient = 0, 0, 0.0, 0.0
    for group in json.loads(options.regression.read_text())["groups"]:
        data = with_defaults(group["data"])
        for point, old in zip(group["points"], accepted[group["name"]]["points"]):
            assert point["point"] == old["point"]
            value, gradient = evaluate(dict(data, q=point["q"]), repeats=2)
            compared += 1
            same = bits(value) == old["value_bits"] and bits(gradient) == old["gradient_bits"]
            identical += same
            max_value = max(max_value, abs(value - old["value"]) / (1 + abs(old["value"])))
            max_gradient = max(max_gradient, scaled(gradient, old["gradient"]))
    regression = {"points": compared, "bit_identical_points": identical,
                  "max_scaled_value_difference": max_value,
                  "max_scaled_gradient_difference": max_gradient,
                  "saved_library_sha256": saved["library_sha256"]}
    assert max_value < 1e-13 and max_gradient < 1e-12, regression

digest = hashlib.sha256(options.library.read_bytes()).hexdigest()
record = {"status": "PASS", "library": str(options.library), "library_sha256": digest,
          "reference_sha256": hashlib.sha256(options.reference.read_bytes()).hexdigest(),
          "points": sum(len(g["points"]) for g in groups), "groups": len(groups),
          "repeats": 3, "maxima": worst, "regression": regression, "fits": 0, "chains": 0,
          "results": groups}
options.output.write_text(json.dumps(record, indent=1) + "\n")
print("PASS", record["points"], "points in", len(groups), "groups;",
      json.dumps({k: float(f"{v:.3g}") for k, v in worst.items()}))
if regression:
    print("regression:", json.dumps(regression))
