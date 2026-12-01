#!/bin/sh
set -eu
R CMD INSTALL --library=/tmp/work/library /tmp/work/rkgpeval_0.0.5_R_x86_64-pc-linux-gnu.tar.gz > /tmp/work/binary-install.log 2>&1
Rscript --vanilla /tmp/work/evaluator.R > /tmp/work/fixtures.log 2>&1
Rscript --vanilla /tmp/work/trajectories.R > /tmp/work/trajectories.log 2>&1
Rscript --vanilla /tmp/work/combined.R > /tmp/work/combined.log 2>&1
Rscript --vanilla /tmp/work/observation.R > /tmp/work/observation.log 2>&1
Rscript --vanilla /tmp/work/review/review.R rkgpeval /tmp/work/review > /tmp/work/independent-boundary.log 2>&1
Rscript --vanilla /tmp/work/review/trajectory-review.R rkgpeval /tmp/work/review > /tmp/work/independent-trajectories.log 2>&1
Rscript --vanilla -e 'library(rkgpeval); stopifnot(setequal(getNamespaceExports("rkgpeval"), c("gp_evaluate", "gp_basis", "gp_trajectories"))); stopifnot(!any(c("Rcpp", "rstan", "StanHeaders", "cmdstanr") %in% loadedNamespaces())); cat("PASS evaluator exports and runtime namespaces\n")' > /tmp/work/runtime-scope.log 2>&1
