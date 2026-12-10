#!/usr/bin/env python3
"""Write the retained Stan reference points as data of the @rkppl model.

Reads the reference files whose groups are the 354 developer points (the
merge and periodic stages, the combined NB2/GP check and the third
observation stage), fills each group's data with the earlier fixtures' off
values, and maps the earlier kernel's 85 inputs onto the program's data:
upstream's estimated-parameter vector `params` (the GP magnitude and length
scale first when the GP estimates them, then the observation parameters),
its bounds and prior codes, and a `param_id_*` position, or 0 for a fixed
value. Each group also lists, per coordinate of the earlier kernel's `q`,
the program's parameter and entry it moves, so that a point maps onto the
program's coordinates by name. Where a point carries R oracle trajectories
(`oracle_R_adj`, `oracle_gen_R`, `oracle_infections`, `oracle_r`,
`oracle_gp_noise`), they are written as its `cuts`, by the program's names.

Usage: rkppl_points.py OUTPUT.jl   (from the repository root)
"""
import json
import math
import sys
from pathlib import Path

HERE = Path("inst/dev/rk/evidence")
SOURCES = [HERE / "observation-params/stage3/reference.json",
           HERE / "combined-nb2-gp/reference.json",
           HERE / "delays/merge1/reference.json",
           HERE / "delays/periodic2/reference.json"]

INT_VECTORS = ["cases", "case_times", "delay_np_pmf_groups",
               "delay_types_groups", "delay_types_id", "breakpoints",
               "day_of_week", "delay_np_est_groups", "delay_np_est_pos",
               "accumulate", "delay_types_p", "delay_max", "delay_dist",
               "delay_params_groups", "delay_weight", "delay_shift",
               "delay_prior_log", "prior_dist"]
FLOAT_VECTORS = ["delay_np_pmf", "params_lower", "params_upper",
                 "prior_dist_params", "delay_np_est_alpha",
                 "delay_params_lower", "delay_params_mean", "delay_params_sd",
                 "delay_prior_corr", "shifted_cases", "delay_params_sample"]
INTS = ["delay_id_generation_time", "n_time", "seeding_time", "initial_window",
        "growth_max_steps", "bp_n", "n_centre", "delay_id_reporting", "gp_M",
        "gp_fixed_from", "observation_family", "week_effect",
        "delay_id_truncation", "use_pop", "future_time", "estimate_r",
        "backcalc_prior", "rt_half_window", "growth_method", "gp_type",
        "param_id_alpha", "param_id_rho", "param_id_dispersion",
        "param_id_fraction", "param_id_pop", "rt_prior_dist"]
FLOATS = ["initial_sd", "growth_tolerance", "obs_weight", "bp_prior_sd", "gp_L",
          "rt_meanlog", "rt_sdlog", "rt_prior_lower", "rt_prior_upper", "nu",
          "w0", "alpha_value", "rho_value", "reporting_overdispersion",
          "fraction_observed", "pop", "pop_floor"]
BOOLS = ["gp_on", "gp_future_fixed", "gp_stationary", "obs_scale",
         "any_accumulate", "initial_as_scale"]


CUTS = ["R_adj", "gen_R", "infections", "r", "gp_noise"]


def number(value):
    if value is None or value == "Inf":
        return math.inf
    if value == "-Inf":
        return -math.inf
    if value == "NaN":
        return math.nan
    return value


def as_list(value):
    return value if isinstance(value, list) else [value]


def one_component_layout(d):
    """Earlier data's two composed PMFs as one component per delay type."""
    g, r = as_list(d.pop("generation_pmf")), as_list(d.pop("reporting_pmf"))
    if r:
        d.update(delay_np_pmf=g + r,
                 delay_np_pmf_groups=[1, len(g) + 1, len(g) + len(r) + 1],
                 delay_types_groups=[1, 2, 3], delay_types_id=[1, 2],
                 delay_id_reporting=2)
    else:
        d.update(delay_np_pmf=g, delay_np_pmf_groups=[1, len(g) + 1],
                 delay_types_groups=[1, 2], delay_types_id=[1],
                 delay_id_reporting=0)
    d["delay_id_generation_time"] = 1
    return d


