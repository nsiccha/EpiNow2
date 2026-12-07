#!/usr/bin/env python3
"""Check a compiled delay-layout model library against fixed reference points.

Adapted from ../observation-params/check_compiled.py for the ragged
nonparametric delay inputs: earlier points that give generation_pmf and
reporting_pmf are mapped to one component per delay type, malformed delay
layouts are added, and --regression may be repeated.


The library exports the emitted portable cut (epinow2_observation, or the
name given with --symbol) and its ordinary static-Enzyme wrapper (_value,
_gradient; only q active). Each
reference point is compared with the independent R oracle, its finite
differences and the cached upstream Stan gradient (after the attribution of
Stan's implicit-root growth derivative). Calls repeat with unchanged input
bytes; malformed inputs must return a nonzero status without writing, and the
next valid call must reproduce the earlier result.

With --regression REFERENCE SAVED (repeatable), accepted earlier points are
evaluated in the one-component layout and compared with their saved outputs.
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
parser.add_argument("--regression", nargs=2, type=Path, action="append", default=[],
                    metavar=("REFERENCE", "SAVED"))
parser.add_argument("--symbol", default="epinow2_observation", help="exported name of the cut")
parser.add_argument("--depletion-gradient-tolerance", type=float, default=1e-12,
                    help="regression gradient tolerance (scaled) for configurations with "
                         "susceptible depletion (use_pop > 0), when a change of the depletion "
                         "arithmetic is intended; every other configuration keeps 1e-12")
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


def one_component_layout(d):
    """Earlier data's two composed PMFs as one component per delay type."""
    g, r = as_list(d.pop("generation_pmf")), as_list(d.pop("reporting_pmf"))
    if r:
        d.update(delay_np_pmf=g + r, delay_np_pmf_groups=[1, len(g) + 1, len(g) + len(r) + 1],
                 delay_types_groups=[1, 2, 3], delay_types_id=[1, 2], delay_id_reporting=2)
    else:
        d.update(delay_np_pmf=g, delay_np_pmf_groups=[1, len(g) + 1], delay_types_groups=[1, 2],
                 delay_types_id=[1], delay_id_reporting=0)
    d["delay_id_generation_time"] = 1
    return d


def with_defaults(data):
    """Every observation input at its off value unless the point supplies it,
    and earlier data in the delay layout."""
    d = dict(data)
    if "generation_pmf" in d:
        d = one_component_layout(d)
    # Earlier data choose the kernel with gp_squared_exponential: upstream's
    # gp_type 0, or the Matérn 3/2 (gp_type 2, nu 1.5).
    if "gp_squared_exponential" in d and "gp_type" not in d:
        d["gp_type"] = 0 if d.pop("gp_squared_exponential") else 2
        d["nu"] = 1.5
    defaults = {"params_lower": [], "params_upper": [], "prior_dist": [],
                "prior_dist_params": [], "overdispersion_index": 0, "week_effect": 1,
                "day_of_week": [1] * int(d["n_time"]), "obs_scale": False,
                "fraction_observed": 1.0, "fraction_index": 0,
                "delay_np_est_groups": [1], "delay_np_est_alpha": [], "delay_np_est_pos": [],
                "delay_id_truncation": 0, "any_accumulate": False, "accumulate": [],
                "delay_types_p": [0] * len(as_list(d["delay_types_id"])), "delay_max": [],
                "delay_dist": [], "delay_params_lower": [], "delay_params_mean": [],
                "delay_params_sd": [], "delay_params_groups": [1], "delay_weight": [],
                "use_pop": 0, "pop": 0.0, "pop_index": 0, "pop_floor": 1.0, "future_time": 0,
                "estimate_r": 1, "backcalc_prior": 0, "shifted_cases": [], "rt_half_window": 0,
                "growth_method": 0, "delay_params_sample": [],
                "alpha_estimated": True, "alpha_value": 0.0, "alpha_lower": 0.0,
                "alpha_upper": float("inf"), "alpha_prior_dist": 2, "rho_estimated": True,
                "rho_value": 0.0, "rho_prior_dist": 0, "rt_prior_dist": 0,
                "rt_prior_lower": 0.0, "rt_prior_upper": float("inf"),
                "w0": 1.0}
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


