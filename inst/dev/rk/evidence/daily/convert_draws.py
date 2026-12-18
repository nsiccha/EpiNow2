"""Posterior draws of London's first t days in Stan's unconstrained
coordinates, as plain day{t}_q.npy files that check_london.R reads (R cannot
read compressed NPZ archives). Each source is an NPZ archive whose array X
holds the draws as draws x chains x coordinates, in the order of the
program that sampled them: Stan's, with the WEEK day-of-week coordinates
first, which this moves last. N draws are taken evenly spaced over all of
them.
Usage:
  python3 -I convert_draws.py OUTPUT_DIR N WEEK T=FILE.npz [T=FILE.npz ...]
"""
import sys

import numpy as np

output, n, week = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
for arg in sys.argv[4:]:
    t, path = arg.split("=", 1)
    x = np.load(path)["X"]
    x = x.reshape(-1, x.shape[-1])
    spaced = np.linspace(0, len(x) - 1, min(n, len(x))).round()
    take = np.unique(spaced.astype(int))
    q = np.concatenate([x[take, week:], x[take, :week]], axis=1)
    q = np.ascontiguousarray(q.astype(np.float32))
    np.save(f"{output}/day{int(t)}_q.npy", q)
    print(f"day {int(t)}: {len(take)} of {len(x)} draws, "
          f"{q.shape[1]} coordinates")
