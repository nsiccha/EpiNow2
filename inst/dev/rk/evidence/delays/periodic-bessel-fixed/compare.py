#!/usr/bin/env python3
"""Verify the original control and gate the fixed full-model reference."""
import copy
import json
import math
import sys
from pathlib import Path

saved, control, fixed, compiled = [json.loads(Path(p).read_text())
                                   for p in sys.argv[1:5]]
out = Path(sys.argv[5])
numbers = lambda x: x if isinstance(x, list) else [x]
rows = []
for a, b, c, rk in zip(saved["groups"], control["groups"],
                        fixed["groups"], compiled["results"], strict=True):
    assert a["name"] == b["name"] == c["name"] == rk["name"]
    offsets = {"control": [], "fixed": []}
    points = []
    for pa, pb, pc, pr in zip(a["points"], b["points"], c["points"],
                              rk["points"], strict=True):
        assert pa["point"] == pb["point"] == pc["point"] == pr["point"]
        assert pa["q"] == pb["q"] == pc["q"]
        assert abs(pa["stan_value"] - pb["stan_value"]) < 1e-10
        ga, gb = (numbers(p["stan_gradient"]) for p in (pa, pb))
        assert max(abs(x - y) for x, y in zip(ga, gb, strict=True)) < 1e-9
        row = {"point": pa["point"]}
        for label, p in (("control", pb), ("fixed", pc)):
            grad = numbers(p["stan_gradient"])
            prediction = numbers(p["predicted_stan_minus_finite_newton"])
            residual = [s - r - d for s, r, d in
                        zip(grad, pr["gradient"], prediction, strict=True)]
            absolute = max(map(abs, residual))
            scaled = max(abs(x) / (1 + abs(s)) for x, s in
                         zip(residual, grad, strict=True))
            assert math.isfinite(absolute) and math.isfinite(scaled)
            if label == "fixed":
                assert absolute < 5e-7 and scaled < 2e-7, (
                    a["name"], pa["point"], absolute, scaled)
            row[label + "_gradient_residual_abs"] = absolute
            row[label + "_gradient_residual_scaled"] = scaled
            offsets[label].append(p["stan_value"] - pr["value"])
        points.append(row)
    spreads = {label: max(abs(x - values[0]) for x in values)
               for label, values in offsets.items()}
    assert spreads["fixed"] < 1e-9, (a["name"], spreads)
    rows.append(dict(name=a["name"], density_offset_spread=spreads,
                     points=points))

# Only this new reference loses the named Bessel exception. Historical
# references and installed StanHeaders retain their original contract.
clean = copy.deepcopy(fixed)
clean["stan_math_header_override"] = {
    "repository": "nsiccha/math",
    "commit": "f4a13d61fe7f63cb60b4b47a074feb1295c0133d",
    "header": "stan/math/prim/fun/log_modified_bessel_first_kind.hpp",
    "sha256": (
        "e1112121cebedea39b3c79c5d0b0d2e3636037ccce7130fc6c40058c404f9f35"),
    "installed_StanHeaders_changed": False,
}
for group in clean["groups"]:
    for field in ("stan_value_exception", "stan_gradient_exception"):
        if group.get(field):
            assert group[field] == (
                "Stan Math log Bessel accuracy at large arguments")
            del group[field]
clean["stan_minus_oracle_max_spread"] = max(
    g["stan_minus_oracle_spread"] for g in clean["groups"])
clean["checked_stan_minus_oracle_max_spread"] = clean[
    "stan_minus_oracle_max_spread"]
(out / "reference-accepted.json").write_text(json.dumps(clean, indent=2))
summary = dict(groups=rows, points=sum(len(r["points"]) for r in rows),
               all_fixed_points_pass=True, sampler_chains=0,
               installed_StanHeaders_changed=False)
(out / "comparison.json").write_text(json.dumps(summary, indent=2))
for label in ("control", "fixed"):
    print(label, "max density spread",
          max(r["density_offset_spread"][label] for r in rows),
          "max gradient residual",
          max(p[label + "_gradient_residual_abs"] for r in rows
              for p in r["points"]))
print("ALL_FIXED_POINTS_PASS", summary["points"])