def status_of(data, name=""):
    args, arrays = bind(data)
    before = snapshot(arrays)
    out = f(123456.0)
    status = cut(*args, C.byref(out))
    assert snapshot(arrays) == before and out.value == 123456.0, (
        "malformed call wrote", name, status, out.value, snapshot(arrays) == before)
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
    cases = {"short_q": dict(d, q=as_list(d["q"])[:-1])}
    # Back-calculation reads no breakpoints unless it has breakpoint effects,
    # and then only over the observed window. It reads every shifted case
    # without the GP and with backcalc_prior 1; prior 0 reads none and prior 2
    # only the first.
    if d.get("estimate_r", 1) != 0:
        if d["bp_n"] > 0:
            cases["short_breakpoints"] = dict(
                d, breakpoints=as_list(d["breakpoints"])[:-1])
    elif not d["gp_on"] or d["backcalc_prior"] == 1:
        cases["short_shifted_cases"] = dict(d, shifted_cases=as_list(d["shifted_cases"])[:-1])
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
    if "pop_index" in typemap and d.get("use_pop"):
        cases["pop_index_past_params"] = dict(d, pop_index=n_params + 1)
    n_np = len(as_list(d["delay_np_pmf_groups"])) - 1
    n_types = len(as_list(d["delay_types_groups"])) - 1
    cases["short_delay_np_pmf"] = dict(d, delay_np_pmf=as_list(d["delay_np_pmf"])[:-1])
    # The first nonparametric component names a segment past the last; a
    # parametric component's id names a parametric delay instead.
    types_id = as_list(d["delay_types_id"])
    c_np = as_list(d.get("delay_types_p", [0] * len(types_id))).index(0)
    cases["component_past_segments"] = dict(
        d, delay_types_id=types_id[:c_np] + [n_np + 1] + types_id[c_np + 1:])
    cases["generation_type_past_types"] = dict(d, delay_id_generation_time=n_types + 1)
    cases["generation_type_zero"] = dict(d, delay_id_generation_time=0)
    if d["delay_id_reporting"] != 0:
        cases["reporting_type_past_types"] = dict(d, delay_id_reporting=n_types + 1)
    # As upstream, a nonzero reporting or truncation id selects a delay type,
    # so -1 is out of range.
    cases["reporting_type_negative"] = dict(d, delay_id_reporting=-1)
    if "delay_id_truncation" in typemap:
        cases["truncation_type_negative"] = dict(d, delay_id_truncation=-1)
        cases["truncation_type_past_types"] = dict(d, delay_id_truncation=n_types + 1)
        cases["case_time_past_window"] = dict(
            d, case_times=as_list(d["case_times"])[:-1] + [int(d["n_centre"]) + 1]) \
            if as_list(d["cases"]) else None
        if cases["case_time_past_window"] is None:
            del cases["case_time_past_window"]
    if d.get("any_accumulate"):
        cases["short_accumulate"] = dict(
            d, accumulate=as_list(d["accumulate"])[:int(d["n_centre"]) - 2])
    if "delay_types_p" in typemap:
        cases["short_delay_types_p"] = dict(d, delay_types_p=as_list(d["delay_types_p"])[:-1])
        n_p = len(as_list(d["delay_max"]))
        if n_p:
            types_p, types_id = as_list(d["delay_types_p"]), as_list(d["delay_types_id"])
            c = types_p.index(1)
            cases["parametric_past_delays"] = dict(
                d, delay_types_id=types_id[:c] + [n_p + 1] + types_id[c + 1:])
            cases["short_delay_params_lower"] = dict(
                d, delay_params_lower=as_list(d["delay_params_lower"])[:-1])
            cases["short_delay_weight"] = dict(d, delay_weight=as_list(d["delay_weight"])[:-1])
            cases["negative_delay_max"] = dict(d, delay_max=[-2] + as_list(d["delay_max"])[1:])
    groups_np = as_list(d["delay_np_pmf_groups"])
    cases["np_group_before_start"] = dict(
        d, delay_np_pmf_groups=[groups_np[0], groups_np[0] - 1] + groups_np[2:])
    cases["np_group_zero"] = dict(d, delay_np_pmf_groups=[0] + groups_np[1:])
    cases["types_group_zero"] = dict(d, delay_types_groups=[0] + as_list(d["delay_types_groups"])[1:])
    cases["component_zero"] = dict(d, delay_types_id=[0] + as_list(d["delay_types_id"])[1:])
    alpha = as_list(d["delay_np_est_alpha"])
    if alpha:
        pos = as_list(d["delay_np_est_pos"])
        cases["short_delay_np_est_alpha"] = dict(d, delay_np_est_alpha=alpha[:-1])
        cases["short_delay_np_est_pos"] = dict(d, delay_np_est_pos=pos[:-1])
        cases["est_position_past_pmf"] = dict(
            d, delay_np_est_pos=pos[:-1] + [len(as_list(d["delay_np_pmf"])) + 1])
        cases["est_position_zero"] = dict(d, delay_np_est_pos=[0] + pos[1:])
        est_groups = as_list(d["delay_np_est_groups"])
        cases["est_group_past_raw"] = dict(
            d, delay_np_est_groups=est_groups[:-1] + [est_groups[-1] + 1])
    return {name: status_of(case, name) for name, case in cases.items()}


