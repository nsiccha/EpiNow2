#!/usr/bin/env bash
# Continue from an accepted source/binary build without compiling it again.
set -euo pipefail
task_input=$(realpath "${1:?input archive}")
task_out=$(realpath -m "${2:?new output directory}")
task_env=$(realpath "${3:?prepared Julia environment}")
task_inventory=$(realpath "${4:?tool inventory}")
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
python3 inst/dev/rk/package/regenerate.py \
  39277c1cbcdd7c564b1320f6c514a359fa465394 "$task_out/regeneration" \
  --env "$task_env" --tool-inventory "$task_inventory" \
  --enzyme "$task_enzyme" \
  --enzyme-sha256 685919a433e59e061f48dccaa09cee2640ecfda31f72fbc5ecac105d970f6b82 \
  --cbe "$task_cbe" \
  --cbe-sha256 7066cb086e6ee67030c8f45a9f3f7a51de40dfb7dd33d8beabb6bfc720cf4b92 \
  --verify-against inst/rk/provenance.json \
  > "$task_out/regeneration.log" 2>&1
exit "$task_check_status"
