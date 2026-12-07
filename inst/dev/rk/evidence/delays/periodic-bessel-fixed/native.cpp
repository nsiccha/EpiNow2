// Full-model point evaluation, using the existing benchmark's Stan call.
#include "stan_model.hpp"
#include <stan/io/json/json_data.hpp>
#include <stan/model/log_prob_grad.hpp>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

int main(int argc, char **argv) {
  if (argc != 2) return 64;
  std::ifstream input(argv[1]);
  stan::json::json_data context(input);
  stan_model model(context, 20261130, &std::cerr);
  std::vector<double> parameters(model.num_params_r()), gradient;
  std::vector<int> integers;
  std::cout << std::setprecision(17);
  while (std::cin >> parameters[0]) {
    for (size_t j = 1; j < parameters.size(); ++j) {
      if (!(std::cin >> parameters[j])) return 65;
    }
    const double value = stan::model::log_prob_grad<true, true>(
        model, parameters, integers, gradient, nullptr);
    std::cout << value;
    for (double item : gradient) std::cout << ' ' << item;
    std::cout << '\n';
  }
  return 0;
}
