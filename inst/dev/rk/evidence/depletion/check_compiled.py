"""Run the existing compiled-model gate, then the small-infection points.

Pass the usual delays/check_compiled.py arguments; its --output is preserved.
The final argument is the extra JSON from this directory's reference.R.
"""
import json
from pathlib import Path
import runpy
import sys

small = json.loads(Path(sys.argv.pop()).read_text())
gate_path = Path(__file__).parent / "../delays/check_compiled.py"
gate = runpy.run_path(str(gate_path))
evaluate = gate["evaluate"]
scaled = gate["scaled"]
worst_oracle = worst_fd = 0.0
results = []
for group in small["groups"]:
    point = group["points"][0]
    data = gate["with_defaults"](dict(group["data"], q=point["q"]))
    value, gradient = evaluate(data)
    error = abs(value - point["oracle_log_density"])
    assert error < 1e-9, (group["name"], "density", error)
    oracle_error = scaled(gradient, point["oracle_fd_gradient"])
    worst_oracle = max(worst_oracle, oracle_error)
    assert oracle_error < 2e-7, (group["name"], "oracle", oracle_error)
    for h in (1e-3, 1e-4):
        fd = []
        for j in range(len(data["q"])):
            def at(step):
                q = list(data["q"])
                q[j] += step
                return evaluate(dict(data, q=q), repeats=1)[0]

            fd.append((at(-2 * h) - 8 * at(-h) + 8 * at(h) - at(2 * h))
                      / (12 * h))
        error = scaled(gradient, fd)
        worst_fd = max(worst_fd, error)
        assert error < 2e-7, (group["name"], "finite differences", h, error)
    results.append(dict(name=group["name"], value=value, gradient=gradient))
output = Path(gate["options"].output)
output.with_suffix(".small.json").write_text(json.dumps(dict(
    results=results, max_oracle_gradient_error=worst_oracle,
    max_finite_difference_error=worst_fd), indent=2) + "\n")
print("PASS", len(results), "small-infection/control points;",
      "oracle gradient error", worst_oracle, "finite differences", worst_fd)
