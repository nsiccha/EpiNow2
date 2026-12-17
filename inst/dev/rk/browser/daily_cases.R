# Record the installed package's daily-carry entries on a few small cases, for
# test_daily_wasm.mjs to compare the WebAssembly build of the same entries with.
# The cases cover a basis of constant width and a widening one, no added
# coordinate but a coefficient, the walk's first step with its scale, and every
# kind of bounds of the initial Rt prior; R on both days is made up.
# Usage: Rscript daily_cases.R results/daily_cases.json
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 1L)
entry <- function(name) {
  getFromNamespace(paste0(".rk_epinow2_", name), "EpiNow2")
}
day <- function(dim, L, steps, bounds = c(0, Inf)) {
  list(
    week_effect = 7L, delay_params_free_length = 1L,
    delay_params_pos_length = 2L, delay_params_flat_length = 0L,
    delay_params_bvn_z_length = 0L, delay_np_est_raw_length = 2L,
    params_length = 4L, n_rt = 1L, n_bp_sd = as.integer(steps > 0),
    bp_n = as.integer(steps), gp_on = TRUE, gp_type = 2L,
    gp_M = as.integer(dim), gp_dim = as.integer(dim), gp_L = L,
    n_centre = as.integer(dim - 7), bp_prior_sd = 0.1,
    rt_prior_lower = bounds[1], rt_prior_upper = bounds[2]
  )
}
make_case <- function(src, dst) {
  lengths <- lapply(list(src, dst), function(d) {
    entry("coordinate_layout")(d[c(
      "week_effect", "delay_params_free_length", "delay_params_pos_length",
      "delay_params_flat_length", "delay_params_bvn_z_length",
      "delay_np_est_raw_length", "params_length", "n_rt", "n_bp_sd", "bp_n",
      "gp_on", "gp_type", "gp_M"
    )])
  })
  unconstrained <- rnorm(sum(lengths[[1]]), sd = 0.5)
  new_normals <- rnorm(sum(lengths[[2]]) - sum(lengths[[1]]))
  rotated <- entry("daily_carry_rotation")(list(
    unconstrained = unconstrained, new_normals = new_normals,
    src_layout = lengths[[1]], dst_layout = lengths[[2]],
    gp_on = src$gp_on, gp_type = src$gp_type, bp_prior_sd = src$bp_prior_sd,
    max_terms = 400L, src_gp_dim = src$gp_dim, src_gp_L = src$gp_L,
    dst_gp_dim = dst$gp_dim, dst_gp_L = dst$gp_L
  ))
  src_R <- exp(rnorm(src$n_centre, sd = 0.1))
  dst_R <- exp(rnorm(dst$n_centre, sd = 0.1))
  recentred <- entry("daily_carry_recentre")(list(
    carried = rotated$carried, src_R = src_R, dst_R = dst_R,
    src_n_centre = src$n_centre, dst_layout = lengths[[2]],
    rt_prior_lower = src$rt_prior_lower, rt_prior_upper = src$rt_prior_upper
  ))
  stopifnot(all(is.finite(unlist(c(rotated, recentred)))))
  scalars <- function(d) lapply(d, jsonlite::unbox)
  list(
    src = scalars(src), dst = scalars(dst), src_layout = lengths[[1]],
    dst_layout = lengths[[2]], unconstrained = unconstrained,
    new_normals = new_normals, src_R = src_R, dst_R = dst_R,
    carried = rotated$carried, log_new = jsonlite::unbox(rotated$log_new),
    recentred = recentred$recentred,
    log_jacobian = jsonlite::unbox(recentred$log_jacobian)
  )
}
set.seed(20261214)
cases <- list(
  constant_width = make_case(day(29, 9, 3), day(30, 9 * 28 / 29, 3)),
  widening = make_case(day(40, 1.5, 4), day(41, 1.5, 4)),
  first_step = make_case(day(14, 1.5, 0), day(15, 1.5, 1)),
  next_step = make_case(day(21, 1.5, 2), day(22, 1.5, 3)),
  lower = make_case(day(20, 1.5, 1, c(0.2, Inf)), day(21, 1.5, 1, c(0.2, Inf))),
  both = make_case(day(20, 1.5, 1, c(0.2, 8)), day(21, 1.5, 1, c(0.2, 8))),
  upper = make_case(day(20, 1.5, 1, c(-Inf, 8)), day(21, 1.5, 1, c(-Inf, 8)))
)
# JSON has no infinity: quoted, as test_daily_wasm.mjs reads them.
writeLines(jsonlite::toJSON(cases, digits = I(17), na = "string"), args[[1]])
cat("DAILY_CASES", length(cases), "\n")
