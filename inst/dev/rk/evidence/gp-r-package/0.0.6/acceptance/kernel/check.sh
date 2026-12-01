#!/usr/bin/env bash
# Gate for the rkgpeval 0.0.6 kernel (libEnzyme 71799732), before assembly.
# Run from the repository root:  bash RUN/check.sh RUN
# For the native LLVM library and the GCC and Clang builds of kernel.c:
#  - the full cut passes the observation gate at the 57 accepted points, with
#    the 30-point combined regression (check_compiled.py, as for 0.0.4);
#  - the staged cut equals the full cut bit for bit (check_staged.py);
#  - full and staged values and gradients are compared with 0.0.4's accepted
#    kernel results (../0.0.4/development/kernel/), and the full cut with the
#    accepted stage 3 results of libEnzyme 6290f193.
# Nothing is compiled, fitted or sampled here.
set -uo pipefail
run=$(cd "$1" && pwd)
ev=inst/dev/rk/evidence
old=$ev/gp-r-package/0.0.4/development/kernel
status=0
for lib in "$run/build/llvm/package-llvm.so" "$run/build/c/package-c-gcc.so" "$run/build/c/package-c-clang.so"; do
  tag=$(basename "$lib" .so)
  mkdir -p "$run/check/$tag"
  python3 $ev/observation-params/check_compiled.py --symbol gp_full --library "$lib" \
    --reference $ev/observation-params/stage3/reference.json \
    --schema $ev/observation-params/stage3-enzyme-6290f193/schema.json \
    --output "$run/check/$tag/full-results.json" \
    --regression $ev/combined-nb2-gp/reference.json \
    --regression-saved $ev/combined-nb2-gp/llvm-results.json | sed "s/^/$tag full: /" || status=1
  python3 $ev/gp-r-package/0.0.4/development/check_staged.py "$lib" "$run/emit/schema.json" \
    $ev/observation-params/stage3/reference.json $ev/combined-nb2-gp/reference.json \
    "$run/check/$tag/staged-results.json" | sed "s/^/$tag /" || status=1
done
python3 - "$run" "$old" "$ev/observation-params/stage3-enzyme-6290f193/llvm-results.json" <<'PY' || status=1
import json, struct, sys
from pathlib import Path
run, old, accepted = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])


def full_points(path):
    return [(p["value_bits"], p["gradient_bits"], float.fromhex(p["value_bits"]),
             [float.fromhex(x) for x in p["gradient_bits"]])
            for g in json.loads(path.read_text())["results"] for p in g["points"]]


def staged_points(path):
    unpack = lambda h: struct.unpack("<d", bytes.fromhex(h))[0]
    return [(p["value_bits"], p["gradient_bits"], unpack(p["value_bits"]),
             [unpack(x) for x in p["gradient_bits"]])
            for p in json.loads(path.read_text())["results"]]


def compare(new, ref):
    assert len(new) == len(ref), (len(new), len(ref))
    same, worst_value, worst_gradient = 0, 0.0, 0.0
    for (vb, gb, v, g), (rvb, rgb, rv, rg) in zip(new, ref):
        same += vb == rvb and gb == rgb
        worst_value = max(worst_value, abs(v - rv) / (1 + abs(rv)))
        worst_gradient = max([worst_gradient] + [abs(a - b) / (1 + abs(b)) for a, b in zip(g, rg)])
    return {"points": len(new), "bit_identical": same,
            "max_scaled_value_difference": worst_value,
            "max_scaled_gradient_difference": worst_gradient}


gate = {"status": "PASS", "fits": 0, "chains": 0, "libraries": {}}
for tag in ("package-llvm", "package-c-gcc", "package-c-clang"):
    full = json.loads((run / "check" / tag / "full-results.json").read_text())
    staged = json.loads((run / "check" / tag / "staged-results.json").read_text())
    entry = {
        "library_sha256": full["library_sha256"],
        "observation_gate": full["status"],
        "regression": full["regression"],
        "staged_equals_full": f'{staged["staged_equals_full"]} of {staged["points"]}',
        "full_vs_0.0.4": compare(full_points(run / "check" / tag / "full-results.json"),
                                 full_points(old / f"{tag}-full-results.json")),
        "staged_vs_0.0.4": compare(staged_points(run / "check" / tag / "staged-results.json"),
                                   staged_points(old / f"{tag}-staged-results.json")),
        "full_vs_accepted_stage3_6290f193": compare(
            full_points(run / "check" / tag / "full-results.json"), full_points(accepted)),
    }
    ok = (full["status"] == "PASS" and staged["status"] == "PASS"
          and full["regression"]["bit_identical_points"] == full["regression"]["points"]
          and all(entry[k]["bit_identical"] == entry[k]["points"]
                  for k in ("full_vs_0.0.4", "staged_vs_0.0.4", "full_vs_accepted_stage3_6290f193")))
    entry["bit_identical_everywhere"] = ok
    gate["status"] = gate["status"] if ok else "FAIL"
    gate["libraries"][tag] = entry
    for k in ("full_vs_0.0.4", "staged_vs_0.0.4", "full_vs_accepted_stage3_6290f193"):
        c = entry[k]
        print(f'{tag} {k}: bit-identical at {c["bit_identical"]} of {c["points"]} points; '
              f'max scaled value {c["max_scaled_value_difference"]:.3g}, '
              f'gradient {c["max_scaled_gradient_difference"]:.3g}')
    print(f'{tag} staged equals full at {entry["staged_equals_full"]} points; regression '
          f'{full["regression"]["bit_identical_points"]} of {full["regression"]["points"]} bit-identical')
(run / "check" / "gate.json").write_text(json.dumps(gate, indent=1) + "\n")
print("GATE", gate["status"])
sys.exit(0 if gate["status"] == "PASS" else 1)
PY
exit $status
