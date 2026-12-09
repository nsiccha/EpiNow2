#!/usr/bin/env bash
# Whole-package validation on Linux; never runs fitting examples or chains.
# Builds and installs the package with its vendored compiled model, captures
# real estimate_infections and estimate_secondary configurations and runs
# check_installed.R, then
# installs the binary again with compilers, Enzyme, llvm-cbe and the network
# blocked (RK's check_binary.py) and repeats the check there, runs R CMD check
# as CRAN runs it, and measures the generated C's compilation.
# Usage, from the worktree root:
#   build_check.sh OUTPUT_DIR COMPILED_INPUTS.json DEVELOPER_BITS.json \
#     RK_CHECKOUT LLVMEnzyme-21.so llvm-cbe
set -euo pipefail
task_root=$PWD
task_out=$(realpath -m "${1:?new output directory}")
task_inputs=$(realpath "${2:?compiled inputs JSON}")
task_bits=$(realpath "${3:?developer bits JSON}")
task_rk=$(realpath "${4:?ReactiveKernels checkout}")
task_enzyme=$(realpath "${5:?LLVMEnzyme-21.so}")
task_cbe=$(realpath "${6:?llvm-cbe}")
test ! -e "$task_out"
mkdir -p "$task_out/library" "$task_out/check"
test -s src/rk_kernel.c
test -s inst/rk/provenance.json
export NOT_CRAN=false EPINOW2_SKIP_INTEGRATION=true
export R_PROFILE_USER=/dev/null R_ENVIRON_USER=/dev/null
export R_MAKEVARS_USER=/dev/null R_MAKEVARS_SITE=/dev/null
export MAKEFLAGS=-j1
export _R_CHECK_DONTTEST_EXAMPLES_=false
task_libraries=$task_out/check-library:${R_LIBS_USER:-$HOME/R/x86_64-pc-linux-gnu-library/4.5}
export R_LIBS_USER="$task_out/library:$task_libraries"
Rscript --vanilla inst/dev/rk/package/check_dependencies.R \
  "$task_out/check-library" "$task_out/check-dependencies.json" \
  > "$task_out/dependencies.log" 2>&1
Rscript --vanilla -e 'writeLines(capture.output(sessionInfo()))' \
  > "$task_out/session-info.txt"
R CMD config --all > "$task_out/r-config.txt"
# The earlier interface's mapping onto the R oracle's data layout, which
# attribute_builders.R reads; the package itself does not use it.
git show 194243bc^:R/rk.R > "$task_out/earlier-mapping.R"
cd "$task_out"
R CMD build --no-build-vignettes --no-manual "$task_root" \
  > build.log 2>&1
task_source=$(realpath EpiNow2_*.tar.gz)
/usr/bin/time -v -o install.time R CMD INSTALL --build --strip \
  --library="$task_out/library" "$task_source" > install.log 2>&1
Rscript --vanilla "$task_root/inst/dev/rk/package/builder_points.R" \
  "$task_out/builder-points.rds" "$task_out/earlier-mapping.R" \
  > builders.log 2>&1
(
  cd "$task_root"
  Rscript --vanilla inst/dev/rk/package/attribute_builders.R \
    "$task_out/builder-points.rds" "$task_out/builder-attributed.rds"
) > attribution.log 2>&1
(
  cd "$task_root"
  for stage in 1 2; do
    Rscript --vanilla inst/dev/rk/evidence/secondary/make_points.R \
      "$task_out/secondary-stage$stage.rds" "$stage"
  done
) > secondary-points.log 2>&1
task_secondary=("$task_out/secondary-stage1.rds" "$task_out/secondary-stage2.rds")
task_check=$task_root/inst/dev/rk/package/check_installed.R
task_helpers=$task_root/inst/dev/rk/package/developer_points.R
Rscript --vanilla "$task_check" "$task_helpers" "$task_inputs" "$task_bits" \
  "$task_out/builder-attributed.rds" "${task_secondary[@]}" \
  > installed-checks.log 2>&1
task_binary=$(realpath EpiNow2_*_R_*.tar.gz)
R_LIBS_USER=$task_libraries python3 \
  "$task_rk/benchmark/cpp_export/check_binary.py" "$task_binary" \
  "$task_out/library/EpiNow2" "$task_out/isolation" --package EpiNow2 \
  --check "$task_check" --input "$task_helpers" --input "$task_inputs" \
  --input "$task_bits" --input "$task_out/builder-attributed.rds" \
  --input "${task_secondary[0]}" --input "${task_secondary[1]}" \
  --block "$task_enzyme" --block "$task_cbe" > isolation.log 2>&1
# Complete the targeted numerical checks before the broader package check.
set +e
/usr/bin/time -v -o check.time R CMD check --as-cran --no-manual \
  --no-vignettes --no-build-vignettes --library="$task_out/library" \
  --install="check:$task_out/install.log" --output="$task_out/check" \
  "$task_source" > check.log 2>&1
task_check_status=$?
set -e
printf '%s\n' "$task_check_status" > check.exit
python3 "$task_root/inst/dev/rk/package/measure_compile.py" \
  "$task_source" "$task_out"
exit "$task_check_status"