def density_reads_delay(d, k):
    """Whether parametric delay k reaches the density. With back-calculation
    the generation time does not (it enters only the generated quantities), so
    only the reporting and truncation types count."""
    ids = [d["delay_id_reporting"], d.get("delay_id_truncation", 0)]
    if d.get("estimate_r", 1) != 0:
        ids.append(d["delay_id_generation_time"])
    groups, types_id = as_list(d["delay_types_groups"]), as_list(d["delay_types_id"])
    types_p = as_list(d["delay_types_p"])
    return any(types_p[c] != 0 and types_id[c] == k
               for t in ids if t != 0 for c in range(groups[t - 1] - 1, groups[t] - 1))


def undefined_inputs(d):
    """Inputs upstream rejects without a bounds error: an unknown delay_dist.
    Its PMF is NaN, and so are the expected reports it reaches. NB2 rejects a
    NaN mean with -Inf; the Poisson log density carries the NaN through. It
    is never finite when the density reads that delay. Returns (status,
    value, whether the density reads it)."""
    out = {}
    if len(as_list(d.get("delay_dist", []))):
        case = dict(d, delay_dist=[9] + as_list(d["delay_dist"])[1:])
        args, arrays = bind(case)
        value = f(123456.0)
        status = cut(*args, C.byref(value))
        out["unknown_delay_dist"] = (status, value.value, density_reads_delay(d, 1))
    # A kernel upstream rejects, and a Matérn
    # order other than 0.5, 1.5 or 2.5.
    if "gp_type" in typemap and d["gp_on"]:
        for name, case in (("unsupported_gp_type", dict(d, gp_type=3)),
                           ("unsupported_matern_nu", dict(d, gp_type=2, nu=1.0))):
            args, arrays = bind(case)
            value = f(123456.0)
            status = cut(*args, C.byref(value))
            out[name] = (status, value.value, True)
    return out


def initial_rt_outside_prior(d):
    """With the Rt path, an R0 prior whose upper bound lies below R[1] (it is
    above 1e-3 at every point) truncates R[1] away: the density is -Inf, as
    upstream's truncated prior sets it. Returns (status, value)."""
    if d.get("estimate_r", 1) == 0 or "rt_prior_upper" not in typemap:
        return None
    args, arrays = bind(dict(d, rt_prior_upper=1e-3))
    value = f(123456.0)
    status = cut(*args, C.byref(value))
    return status, value.value


def last_day_zeroed(d):
    """Whether the last observed day's rate stays zero under a zero truncation
    and some case on that day is positive."""
    n = int(d["n_centre"])
    positive = any(t == n and c > 0 for t, c in zip(as_list(d["case_times"]), as_list(d["cases"])))
    accumulate = as_list(d["accumulate"]) if d.get("any_accumulate") else []
    carried = n >= 2 and len(accumulate) >= n - 1 and accumulate[n - 2] != 0
    return positive and not carried


