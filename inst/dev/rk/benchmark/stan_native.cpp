// [[Rcpp::depends(RcppEigen, BH, StanHeaders, rstan, RcppParallel)]]
// [[Rcpp::plugins(cpp17)]]
#include <RcppEigen.h>
#include <rstan/io/rlist_ref_var_context.hpp>
#define USING_R
#include "stan_model.hpp"
#include <stan/model/log_prob_grad.hpp>

// [[Rcpp::export]]
SEXP native_stan_open(Rcpp::List data) {
  rstan::io::rlist_ref_var_context context(data);
  Rcpp::XPtr<stan_model> model(new stan_model(context,20261130,&std::cout),true);
  return model;
}

// [[Rcpp::export]]
Rcpp::NumericVector native_stan_gradient(SEXP pointer,Rcpp::NumericVector q) {
  Rcpp::XPtr<stan_model> model(pointer);
  std::vector<double> parameters(q.begin(),q.end()),gradient;
  std::vector<int> integers;
  const double lp=stan::model::log_prob_grad<true,true>(*model,parameters,integers,gradient,nullptr);
  Rcpp::NumericVector out=Rcpp::wrap(gradient);out.attr("log_prob")=lp;return out;
}

// [[Rcpp::export]]
double native_stan_batch(SEXP pointer,Rcpp::NumericMatrix points,int iterations) {
  Rcpp::XPtr<stan_model> model(pointer);
  std::vector<double> parameters(points.nrow()),gradient;
  std::vector<int> integers;
  double checksum=0;
  for(int i=0;i<iterations;i++) {
    for(int j=0;j<points.nrow();j++)parameters[j]=points(j,i%points.ncol());
    stan::model::log_prob_grad<true,true>(*model,parameters,integers,gradient,nullptr);
    checksum+=gradient[i%points.nrow()];
  }
  return checksum;
}
