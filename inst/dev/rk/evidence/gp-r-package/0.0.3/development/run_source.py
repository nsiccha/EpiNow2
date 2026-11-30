#!/usr/bin/env python3
"""Source build, install, tests and R CMD check of rkgpeval 0.0.3.

Adapted from the compiler owner's 0.0.2 driver (../../0.0.2/development/).
python3 run_source.py PACKAGE_DIRECTORY OUTPUT_DIRECTORY REVIEW_DIRECTORY
"""
from pathlib import Path
import datetime, hashlib, json, os, subprocess, sys, tarfile, time

package, out, review = (Path(x).resolve() for x in sys.argv[1:4])
out.mkdir(parents=True)
(out / "library").mkdir()
sha = lambda p: hashlib.sha256(Path(p).read_bytes()).hexdigest()
files = {str(x.relative_to(package)): sha(x) for x in package.rglob("*") if x.is_file()}
r = {"status": "RUNNING", "started_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
     "package": str(package), "source_sha256": files, "commands": [],
     "model_or_AD_compilations": 0, "fits": 0, "chains": 0}


def save():
    (out / "receipt.json").write_text(json.dumps(r, indent=2) + "\n")


def run(name, args, timeout=300):
    entry = {"name": name, "argv": list(map(str, args))}
    r["commands"].append(entry)
    save()
    start = time.monotonic()
    env = dict(os.environ, R_LIBS_USER=str(out / "library"), R_PROFILE_USER="/dev/null",
               R_ENVIRON_USER="/dev/null")
    with (out / (name + ".log")).open("wb") as log:
        result = subprocess.run(args, cwd=out, stdout=log, stderr=subprocess.STDOUT, env=env,
                                timeout=timeout)
    entry.update(exit_code=result.returncode, seconds=time.monotonic() - start,
                 log_sha256=sha(out / (name + ".log")))
    save()
    result.check_returncode()


try:
    run("source-build", ["R", "CMD", "build", "--no-build-vignettes", "--no-manual", package])
    archive = out / "rkgpeval_0.0.3.tar.gz"
    assert archive.is_file()
    with tarfile.open(archive) as t:
        names = t.getnames()
        assert not any(n.endswith((".o", ".so", ".dll", ".dylib", ".ll")) for n in names)
        kernel = hashlib.sha256(t.extractfile("rkgpeval/src/kernel.c").read()).hexdigest()
        assert kernel == files["src/kernel.c"]
    run("source-install", ["R", "CMD", "INSTALL", "--build", "--strip",
                           "--library=" + str(out / "library"), archive], timeout=900)
    for test in ("evaluator", "trajectories", "combined"):
        run(test, ["Rscript", "--vanilla", package / "tests" / (test + ".R")])
    run("independent-boundary", ["Rscript", "--vanilla", review / "evaluator/review.R", "rkgpeval",
                                 review / "evaluator"])
    run("independent-trajectories", ["Rscript", "--vanilla", review / "trajectories/review.R",
                                     "rkgpeval", review / "evaluator"])
    run("package-check", ["R", "CMD", "check", "--no-manual", "--no-vignettes", archive], timeout=1200)
    check = (out / "rkgpeval.Rcheck/00check.log").read_text()
    r["check_status_lines"] = [x for x in check.splitlines() if x.startswith("Status:")]
    assert r["check_status_lines"] == ["Status: OK"], r["check_status_lines"]
    binaries = list(out.glob("rkgpeval_*_R_*.tar.gz"))
    assert len(binaries) == 1
    r["source_archive"] = {"path": str(archive), "sha256": sha(archive)}
    r["binary_archive"] = {"path": str(binaries[0]), "sha256": sha(binaries[0])}
    r["source_shared_library_sha256"] = sha(out / "library/rkgpeval/libs/rkgpeval.so")
    r["test_logs"] = {n: (out / (n + ".log")).read_text().strip() for n in
                      ("evaluator", "trajectories", "combined", "independent-boundary",
                       "independent-trajectories")}
    r["source_unchanged"] = files == {str(x.relative_to(package)): sha(x)
                                      for x in package.rglob("*") if x.is_file()}
    assert r["source_unchanged"]
    r["status"] = "PASS"
except BaseException as e:
    r.update(status="FAIL", error=repr(e))
    raise
finally:
    r["finished_utc"] = datetime.datetime.now(datetime.timezone.utc).isoformat()
    save()
print(json.dumps({k: v for k, v in r.items() if k != "source_sha256"}, indent=2))