def empty_delay_types(d):
    """A delay type with no components is within bounds. It composes to a zero
    PMF, as upstream's does. As a generation time or reporting delay it makes
    infections or reports after seeding zero; upstream's likelihood then
    rejects the draw (or gives -Inf), and here the density is -Inf or NaN. As a
    truncation it zeroes the last observed day before accumulation. Returns
    (status, value) for each case."""
    types_groups = as_list(d["delay_types_groups"])
    extended = dict(d, delay_types_groups=types_groups + [types_groups[-1]])
    empty = len(types_groups)
    cases = {"empty_generation_type": dict(extended, delay_id_generation_time=empty),
             "empty_reporting_type": dict(extended, delay_id_reporting=empty)}
    if "delay_id_truncation" in typemap:
        cases["empty_truncation_type"] = dict(extended, delay_id_truncation=empty)
    out = {}
    for name, case in cases.items():
        args, arrays = bind(case)
        value = f(123456.0)
        status = cut(*args, C.byref(value))
        out[name] = (status, value.value)
    return out


groups = []
reference = json.loads(options.reference.read_text())
for group in reference["groups"]:
    data = with_defaults(group["data"])
    points, offsets = [], []
    for point in group["points"]:
        d = dict(data, q=point["q"])
        value, gradient = evaluate(d)
        # A single coordinate's vectors are written as numbers.
        fd, stan, predicted = (as_list(point[k]) for k in (
            "oracle_fd_gradient", "stan_gradient", "predicted_stan_minus_finite_newton"))
        oracle_error = abs(value - point["oracle_log_density"])
        fd_error = scaled(gradient, fd)
        stan_difference = [s - g for s, g in zip(stan, gradient)]
        residual = [a - p for a, p in zip(stan_difference, predicted)]
        residual_abs = max((abs(x) for x in residual), default=0.0)
        residual_scaled = max((abs(x) / (1 + abs(s)) for x, s in
                               zip(residual, stan)), default=0.0)
        assert math.isfinite(value) and all(map(math.isfinite, gradient))
        assert oracle_error < 1e-9, (group["name"], point["point"], "oracle", oracle_error)
        assert fd_error < 2e-7, (group["name"], point["point"], "finite differences", fd_error)
        track("oracle_abs_error", oracle_error)
        track("fd_scaled_error", fd_error)
        # A configuration whose reference model marks Stan's gradient as
        # wrong is held to the oracle and finite differences only; its Stan
        # residual is recorded, not asserted.
        if group.get("stan_gradient_exception"):
            track("excepted_attribution_abs_residual", residual_abs)
        else:
            assert residual_abs < 5e-7 and residual_scaled < 2e-7, (
                group["name"], point["point"], "attribution", residual_abs)
            track("stan_raw_gradient_abs_difference",
                  max((abs(x) for x in stan_difference), default=0.0))
            track("attribution_abs_residual", residual_abs)
            track("attribution_scaled_residual", residual_scaled)
        offsets.append(point["stan_value"] - value)
        points.append({"point": point["point"], "value": value, "gradient": gradient,
                       "value_bits": bits(value), "gradient_bits": bits(gradient),
                       "oracle_abs_error": oracle_error, "fd_scaled_error": fd_error,
                       "stan_minus_compiled_gradient": stan_difference,
                       "attribution_residual": residual})
    spread = max(abs(x - offsets[0]) for x in offsets)
    key = ("excepted_stan_minus_compiled_spread"
           if group.get("stan_value_exception") else "stan_minus_compiled_spread")
    track(key, spread)
    d = dict(data, q=group["points"][0]["q"])
    expected = evaluate(d, repeats=1)
    if d["bp_n"] == 0:
        # Stan ignores labels whenever breakpoint effects are disabled.
        for labels in ([], [0, -1, 1000000]):
            assert evaluate(dict(d, breakpoints=labels), repeats=1) == expected
    statuses = malformed(d)
    for name, status in statuses.items():
        assert status != 0, (group["name"], name, "accepted malformed input")
    empty_types = empty_delay_types(d) if as_list(d["cases"]) else {}
    for name, (status, value) in empty_types.items():
        # Only a positive count on the last observed day that nothing is
        # accumulated into makes an empty truncation's density -Inf.
        # With back-calculation the generation time is not in the density.
        expect_finite = (name == "empty_truncation_type" and not last_day_zeroed(d)) or \
            (name == "empty_generation_type" and d.get("estimate_r", 1) == 0)
        assert status == 0 and math.isfinite(value) == expect_finite, (
            group["name"], name, status, value)
    undefined = undefined_inputs(d)
    for name, (status, value, read) in undefined.items():
        assert status == 0 and (math.isnan(value) or value == -math.inf) == read, (
            group["name"], name, status, value)
    outside = initial_rt_outside_prior(d)
    if outside is not None:
        assert outside[0] == 0 and outside[1] == -math.inf, (group["name"], "R0 bounds", outside)
    assert evaluate(d, repeats=1) == expected, (group["name"], "recovery")
    groups.append({"name": group["name"], "stage": group.get("stage"),
                   "stan_gradient_exception": group.get("stan_gradient_exception"),
                   "stan_value_exception": group.get("stan_value_exception"),
                   "stan_minus_compiled_spread": spread,
                   "q_length": len(as_list(d["q"])), "malformed_statuses": statuses,
                   "undefined_inputs": {name: {"status": status, "value": repr(value),
                                               "density_reads_delay": read}
                                        for name, (status, value, read) in undefined.items()},
                   "empty_delay_types": {name: {"status": status, "value": repr(value) if status == 0 else None}
                                         for name, (status, value) in empty_types.items()},
                   "points": points})
