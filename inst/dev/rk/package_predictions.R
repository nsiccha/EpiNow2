# Experimental posterior transforms from the installed RK primal kernels.
predict_model <- function(fit, data) {
  if (!inherits(fit, "stanfit")) {
    stop("fit must be a stanfit from the experimental model")
  }
  draws <- rstan::extract(fit, pars = "q", permuted = TRUE)$q
  c(list(q = draws), rk_predict_draws(draws, data))
}
