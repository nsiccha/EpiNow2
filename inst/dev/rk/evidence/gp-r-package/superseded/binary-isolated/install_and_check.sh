#!/bin/sh
set -eu
R CMD INSTALL --library=/work/library /work/rkgpeval_0.0.1_R_x86_64-pc-linux-gnu.tar.gz > /work/binary-install.log 2>&1
Rscript --vanilla /work/evaluator.R > /work/fixtures.log 2>&1
Rscript --vanilla /work/review/review.R rkgpeval /work/review > /work/independent-boundary.log 2>&1
Rscript --vanilla -e 'library(rkgpeval); stopifnot(setequal(getNamespaceExports("rkgpeval"), c("gp_evaluate", "gp_basis"))); stopifnot(!any(c("Rcpp", "rstan", "StanHeaders", "cmdstanr") %in% loadedNamespaces())); cat("PASS evaluator exports and runtime namespaces\n")' > /work/runtime-scope.log 2>&1