assert worst["stan_minus_compiled_spread"] < 1e-9, worst

regression = None
if options.regression:
    regression = {"points": 0, "bit_identical_points": 0, "max_scaled_value_difference": 0.0,
                  "max_scaled_gradient_difference": 0.0,
                  "max_scaled_gradient_difference_depleting": 0.0,
                  "depletion_gradient_tolerance": options.depletion_gradient_tolerance,
                  "saved": []}
    for reference_path, saved_path in options.regression:
        saved = json.loads(saved_path.read_text())
        accepted = {g["name"]: g for g in saved["results"]}
        entry = {"reference": str(reference_path), "library_sha256": saved["library_sha256"],
                 "points": 0, "bit_identical_points": 0, "value_bit_identical_points": 0,
                 "max_scaled_gradient_difference": 0.0, "groups_not_bit_identical": []}
        for group in json.loads(reference_path.read_text())["groups"]:
            data = with_defaults(group["data"])
            identical_group = True
            for point, old in zip(group["points"], accepted[group["name"]]["points"]):
                assert point["point"] == old["point"]
                value, gradient = evaluate(dict(data, q=point["q"]), repeats=2)
                same_value = bits(value) == old["value_bits"]
                same = same_value and bits(gradient) == old["gradient_bits"]
                identical_group = identical_group and same
                gradient_difference = scaled(gradient, old["gradient"])
                depleting = int(data.get("use_pop", 0)) > 0
                for counts in (regression, entry):
                    counts["points"] += 1
                    counts["bit_identical_points"] += same
                    key = "max_scaled_gradient_difference" + ("_depleting" if depleting else "")
                    counts[key] = max(counts.get(key, 0.0), gradient_difference)
                entry["value_bit_identical_points"] += same_value
                regression["max_scaled_value_difference"] = max(
                    regression["max_scaled_value_difference"],
                    abs(value - old["value"]) / (1 + abs(old["value"])))
            if not identical_group:
                entry["groups_not_bit_identical"].append(group["name"])
        regression["saved"].append(entry)
    assert regression["max_scaled_value_difference"] < 1e-13 and \
        regression["max_scaled_gradient_difference"] < 1e-12 and \
        regression["max_scaled_gradient_difference_depleting"] < \
        max(options.depletion_gradient_tolerance, 1e-12), regression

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
