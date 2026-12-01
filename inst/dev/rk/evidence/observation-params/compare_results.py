#!/usr/bin/env python3
"""Compare a rebuilt stage's compiled results with accepted ones, bit for bit.

Usage: compare_results.py ACCEPTED_EVIDENCE_DIRECTORY NEW_RUN_DIRECTORY

Every results file of the accepted stage (native LLVM and each portable C
build) is compared with the file of the same name in the new run: each point's
value and gradient bits, and the 30-point regression summary. Exits nonzero on
any difference.
"""
import json
import pathlib
import sys

accepted, new = (pathlib.Path(p) for p in sys.argv[1:3])
failed = False
for path in sorted(accepted.glob("*results.json")):
    a, b = (json.loads(p.read_text()) for p in (path, new / path.name))
    pairs = [((ga["name"], x["point"]), x, y) for ga, gb in zip(a["results"], b["results"])
             for x, y in zip(ga["points"], gb["points"])]
    assert all(ga["name"] == gb["name"] for ga, gb in zip(a["results"], b["results"]))
    same = [key for key, x, y in pairs
            if x["value_bits"] == y["value_bits"] and x["gradient_bits"] == y["gradient_bits"]]
    regression = b["regression"]["bit_identical_points"] == b["regression"]["points"]
    print(f"{path.name}: bit-identical to the accepted results at {len(same)} of {len(pairs)} points;"
          f" regression {b['regression']['bit_identical_points']} of {b['regression']['points']}")
    failed |= len(same) != len(pairs) or not regression
sys.exit(1 if failed else 0)
