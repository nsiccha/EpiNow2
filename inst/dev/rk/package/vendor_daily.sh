#!/usr/bin/env bash
# Regenerate the daily-carry C++17 source, R bindings, Rcpp registration,
# third-party notice and provenance shipped in src/ and inst/rk/ from
# inst/dev/rk/generated/daily.jl at one ReactiveKernels commit. Version 0.1.620
# removes calls to stderr and abort from the generated pocketfft code.
#
# Usage, from the worktree root:
#   vendor_daily.sh ENV RK_DIR [--verify]
#   ENV     Julia environment with ReactiveKernels (>= 0.1.620) from RK_DIR,
#           ReactiveKernelsPPL and AbstractFFTs
#   RK_DIR  that clean ReactiveKernels checkout
set -euo pipefail
ENV=$(realpath "${1:?Julia environment}")
RK=$(realpath "${2:?ReactiveKernels checkout}")
MODE=${3:-}
W=$(git rev-parse --show-toplevel)
test -z "$(git -C "$RK" status --porcelain)" || {
  echo "$RK has uncommitted changes" >&2
  exit 1
}
OUT=$(mktemp -d "${TMPDIR:-/tmp}/rk-daily-vendor.XXXXXX")
trap 'rm -rf "$OUT"' EXIT

julia --startup-file=no --project="$ENV" \
  "$W/inst/dev/rk/package/emit_daily.jl" "$OUT"
julia --startup-file=no --project="$ENV" -e '
using ReactiveKernels, ReactiveKernelsPPL
println(pkgversion(ReactiveKernels), " ", pkgversion(ReactiveKernelsPPL))' \
  > "$OUT/versions.txt"

python3 - "$W" "$RK" "$OUT" "$MODE" <<'PY'
import hashlib, json, re, subprocess, sys
from pathlib import Path

root, rk, out = map(Path, sys.argv[1:4])
verify = sys.argv[4] == "--verify"
sha = lambda b: hashlib.sha256(b).hexdigest()

rk_ver, ppl_ver = (out / "versions.txt").read_text().split()
rk_sha = subprocess.check_output(
    ["git", "-C", str(rk), "rev-parse", "HEAD"], text=True).strip()

cpp_bytes = (out / "rk_daily.cpp").read_bytes()
notices = list(dict.fromkeys(
    re.findall(r"/\* RK_CPP_THIRD_PARTY_NOTICE\b.*?\*/",
               cpp_bytes.decode("utf-8"), flags=re.DOTALL)))
if not notices:
    sys.exit("expected pocketfft RK_CPP_THIRD_PARTY_NOTICE in rk_daily.cpp")
notice_bytes = ("\n\n".join(notices) + "\n").encode("utf-8")

files = {
    "src/rk_daily.cpp": cpp_bytes,
    "src/rk_daily.h": (out / "rk_daily.h").read_bytes(),
    "src/rk_daily_bindings.c": (out / "rk_daily_bindings.c").read_bytes(),
    "src/rk_daily_exports.cpp": (out / "rk_daily_exports.cpp").read_bytes(),
    "inst/rk/DAILY_NOTICE": notice_bytes,
}

def model_meta(rel):
    p = root / rel
    c = subprocess.check_output(
        ["git", "-C", str(root), "log", "-1", "--format=%H", "--", rel],
        text=True).strip()
    return {"path": rel, "sha256": sha(p.read_bytes()), "last_commit": c}

provenance = {
    "generator": "inst/dev/rk/package/vendor_daily.sh",
    "package": "EpiNow2",
    "name": "rk_daily",
    "reactivekernels": {
        "version": rk_ver,
        "rkppl_version": ppl_ver,
        "commit": rk_sha,
        "dirty": False,
    },
    "entries": [
        "epinow2_coordinate_layout",
        "epinow2_daily_carry_rotation",
        "epinow2_daily_carry_recentre",
    ],
    "sources": [
        model_meta("inst/dev/rk/generated/daily.jl"),
        model_meta("inst/dev/rk/generated/primary.jl"),
        model_meta("inst/dev/rk/package/emit_daily.jl"),
    ],
    "files": {k: sha(v) for k, v in sorted(files.items())},
}
prov_bytes = (json.dumps(provenance, indent=2) + "\n").encode("utf-8")

if verify:
    expected = json.loads((root / "inst/rk/daily_provenance.json").read_text())
    diffs = []
    if provenance["files"] != expected.get("files"):
        diffs.append("files")
    for k in ("reactivekernels", "entries", "sources"):
        if provenance[k] != expected.get(k):
            diffs.append(k)
    for rel, data in files.items():
        if sha((root / rel).read_bytes()) != sha(data):
            diffs.append(f"on-disk:{rel}")
    if diffs:
        sys.exit("daily verification differs in: " + ", ".join(diffs))
    print("DAILY_VENDOR_VERIFY_PASS", len(files), "files")
    sys.exit(0)

for rel, data in files.items():
    dst = root / rel
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_bytes(data)
(root / "inst/rk/daily_provenance.json").write_bytes(prov_bytes)
print("vendored", len(files), "daily files into", root)
for rel in sorted(files):
    print(" ", rel, len(files[rel]), "bytes")
PY
