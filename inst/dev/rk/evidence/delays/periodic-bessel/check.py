#!/usr/bin/env python3
"""Check scalar values from check.R against 60-digit mpmath Bessel values."""
import json
import sys

import mpmath as mp

mp.mp.dps = 60
groups = json.load(open(sys.argv[1]))
rows = []
for group in groups:
    for point in group["points"]:
        x = mp.mpf(point["x"])
        for order, (r_scaled, stan_log) in enumerate(
                zip(point["r_scaled"], point["stan_log"]), 1):
            truth = mp.besseli(order, x) * mp.exp(-x)
            r_error = float(mp.mpf(r_scaled) / truth - 1)
            stan_error = float(mp.exp(mp.mpf(stan_log) - x) / truth - 1)
            assert abs(r_error) < 1e-12
            rows.append(dict(group=group["name"], point=point["point"],
                             order=order, x=float(x), scaled=str(truth),
                             r_relative_error=r_error,
                             stan_relative_error=stan_error))
assert max(abs(row["stan_relative_error"]) for row in rows) > 1e-8
json.dump(dict(mpmath=mp.__version__, digits=mp.mp.dps, rows=rows),
          open(sys.argv[2], "w"), indent=2)
print("R / 60-digit maximum relative error:",
      max(abs(row["r_relative_error"]) for row in rows))
print("Stan / 60-digit maximum relative error:",
      max(abs(row["stan_relative_error"]) for row in rows))
