#!/usr/bin/env python3
"""Whether two check_native.jl results agree bit for bit.

Compares every group's coordinate order (old_to_program) and every point's
log density, gradient and oracle trajectory differences, as JSON records them
(shortest round-trip decimals, so equal text is equal bits).

Usage: compare_native.py EARLIER.json LATER.json
"""
import json
import sys

earlier, later = (json.load(open(p)) for p in sys.argv[1:3])
old = {r["name"]: r for r in earlier["results"]}
new = {r["name"]: r for r in later["results"]}
assert set(old) == set(new), "the runs checked different groups"
counts = dict(groups=len(old), order=0, points=0, value=0, gradient=0, cuts=0)
for name, a in old.items():
    b = new[name]
    counts["order"] += a["old_to_program"] == b["old_to_program"]
    for p, q in zip(a["points"], b["points"], strict=True):
        assert p["point"] == q["point"]
        counts["points"] += 1
        counts["value"] += p["value"] == q["value"]
        counts["gradient"] += p["gradient"] == q["gradient"]
        counts["cuts"] += p["cut_differences"] == q["cut_differences"]
print("failures", later["failures"], "skipped", len(later["skipped"]))
print(" ".join(f"{k} {v}" for k, v in counts.items()))
same = (counts["order"] == counts["groups"] and
        counts["value"] == counts["gradient"] == counts["cuts"] == counts["points"])
print("BIT_IDENTICAL" if same and not later["failures"] else "DIFFERENT")
