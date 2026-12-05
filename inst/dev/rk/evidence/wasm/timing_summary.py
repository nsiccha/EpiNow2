"""Summarise time_all.sh output: per configuration and build, the median over
rounds of the first and of the last in-process repeat (ns per gradient), and
the warm ratio to nat-pkg. Usage: timing_summary.py timing.txt"""
import collections
import statistics
import sys

runs = collections.defaultdict(list)
for line in open(sys.argv[1]):
    parts = line.split()
    if len(parts) < 6:
        continue
    _, config, build, *reps = parts
    runs[config, build].append([float(x) for x in reps])
configs = list(dict.fromkeys(c for c, _ in runs))
builds = list(dict.fromkeys(b for _, b in runs))
print("point | build | first repeat ns | warm ns | warm / nat-pkg")
for c in configs:
    base = statistics.median(r[-1] for r in runs[c, "nat-pkg"])
    for b in builds:
        first = statistics.median(r[0] for r in runs[c, b])
        warm = statistics.median(r[-1] for r in runs[c, b])
        print(f"{c} | {b} | {first:.0f} | {warm:.0f} | {warm / base:.2f}")
