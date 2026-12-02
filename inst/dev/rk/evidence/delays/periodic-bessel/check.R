# Attribute the shortest-scale density discrepancy to Stan's Bessel values.
# This replaces the oracle's scalar function only inside this diagnostic.
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 3L)
source("inst/dev/rk/evidence/delays/reference.R")
dyn.load(args[[1]])
stan_log_bessel <- function(nu, x) {
  .C("stan_log_bessel", as.double(nu), as.double(x), out = double(1))$out
}
stan_bessel <- function(x, nu, expon.scaled) {
  stopifnot(expon.scaled)
  exp(vapply(nu, stan_log_bessel, 0, x = x) - x)
}
isolated <- primary_rt_delay_reference
cut <- new.env(parent = environment(isolated))
cut$besselI <- stan_bessel
environment(isolated) <- cut
reference <- jsonlite::read_json(args[[2]], simplifyVector = FALSE)
groups <- Filter(function(g) !is.null(g$stan_value_exception),
  reference$groups)
records <- lapply(groups, function(g) {
  d <- lapply(g$data, function(x) unlist(x, use.names = FALSE))
  d$rho_upper <- as.numeric(d$rho_upper)
  points <- lapply(g$points, function(p) {
    q <- unlist(p$q)
    oracle <- delay_reference(q, d)
    attributed <- delay_reference(q, d, base = isolated)$log_density
    rho <- 2 * oracle$gp_rho / max(length(oracle$gp_x) - 1, 1)
    x <- 1 / rho^2
    list(point = p$point, x = x,
      r_scaled = besselI(x, seq_len(d$gp_M), expon.scaled = TRUE),
      stan_log = vapply(seq_len(d$gp_M), stan_log_bessel, 0, x = x),
      density_difference = attributed - oracle$log_density,
      stan_minus_attributed = p$stan_value - attributed)
  })
  offsets <- vapply(points, `[[`, 0, "stan_minus_attributed")
  spread <- max(abs(offsets - offsets[1]))
  stopifnot(spread < 1e-9)
  list(name = g$name, attributed_density_spread = spread, points = points)
})
jsonlite::write_json(records, args[[3]], auto_unbox = TRUE, pretty = TRUE,
  digits = 17)
cat("Attributed", length(records), "configuration(s) to Stan Bessel values\n")
