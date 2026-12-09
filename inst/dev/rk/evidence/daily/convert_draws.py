"""The research's stored London draws (daily/xB/day{t}_B.npz, deflate
compressed, which NPZ.jl cannot read) as plain day{t}_x.npy and
day{t}_names.json.
Usage: python3 -I convert_draws.py SOURCE_DIR OUTPUT_DIR FIRST LAST"""
import json
import sys

import numpy as np

source, output = sys.argv[1], sys.argv[2]
first, last = int(sys.argv[3]), int(sys.argv[4])
for t in range(first, last + 1):
    z = np.load(f"{source}/day{t}_B.npz")
    x = np.ascontiguousarray(z["x"].astype(np.float32))
    np.save(f"{output}/day{t}_x.npy", x)
    with open(f"{output}/day{t}_names.json", "w") as f:
        json.dump([str(n) for n in z["names"]], f)
