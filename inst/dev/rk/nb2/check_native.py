"""Compare completed native Julia values with the retained R/Stan reference."""
import json
import math
from pathlib import Path
import sys

out = Path(sys.argv[1])
reference = json.loads((out / "reference.json").read_text())
actual = [float(x) for x in (out / "native-values.txt").read_text().split()]
points = [p for group in reference["groups"] for p in group["points"]]
if len(actual) != len(points):
    raise ValueError("Native values do not cover every reference point")
expected = [p["expected"]["log_density"] for p in points]
if not all(math.isfinite(x) for x in actual + expected):
    raise ValueError("Non-finite density value")
errors = [x - y for x, y in zip(actual, expected)]
scaled = [abs(e) / (1 + abs(y)) for e, y in zip(errors, expected)]
if max(scaled) >= 1e-10:
    raise ValueError("Native density disagreement exceeds the retained limit")
result = {
    "points": len(points), "sampler_chains": 0,
    "density_max_absolute_error": max(map(abs, errors)),
    "density_max_scaled_error": max(scaled),
    "errors": errors,
    "acceptance": "Native Julia density only; no compiled gradient claim.",
}
(out / "native-comparison.json").write_text(
    json.dumps(result, indent=2) + "\n"
)
print(json.dumps({k: v for k, v in result.items() if k != "errors"}, indent=2))
