#!/usr/bin/env bash
# Continue from an accepted source/binary build without compiling it again.
set -euo pipefail
task_input=$(realpath "${1:?input archive}")
task_out=$(realpath -m "${2:?new output directory}")
test ! -e "$task_out"
mkdir -p "$task_out/input" "$task_out/library" "$task_out/check"
tar -xf "$task_input" -C "$task_out/input"
task_source=$(realpath "$task_out"/input/EpiNow2_*.tar.gz)
task_enzyme=$task_out/input/tools/LLVMEnzyme-21.so
task_cbe=$task_out/input/tools/llvm-cbe
test -x "$task_enzyme"
test -x "$task_cbe"
export NOT_CRAN=false EPINOW2_SKIP_INTEGRATION=true
export _R_CHECK_DONTTEST_EXAMPLES_=false
export R_PROFILE_USER=/dev/null R_ENVIRON_USER=/dev/null
export R_MAKEVARS_USER=/dev/null R_MAKEVARS_SITE=/dev/null
export MAKEFLAGS=-j1
export R_LIBS_USER="$task_out/library:$task_out/check-library:${R_LIBS_USER:-$HOME/R/x86_64-pc-linux-gnu-library/4.5}"
Rscript --vanilla inst/dev/rk/package/check_dependencies.R \
  "$task_out/check-library" "$task_out/check-dependencies.json" \
  > "$task_out/dependencies.log" 2>&1
R CMD INSTALL --library="$task_out/library" \
  "$task_out/input/binary.tar.gz" > "$task_out/binary-install.log" 2>&1
python3 inst/dev/rk/package/check_binary.py \
  "$task_out/input/binary.tar.gz" "$task_out/library/EpiNow2" \
  "$task_out/input/developer-points.json" \
  "$task_out/input/builder-attributed.rds" "$task_out/isolation" \
  --block "$task_enzyme" --block "$task_cbe" \
  > "$task_out/isolation-driver.log" 2>&1
set +e
R CMD check --as-cran --no-manual --no-vignettes --no-build-vignettes \
  --library="$task_out/library" \
  --install="check:$task_out/input/install.log" \
  --output="$task_out/check" "$task_source" \
  > "$task_out/check.log" 2>&1
task_check_status=$?
set -e
printf '%s\n' "$task_check_status" > "$task_out/check.exit"
exit "$task_check_status"
