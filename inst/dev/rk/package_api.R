# These functions are copied into the experimental compiled bridge package.
# The packed representation is specific to the first fixed-Rt/Poisson fixture.

validate_fixed_rt_data <- function(data) {
  if (!is.numeric(data) || !is.null(dim(data)) || length(data) < 12L ||
    any(!is.finite(data))) {
    stop("data must be a finite numeric vector with a complete header")
  }
  sizes <- data[seq_len(7)]
  if (any(sizes != floor(sizes)) || any(sizes < 0) ||
    any(sizes > .Machine$integer.max)) {
    stop("model sizes must be non-negative integers")
  }
  time <- sizes[1]
  observed <- sizes[2]
  seed <- sizes[3]
  generation <- sizes[4]
  observations <- sizes[5]
  if (time < 1 || observed > time || seed < 1 || generation < 2 ||
    sizes[6] < 1 || sizes[7] < 1 ||
    time + seed > .Machine$integer.max ||
    length(data) != 12 + generation + 2 * observations) {
    stop("model sizes do not match the packed data")
  }
  if (any(data[c(8, 10, 11)] <= 0) || data[12] < 0) {
    stop("tolerance and prior scales must be positive; weight non-negative")
  }
  pmf <- data[12 + seq_len(generation)]
  counts <- data[12 + generation + seq_len(observations)]
  times <- data[12 + generation + observations + seq_len(observations)]
  if (pmf[1] != 0 || any(pmf < 0) || sum(pmf) <= 0 ||
    !is.finite(sum(pmf))) {
    stop("generation probabilities must be non-negative with zero mass at zero")
  }
  if (any(counts < 0 | counts > .Machine$integer.max |
    counts != floor(counts)) ||
    any(times < 1 | times > observed | times != floor(times))) {
    stop("case counts and observation times must be valid integers")
  }
  as.double(data)
}

fit_model <- function(data, initial, chains = 4L, iter = 1000L,
                      warmup = 500L, seed = 20261130L, ...) {
  data <- validate_fixed_rt_data(data)
  if (!is.numeric(initial) || !is.null(dim(initial)) ||
    length(initial) != 2L || any(!is.finite(initial))) {
    stop("initial must contain two finite unconstrained parameters")
  }
  if (length(chains) != 1L || !is.numeric(chains) ||
    !is.finite(chains) || chains < 1 || chains != floor(chains)) {
    stop("chains must be a positive integer")
  }
  rstan::sampling(
    stanmodels$stan_bridge,
    data = list(n_parameters = 2L, n_data = length(data), packed_data = data),
    init = rep(list(list(q = as.double(initial))), chains),
    chains = chains, iter = iter, warmup = warmup, seed = seed,
    cores = 1L, ...
  )
}