def with_defaults(data):
    """As delays/check_compiled.py: every input at its off value unless the
    point supplies it, and earlier data in the delay layout."""
    d = dict(data)
    if "generation_pmf" in d:
        d = one_component_layout(d)
    if "gp_squared_exponential" in d and "gp_type" not in d:
        d["gp_type"] = 0 if d.pop("gp_squared_exponential") else 2
        d["nu"] = 1.5
    d.pop("gp_squared_exponential", None)
    defaults = {
        "params_lower": [], "params_upper": [], "prior_dist": [],
        "prior_dist_params": [], "overdispersion_index": 0, "week_effect": 1,
        "day_of_week": [1] * int(d["n_time"]), "obs_scale": False,
        "fraction_observed": 1.0, "fraction_index": 0,
        "delay_np_est_groups": [1], "delay_np_est_alpha": [],
        "delay_np_est_pos": [], "delay_id_truncation": 0,
        "any_accumulate": False, "accumulate": [],
        "delay_types_p": [0] * len(as_list(d["delay_types_id"])),
        "delay_max": [], "delay_dist": [], "delay_params_lower": [],
        "delay_params_mean": [], "delay_params_sd": [],
        "delay_params_groups": [1], "delay_weight": [], "delay_shift": [],
        "delay_prior_log": [], "delay_prior_corr": [], "use_pop": 0,
        "pop": 0.0, "pop_index": 0, "pop_floor": 1.0, "future_time": 0,
        "estimate_r": 1, "backcalc_prior": 0, "shifted_cases": [],
        "rt_half_window": 0, "growth_method": 0, "delay_params_sample": [],
        "alpha_estimated": True, "alpha_value": 0.0, "alpha_lower": 0.0,
        "alpha_upper": math.inf, "alpha_prior_dist": 2,
        "rho_estimated": True, "rho_value": 0.0, "rho_prior_dist": 0,
        "rt_prior_dist": 0, "rt_prior_lower": 0.0,
        "rt_prior_upper": math.inf, "w0": 1.0, "initial_as_scale": True}
    for name, value in defaults.items():
        d.setdefault(name, value)
    return d


def program_data(d):
    """The earlier kernel's inputs as the program's data, and the old q's
    coordinates as (parameter, entry) pairs."""
    gp_on = bool(d["gp_on"])
    hyper = []  # (name, lower, upper, dist, p1, p2)
    if gp_on and d["alpha_estimated"]:
        hyper.append(("alpha", d["alpha_lower"], d["alpha_upper"],
                      d["alpha_prior_dist"], d["alpha_prior_mean"],
                      d["alpha_prior_sd"]))
    if gp_on and d["rho_estimated"]:
        hyper.append(("rho", d["rho_lower"], d["rho_upper"],
                      d["rho_prior_dist"], d["rho_prior_meanlog"],
                      d["rho_prior_sdlog"]))
    h = len(hyper)
    p = dict(d)
    p["params_lower"] = [x[1] for x in hyper] + as_list(d["params_lower"])
    p["params_upper"] = [x[2] for x in hyper] + as_list(d["params_upper"])
    p["prior_dist"] = [x[3] for x in hyper] + as_list(d["prior_dist"])
    p["prior_dist_params"] = ([v for x in hyper for v in x[4:]] +
                              as_list(d["prior_dist_params"]))
    names = [x[0] for x in hyper]
    p["param_id_alpha"] = names.index("alpha") + 1 if "alpha" in names else 0
    p["param_id_rho"] = names.index("rho") + 1 if "rho" in names else 0
    shift = lambda i: i + h if i > 0 else 0
    p["param_id_dispersion"] = shift(d["overdispersion_index"])
    p["param_id_fraction"] = shift(d["fraction_index"])
    p["param_id_pop"] = shift(d["pop_index"])
    if not gp_on:
        p["alpha_value"], p["rho_value"] = 0.0, 1.0
    out = {}
    for k in INT_VECTORS:
        out[k] = ("Int64", [int(v) for v in as_list(p[k])])
    for k in FLOAT_VECTORS:
        out[k] = ("Float64", [float(number(v)) for v in as_list(p[k])])
    for k in INTS:
        out[k] = ("int", int(p[k]))
    for k in FLOATS:
        out[k] = ("float", float(number(p[k])))
    for k in BOOLS:
        out[k] = ("bool", bool(p[k]))
    coordinates = []
    if d["estimate_r"] != 0:
        coordinates += [("R_mean", 1), ("initial_infections", 1)]
    if d["bp_n"] > 0:
        coordinates += [("bp_sd", 1)]
        coordinates += [("bp_effects", j) for j in range(1, d["bp_n"] + 1)]
    if gp_on:
        coordinates += [("params", j) for j in range(1, h + 1)]
        count = 2 * d["gp_M"] if d["gp_type"] == 1 else d["gp_M"]
        coordinates += [("eta", j) for j in range(1, count + 1)]
    coordinates += [("params", h + j)
                    for j in range(1, len(as_list(d["params_lower"])) + 1)]
    if d["week_effect"] > 1:
        coordinates += [("day_of_week_simplex", j)
                        for j in range(1, d["week_effect"])]
    n_np = len(as_list(d["delay_np_est_alpha"]))
    coordinates += [("delay_np_est_raw", j) for j in range(1, n_np + 1)]
    n_delay = len(as_list(d["delay_params_lower"]))
    coordinates += [("delay_params", j) for j in range(1, n_delay + 1)]
    return out, coordinates


