#ifndef EPINOW2_RK_STAN_BRIDGE_HPP
#define EPINOW2_RK_STAN_BRIDGE_HPP

#include <stan/math.hpp>
#include <cstdint>
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <vector>

// Maintainer experiment: these functions must come from Enzyme output.
extern "C" {
double smoke_log_density(const double*, int64_t, const double*, int64_t);
void smoke_log_density_gradient(const double*, int64_t, const double*,
                                int64_t, double*);
}

template <typename TTheta, typename TData,
          stan::require_eigen_col_vector_t<TTheta>* = nullptr,
          stan::require_eigen_col_vector_t<TData>* = nullptr>
inline stan::return_type_t<TTheta> rk_density(
    const TTheta& q, const TData& data, std::ostream* /* pstream */) {
  static_assert(std::is_same<stan::value_type_t<TData>, double>::value,
                "The packed model data must be constant.");
  const Eigen::VectorXd values = stan::math::value_of(q);
  const Eigen::VectorXd inputs = data;
  const double value = smoke_log_density(
    values.data(), values.size(), inputs.data(), inputs.size());
  if (!std::isfinite(value)) {
    throw std::domain_error(
      "The compiled model returned a non-finite density.");
  }
  if constexpr (stan::is_var<stan::value_type_t<TTheta>>::value) {
    // Enzyme may accumulate into the caller-owned gradient buffer.
    std::vector<double> gradient(values.size(), 0.0);
    smoke_log_density_gradient(values.data(), values.size(), inputs.data(),
                               inputs.size(), gradient.data());
    std::vector<stan::math::var> parameters(values.size());
    for (Eigen::Index i = 0; i < values.size(); ++i) {
      if (!std::isfinite(gradient[i])) {
        throw std::domain_error(
          "The compiled model returned a non-finite gradient.");
      }
      parameters[i] = q[i];
    }
    // Record the supplied derivative without differentiating the model in Stan.
    return stan::math::precomputed_gradients(value, parameters, gradient);
  } else {
    return value;
  }
}

#endif
