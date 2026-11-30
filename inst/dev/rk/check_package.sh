#!/usr/bin/env bash
# Run from the repository root, with ordinary R package dependencies installed.
# On Linux, use bwrap --bind / / --dev /dev --unshare-net -- bash SCRIPT OUTDIR.
set -euo pipefail
rk_repo=$(pwd)
rk_output=${1:?Supply a new output directory}
rk_density=${2:-rk}
test ! -e "$rk_output"
mkdir -p "$rk_output"
rk_output=$(realpath "$rk_output")
Rscript inst/dev/rk/check_api.R
case "$rk_density" in
  rk)
    rk_version=0.0.2
    rk_sources=(inst/dev/rk/generated/density/epinow2_rk.c \
      inst/dev/rk/generated/density/epinow2_rk_adapter.c \
      inst/dev/rk/generated/density/model_api.h)
    ;;
  manual)
    rk_version=0.0.1
    rk_sources=(inst/dev/rk/manual/epinow2_raw.c \
      inst/dev/rk/manual/epinow2_adapter.c)
    ;;
  *) echo "Density source must be rk or manual" >&2; exit 1 ;;
esac
if test -d inst/dev/rk/generated; then
  rk_sources+=(inst/dev/rk/generated/epinow2_R.cpp \
    inst/dev/rk/generated/epinow2_infections.cpp \
    inst/dev/rk/generated/epinow2_reports.cpp)
fi
Rscript inst/dev/rk/assemble_stan_package.R "$rk_output/epinow2rkbridge" \
  "${rk_sources[@]}"
cd "$rk_output"
mkdir source-library binary-library
R CMD build --no-build-vignettes --no-manual epinow2rkbridge
R CMD INSTALL --build --library=source-library \
  "epinow2rkbridge_${rk_version}.tar.gz"
R CMD check --no-manual --no-build-vignettes \
  "epinow2rkbridge_${rk_version}.tar.gz"

# The archive installed below already contains the model and sampler code.
cat > compiler-disabled.Makevars <<'EOF'
CC=/bin/false
CC17=/bin/false
CC23=/bin/false
CXX=/bin/false
CXX17=/bin/false
CXX20=/bin/false
CXX23=/bin/false
FC=/bin/false
F77=/bin/false
EOF
export R_MAKEVARS_USER="$rk_output/compiler-disabled.Makevars"
export CC=/bin/false CXX=/bin/false
rk_binary=(epinow2rkbridge_"${rk_version}"_R_*.tar.gz)
test "${#rk_binary[@]}" -eq 1
R CMD INSTALL --library=binary-library "${rk_binary[0]}"
Rscript "$rk_repo/inst/dev/rk/verify_package.R" binary-library \
  "$rk_repo/inst/dev/rk/runtime_fixture.R" binary-runtime.json \
  "$rk_repo/inst/dev/rk/manual/primary_fixed_rt_reference.R"