def jl(value):
    if isinstance(value, bool):
        return "true" if value else "false"
    if isinstance(value, float):
        if math.isinf(value):
            return "Inf" if value > 0 else "-Inf"
        if math.isnan(value):
            return "NaN"
        return repr(value)
    return repr(value)


def jl_data(out):
    parts = []
    for k, (kind, v) in out.items():
        if kind in ("Int64", "Float64"):
            entries = ", ".join(jl(float(x) if kind == "Float64" else x)
                                for x in v)
            parts.append(f"{k} = {kind}[{entries}]")
        else:
            parts.append(f"{k} = {jl(v)}")
    return "(; " + ", ".join(parts) + ")"


def floats(values):
    return ", ".join(jl(float(number(x))) for x in as_list(values))


def main(output):
    lines = ["# Generated by rkppl_points.py; do not edit.",
             "const REFERENCE_GROUPS = ["]
    total = 0
    for source in SOURCES:
        reference = json.loads(source.read_text())
        for group in reference["groups"]:
            d = with_defaults(group["data"])
            out, coordinates = program_data(d)
            points = []
            for point in group["points"]:
                q = [float(number(x)) for x in as_list(point["q"])]
                assert len(q) == len(coordinates), \
                    (group["name"], len(q), len(coordinates))
                cuts = ", ".join(
                    "%s = Float64[%s]" % (c, floats(point["oracle_" + c]))
                    for c in CUTS if "oracle_" + c in point)
                points.append(
                    "(point = %s, q = Float64[%s], stan_value = %s, "
                    "stan_gradient = Float64[%s], predicted = Float64[%s], "
                    "cuts = (; %s))" % (
                        json.dumps(point["point"]), ", ".join(map(jl, q)),
                        jl(float(point["stan_value"])),
                        floats(point["stan_gradient"]),
                        floats(point["predicted_stan_minus_finite_newton"]),
                        cuts))
                total += 1
            lines.append(
                "(source = %s, name = %s, gradient_exception = %s, "
                "value_exception = %s," % (
                    json.dumps(str(source)), json.dumps(group["name"]),
                    jl(bool(group.get("stan_gradient_exception"))),
                    jl(bool(group.get("stan_value_exception")))))
            lines.append(" data = " + jl_data(out) + ",")
            lines.append(" coordinates = [" + ", ".join(
                f"(:{n}, {j})" for n, j in coordinates) + "],")
            lines.append(" points = [" + ",\n  ".join(points) + "]),")
    lines.append("]")
    Path(output).write_text("\n".join(lines) + "\n")
    groups = sum(1 for line in lines if line.startswith("(source"))
    print(f"{total} points in {groups} groups")


if __name__ == "__main__":
    main(sys.argv[1])
