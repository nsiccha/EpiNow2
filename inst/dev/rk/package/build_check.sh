#!/usr/bin/env bash
# Whole-package validation on Linux; never runs fitting examples or chains.
set -euo pipefail
task_root=$PWD
task_out=$(realpath -m "${1:?new output directory}")
task_developer=$(realpath "${2:?accepted developer points JSON}")
test ! -e "$task_out"
mkdir -p "$task_out/library" "$task_out/check"
test -s src/rk_kernel.c
test -s inst/rk/provenance.json
export NOT_CRAN=false EPINOW2_SKIP_INTEGRATION=true
export R_PROFILE_USER=/dev/null R_ENVIRON_USER=/dev/null
export R_MAKEVARS_USER=/dev/null R_MAKEVARS_SITE=/dev/null
export MAKEFLAGS=-j1
export _R_CHECK_DONTTEST_EXAMPLES_=false
Rscript --vanilla -e 'writeLines(capture.output(sessionInfo()))' \
  > "$task_out/session-info.txt"
R CMD config --all > "$task_out/r-config.txt"
cd "$task_out"
R CMD build --no-build-vignettes --no-manual "$task_root" \
  > build.log 2>&1
task_source=$(realpath EpiNow2_*.tar.gz)
/usr/bin/time -v -o install.time R CMD INSTALL --build --strip \
  --library="$task_out/library" "$task_source" > install.log 2>&1
export R_LIBS_USER="$task_out/library:${R_LIBS_USER:-$HOME/R/x86_64-pc-linux-gnu-library/4.5}"
Rscript --vanilla "$task_root/inst/dev/rk/package/builder_points.R" \
  "$task_out/builder-points.rds" > builders.log 2>&1
(
  cd "$task_root"
  Rscript --vanilla inst/dev/rk/package/attribute_builders.R \
    "$task_out/builder-points.rds" "$task_out/builder-attributed.rds"
) > attribution.log 2>&1
Rscript --vanilla "$task_root/inst/dev/rk/package/check_installed.R" \
  "$task_developer" "$task_out/builder-attributed.rds" \
  > installed-checks.log 2>&1
# Complete the targeted numerical checks before the broader package check.
set +e
/usr/bin/time -v -o check.time R CMD check --as-cran --no-manual \
  --no-vignettes --no-build-vignettes --output="$task_out/check" \
  "$task_source" > check.log 2>&1
task_check_status=$?
set -e
printf '%s\n' "$task_check_status" > check.exit
python3 "$task_root/inst/dev/rk/package/measure_compile.py" \
  "$task_source" "$task_out"
exit "$task_check_status"
