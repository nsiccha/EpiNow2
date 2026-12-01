#!/usr/bin/env python3
"""Write the package's combined NB2/GP test data from saved references.

Inputs are the committed combined validation records: reference.json (oracle
values, oracle finite differences and data) and llvm-results.json (saved
compiled values and gradients). Nothing is evaluated here.

python3 make_combined_fixtures.py EVIDENCE_DIRECTORY OUTPUT_R_FILE
"""
import json
import math
import sys
from pathlib import Path

evidence, output = Path(sys.argv[1]), Path(sys.argv[2])
reference = json.loads((evidence / "reference.json").read_text())
compiled = json.loads((evidence / "llvm-results.json").read_text())


def literal(value):
    if isinstance(value, bool):
        return "TRUE" if value else "FALSE"
    if isinstance(value, int):
        return str(value)
    if isinstance(value, float):
        if math.isinf(value):
            return "Inf" if value > 0 else "-Inf"
        assert math.isfinite(value)
        return repr(value)
    if value in ("Inf", "-Inf"):
        return value
    raise TypeError(value)


def vector(values):
    values = values if isinstance(values, list) else [values]
    return "numeric(0)" if not values else "c(" + ",".join(literal(v) for v in values) + ")"


vectors = {"cases", "case_times", "generation_pmf", "breakpoints", "reporting_pmf"}
groups = []
for rgroup, cgroup in zip(reference["groups"], compiled["results"]):
    assert rgroup["name"] == cgroup["name"]
    data = ",".join(
        f"`{k}`=" + (vector(v) if k in vectors else literal(v))
        for k, v in rgroup["data"].items())
    points = []
    for rpoint, cpoint in zip(rgroup["points"], cgroup["points"]):
        assert rpoint["point"] == cpoint["point"]
        assert [float.fromhex(x) for x in cpoint["gradient_bits"]] == cpoint["gradient"]
        points.append(
            f"list(`point`=\"{rpoint['point']}\",`q`={vector(rpoint['q'])},"
            f"`value`={literal(float.fromhex(cpoint['value_bits']))},"
            f"`gradient`={vector([float.fromhex(x) for x in cpoint['gradient_bits']])},"
            f"`oracle_value`={literal(rpoint['oracle_log_density'])},"
            f"`oracle_fd`={vector(rpoint['oracle_fd_gradient'])})")
    groups.append(f"list(`name`=\"{rgroup['name']}\",`data`=list({data}),`points`=list(\n"
                  + ",\n".join(points) + "))")
header = ("# Combined fixed-dispersion NB2/GP points with saved compiled values and\n"
          "# gradients and independent oracle values and finite differences.\n"
          "# Generated from EpiNow2 inst/dev/rk/evidence/combined-nb2-gp/.\n")
output.write_text(header + "combined <- list(\n" + ",\n".join(groups) + "\n)\n")
print("wrote", output, sum(len(g["points"]) for g in reference["groups"]), "points")
