#!/usr/bin/env python3
"""Compare two compiled model libraries bit for bit at the points of reference
files: value and gradient of each point, inputs bound by each library's own
schema. Usage: compare_libraries.py LIB_A SCHEMA_A LIB_B SCHEMA_B REFERENCE...
Helpers mirror inst/dev/rk/evidence/delays/check_compiled.py."""
import ctypes as C, json, math, struct, sys

f, i = C.c_double, C.c_int64
pf, pi = C.POINTER(f), C.POINTER(i)
scalars = {"Float64": f, "Int64": i, "Bool": C.c_bool}

def as_list(v):
    return v if isinstance(v, list) else [v]

def number(v):
    return math.inf if v in (None, "Inf") else (-math.inf if v == "-Inf" else v)

def one_component_layout(d):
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
    d = dict(data)
    if "generation_pmf" in d:
        d = one_component_layout(d)
    defaults = {"params_lower": [], "params_upper": [], "prior_dist": [],
                "prior_dist_params": [], "overdispersion_index": 0, "week_effect": 1,
                "day_of_week": [1] * int(d["n_time"]), "obs_scale": False,
                "fraction_observed": 1.0, "fraction_index": 0,
                "delay_np_est_groups": [1], "delay_np_est_alpha": [], "delay_np_est_pos": [],
                "delay_id_truncation": 0, "any_accumulate": False, "accumulate": [],
                "delay_types_p": [0] * len(as_list(d["delay_types_id"])), "delay_max": [],
                "delay_dist": [], "delay_params_lower": [], "delay_params_mean": [],
                "delay_params_sd": [], "delay_params_groups": [1], "delay_weight": []}
    for k, v in defaults.items():
        d.setdefault(k, v)
    return d

class Library:
    def __init__(self, path, schema_path):
        self.lib = C.CDLL(path)
        schema = json.load(open(schema_path))
        self.typemap, self.names = dict(schema), [n for n, _ in schema]
        sig = []
        for n in self.names:
            t = self.typemap[n]
            sig += [pf if "Float64" in t else pi, i] if t.startswith("Vector") else [scalars[t]]
        self.value = self.lib.epinow2_observation_value
        self.value.argtypes, self.value.restype = sig, f
        self.gradient = self.lib.epinow2_observation_gradient
        self.gradient.argtypes, self.gradient.restype = sig + [pf], None

    def bind(self, d):
        args, keep = [], []
        for n in self.names:
            t, v = self.typemap[n], d[n]
            if t.startswith("Vector"):
                kind = f if "Float64" in t else i
                v = [float(number(x)) for x in as_list(v)] if kind is f else [int(x) for x in as_list(v)]
                a = (kind * len(v))(*v); keep.append(a); args += [a, len(a)]
            elif t == "Float64": args.append(float(number(v)))
            elif t == "Bool": args.append(bool(v))
            else: args.append(int(v))
        return args, keep

    def __call__(self, d):
        args, keep = self.bind(d)
        g = (f * len(as_list(d["q"])))()
        v = self.value(*args); self.gradient(*args, g)
        return v, list(g)

bits = lambda xs: [struct.pack("<d", x) for x in as_list(xs)]
a, b = Library(sys.argv[1], sys.argv[2]), Library(sys.argv[3], sys.argv[4])
for ref in sys.argv[5:]:
    n = same = same_value = 0
    worst = 0.0
    for group in json.load(open(ref))["groups"]:
        data = with_defaults(group["data"])
        for p in group["points"]:
            d = dict(data, q=p["q"])
            (va, ga), (vb, gb) = a(d), b(d)
            n += 1
            same_value += bits(va) == bits(vb)
            same += bits(va) == bits(vb) and bits(ga) == bits(gb)
            scale = max(1.0, max(abs(x) for x in ga))
            worst = max(worst, max(abs(x - y) for x, y in zip(ga, gb)) / scale)
    print(f"{ref}: {same} of {n} points bit-identical (values {same_value}); max gradient difference {worst:.3g} scaled")
