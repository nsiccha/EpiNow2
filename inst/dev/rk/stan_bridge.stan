functions {
  real rk_density(vector q, data vector packed_data);
}
data {
  int<lower = 1> n_parameters;
  int<lower = 0> n_data;
  vector[n_data] packed_data;
}
parameters {
  vector[n_parameters] q;
}
model {
  // The external density already includes its parameter transformations.
  target += rk_density(q, packed_data);
}
