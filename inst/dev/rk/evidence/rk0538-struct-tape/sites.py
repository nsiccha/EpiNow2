#!/usr/bin/env python3
"""Attribute allocation calls per gradient to the functions that make them.

Usage: sites.py SITES_FILE GRADIENTS BACKENDS... > table

SITES_FILE is alloc_sites.c's output for one alloc.R run whose backends were
given in the order BACKENDS; alloc.R loops fixtures, then backends, and makes
two counting calls each. Each call site is mapped to its enclosing symbol with
`nm` and the counts are divided by GRADIENTS. Prints, per fixture, the calls
per gradient of every function in which the backends differ.
"""
import bisect
import collections
import subprocess
import sys

path, gradients, backends = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
FIXTURES = ["rep3_poisson_gp_off", "gt2_rep2_nb2_matern32",
            "all_composed_SE_length100_basis16", "all_accumulated_SE_length100_basis16"]
symbols = {}


def symbol(obj, offset):
    if obj not in symbols:
        out = subprocess.run(["nm", "--defined-only", "-n", "-C", obj], capture_output=True,
                             text=True).stdout
        table = []
        for line in out.splitlines():
            parts = line.split(maxsplit=2)
            if len(parts) == 3 and parts[1] in "tTwW":
                table.append((int(parts[0], 16), parts[2]))
        symbols[obj] = table
    table = symbols[obj]
    k = bisect.bisect_right([a for a, _ in table], offset) - 1
    name = table[k][1] if k >= 0 else "?"
    # The kernel libraries differ by backend; key their functions by name alone.
    kernel = obj.endswith(".so") and ("rk5" in obj.rsplit("/", 1)[-1])
    return name if kernel else f"{obj.rsplit('/', 1)[-1]}:{name}"


blocks, current = [], None
for line in open(path):
    if line.startswith("# end"):
        current = collections.Counter()
        blocks.append(current)
        continue
    kind, n, obj, offset = line.split()
    where = symbol(obj, int(offset, 16)) if obj != "?" else "?"
    current[(kind, where)] += int(n)

assert len(blocks) == 2 * len(FIXTURES) * len(backends), len(blocks)
for f, fixture in enumerate(FIXTURES):
    per = {}
    for b, backend in enumerate(backends):
        first = blocks[2 * (f * len(backends) + b)]
        second = blocks[2 * (f * len(backends) + b) + 1]
        assert first == second, (fixture, backend, "repeats disagree")
        per[backend] = first
    keys = sorted(set().union(*per.values()), key=lambda k: (k[1], k[0]))
    print(f"## {fixture}")
    print("kind | function | " + " | ".join(backends))
    for kind, where in keys:
        values = [per[b][(kind, where)] / gradients for b in backends]
        if len(set(values)) > 1:
            print(f"{kind} | {where} | " + " | ".join(f"{v:g}" for v in values))
    totals = [sum(n for (k, _), n in per[b].items() if k == "malloc") / gradients for b in backends]
    print("malloc total | | " + " | ".join(f"{v:g}" for v in totals))
    print()
