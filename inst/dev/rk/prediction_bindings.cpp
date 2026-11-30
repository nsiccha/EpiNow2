#include <Rcpp.h>
#include <cmath>
#include <cstdint>
#include <vector>

// The generated functions share the runtime-sized model input interface.
using OutputKernel = int64_t(
  const double*, int64_t, const int64_t*, int64_t,
  const int64_t*, int64_t, const double*, int64_t,
  int64_t, int64_t, double, double, double, int64_t, double, int64_t,
  double, double*, int64_t);
extern "C" {
OutputKernel epinow2_R;
OutputKernel epinow2_infections;
OutputKernel epinow2_reports;
}

// [[Rcpp::export]]
Rcpp::List rk_predict_draws(Rcpp::NumericMatrix draws,
                           Rcpp::NumericVector packed_data) {
  // Keep one validation contract, including for direct registered calls.
  Rcpp::Environment ns = Rcpp::Environment::namespace_env("epinow2rkbridge");
  Rcpp::Function validate = ns["validate_fixed_rt_data"];
  Rcpp::NumericVector data = validate(packed_data);
  if (draws.ncol() != 2 || draws.nrow() < 1) {
    Rcpp::stop("draws must be a non-empty matrix with two columns");
  }
  for (double value : draws) {
    if (!std::isfinite(value)) Rcpp::stop("draws must be finite");
  }
  const int64_t n_time = data[0], n_seed = data[2];
  const int64_t n_generation = data[3], n_cases = data[4];
  const double* pmf = data.begin() + 12;
  std::vector<int64_t> cases(n_cases), times(n_cases);
  for (int64_t i = 0; i < n_cases; ++i) {
    cases[i] = data[12 + n_generation + i];
    times[i] = data[12 + n_generation + n_cases + i];
  }
  const auto evaluate = [&](OutputKernel* kernel, int64_t length) {
    Rcpp::NumericMatrix result(draws.nrow(), length);
    std::vector<double> output(length);
    for (int row = 0; row < draws.nrow(); ++row) {
      const double q[] = {draws(row, 0), draws(row, 1)};
      const int64_t written = kernel(
        q, 2, cases.data(), n_cases, times.data(), n_cases,
        pmf, n_generation, n_time, n_seed, data[8], data[9], data[10],
        data[5], data[7], data[6], data[11], output.data(), length);
      if (written != length) Rcpp::stop("Unexpected RK output length");
      for (int64_t column = 0; column < length; ++column) {
        if (!std::isfinite(output[column])) {
          Rcpp::stop("The RK prediction kernel returned non-finite output");
        }
        result(row, column) = output[column];
      }
    }
    return result;
  };
  return Rcpp::List::create(
    Rcpp::Named("R") = evaluate(epinow2_R, n_time),
    Rcpp::Named("infections") = evaluate(epinow2_infections, n_seed + n_time),
    Rcpp::Named("reports") = evaluate(epinow2_reports, n_time));
}
