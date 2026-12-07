#!/usr/bin/env python3
"""Evaluate saved points with the standalone full-model Stan executable."""
import json
import math
import subprocess
import sys
from pathlib import Path

executable, inputs, source, output = map(Path, sys.argv[1:])
reference = json.loads(source.read_text())
for group in reference["groups"]:
    order = group["rk_to_stan"]
    lines = []
    for point in group["points"]:
        q = point["q"]
        u = [0.0] * len(q)
        for i, j in enumerate(order):
            u[j - 1] = q[i]
        lines.append(" ".join(map(repr, u)))
    text = "\n".join(lines) + "\n"
    command = [str(executable.resolve()),
               str(inputs / (group["name"] + ".json"))]
    result = subprocess.check_output(command, input=text, text=True)
    assert result == subprocess.check_output(command, input=text, text=True)
    for point, line in zip(group["points"], result.splitlines(), strict=True):
        values = list(map(float, line.split()))
        assert len(values) == len(point["q"]) + 1
        assert all(map(math.isfinite, values))
        point["stan_value"] = values[0]
        point["stan_gradient"] = [values[j] for j in order]
    offsets = [p["stan_value"] - p["oracle_log_density"]
               for p in group["points"]]
    group["stan_minus_oracle"] = offsets
    group["stan_minus_oracle_spread"] = max(
        abs(x - offsets[0]) for x in offsets)
    print("EVALUATED", group["name"], len(group["points"]), "points")
reference["stan_evaluator"] = (
    "Cached full-model C++, using log_prob_grad<true,true> directly")
reference["sampler_chains"] = 0
reference["transformed_output"] = "Not evaluated."
output.write_text(json.dumps(reference, indent=2))
