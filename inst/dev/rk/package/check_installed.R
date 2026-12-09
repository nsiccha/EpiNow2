# Installed-package checks of the compiled model; no compilation, sampler,
# chain or fit.
#
# 1. The entries stay private.
# 2. At every developer point, each entry returns exactly the accepted
#    library's bits (developer_bits.R), repeats them, and leaves its inputs
#    unchanged.
# 3. At points of real estimate_infections configurations, built by the
#    package's own builders (builder_points.R, attribute_builders.R), the
#    private R interface matches the package's Stan model: Stan minus the
#    density is constant per configuration (spread < 1e-9), the gradient's
#    attribution residual is below 5e-7 absolute and 2e-7 scaled, and the
#    trajectories are within 1e-10 of Stan's (R, infections, reports,
#    obs_reports) or of the R oracle (R_adj, gen_R, r).
# 4. At points of real estimate_secondary configurations, built by the
#    package's own builders (evidence/secondary/make_points.R), the private
#    R interface matches the package's Stan model: Stan minus the density is
#    constant per configuration (spread < 1e-9), the gradient is within 5e-7
#    absolute and 2e-7 scaled of Stan's, and the secondary series within
#    1e-10 of Stan's.
# 5. Malformed input is refused with an R error, after which the same call
#    gives the same result.
#
# The helpers come in as a file, so the check also runs where only its
# inputs are present (RK's check_binary.py).
# Usage:
#   Rscript check_installed.R DEVELOPER_POINTS.R COMPILED_INPUTS.json \
#     DEVELOPER_BITS.json BUILDER_ATTRIBUTED.rds SECONDARY_POINTS.rds...
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) >= 5L)
source(args[[1]])
args <- args[-1]
suppressPackageStartupMessages(library(EpiNow2))
ns <- asNamespace("EpiNow2")
stopifnot(!any(grepl("^\\.rk_", getNamespaceExports("EpiNow2"))))
call_entry <- function(name, inputs) get(paste0(".rk_", name), ns)(inputs)
prepare <- get(".rk_prepare", ns)
log_prob <- get(".rk_log_prob", ns)
trajectories <- get(".rk_trajectories", ns)
bytes <- function(x) serialize(x, NULL, version = 3L)
scaled <- function(x, y) {
  stopifnot(length(x) == length(y), identical(is.nan(x), is.nan(y)))
  defined <- !is.nan(y)
  max(c(0, abs(x[defined] - y[defined]) / (1 + abs(y[defined]))))
}

# 2. Developer points.
groups <- jsonlite::fromJSON(args[[1]], simplifyVector = FALSE)
accepted <- jsonlite::fromJSON(args[[2]], simplifyVector = FALSE)$groups
names(accepted) <- vapply(accepted, `[[`, "", "name")
points <- 0L
for (group in groups) {
  inputs <- developer_inputs(call_entry, group)
  for (k in seq_along(group$points)) {
    point <- group$points[[k]]
    kept <- bytes(inputs)
    result <- c(
      list(point = point$point),
      developer_point(call_entry, inputs, point)
    )
    expected <- accepted[[group$name]]$points[[k]]
    if (!identical(result, expected)) {
      stop("developer point differs: ", group$name, " ", point$point)
    }
    stopifnot(
      identical(developer_point(call_entry, inputs, point), result[-1]),
      identical(bytes(inputs), kept)
    )
    points <- points + 1L
  }
}
cat("DEVELOPER_BIT_IDENTITY_PASS", length(groups), "groups", points, "points\n")

# 3. Builder configurations against the package's Stan model.
builders <- readRDS(args[[3]])
in_stan_order <- function(x, order) {
  out <- numeric(length(x))
  out[order] <- x
  out
}
for (name in names(builders)) {
  group <- builders[[name]]
  prepared <- prepare(group$stan_data, group$data$delay_params_sample)
  kept <- bytes(prepared)
  offsets <- numeric()
  for (point in group$points) {
    result <- log_prob(prepared, point$stan_q, gradient = TRUE)
    stopifnot(identical(log_prob(prepared, point$stan_q), result$value))
    offsets <- c(offsets, point$value - result$value)
    stan_gradient <- in_stan_order(point$gradient, group$order)
    attribution <- in_stan_order(point$growth_attribution, group$order)
    residual <- stan_gradient - result$gradient - attribution
    if (max(c(0, abs(residual))) > 5e-7 ||
      max(c(0, abs(residual) / (1 + abs(stan_gradient)))) > 2e-7) {
      stop("gradient differs from Stan: ", name)
    }
    paths <- trajectories(prepared, point$stan_q)
    for (port in c("R", "infections", "reports", "obs_reports")) {
      if (scaled(paths[[port]], as.numeric(point$trajectories[[port]])) >
        1e-10) {
        stop(port, " differs from Stan: ", name)
      }
    }
    for (port in c("R_adj", "gen_R", "r")) {
      if (scaled(paths[[port]], point$oracle_trajectories[[port]]) > 1e-10) {
        stop(port, " differs from the oracle: ", name)
      }
    }
    stopifnot(
      identical(log_prob(prepared, point$stan_q, gradient = TRUE), result),
      identical(trajectories(prepared, point$stan_q), paths),
      identical(bytes(prepared), kept)
    )
  }
  spread <- diff(range(offsets))
  if (spread > 1e-9) {
    stop("Stan minus the density is not constant: ", name)
  }
  cat(
    "BUILDER_PACKAGE_PASS", name, length(group$points), "points spread",
    format(spread, digits = 3), "\n"
  )
}

# 4. estimate_secondary builder configurations against the package's Stan
# model.
secondary <- do.call(c, lapply(args[-(1:3)], readRDS))
for (name in names(secondary)) {
  group <- secondary[[name]]
  prepared <- prepare(group$stan_data, model = "estimate_secondary")
  kept <- bytes(prepared)
  offsets <- numeric()
  for (point in group$points) {
    result <- log_prob(prepared, point$stan_q, gradient = TRUE)
    stopifnot(identical(log_prob(prepared, point$stan_q), result$value))
    offsets <- c(offsets, point$stan_value - result$value)
    residual <- point$stan_gradient - result$gradient
    if (max(c(0, abs(residual))) > 5e-7 ||
      max(c(0, abs(residual) / (1 + abs(point$stan_gradient)))) > 2e-7) {
      stop("gradient differs from Stan: ", name)
    }
    paths <- trajectories(prepared, point$stan_q)
    if (scaled(paths$secondary, as.numeric(point$stan_secondary)) > 1e-10) {
      stop("secondary differs from Stan: ", name)
    }
    stopifnot(
      identical(log_prob(prepared, point$stan_q, gradient = TRUE), result),
      identical(trajectories(prepared, point$stan_q), paths),
      identical(bytes(prepared), kept)
    )
  }
  spread <- diff(range(offsets))
  if (spread > 1e-9) {
    stop("Stan minus the density is not constant: ", name)
  }
  cat(
    "SECONDARY_PACKAGE_PASS", name, length(group$points), "points spread",
    format(spread, digits = 3), "\n"
  )
}

# 5. Malformed input.
group <- builders$matern32
upars <- group$points[[1]]$stan_q
prepared <- prepare(group$stan_data, group$data$delay_params_sample)
expected <- log_prob(prepared, upars, gradient = TRUE)
refused <- function(expr) {
  caught <- tryCatch(
    {
      force(expr)
      FALSE
    },
    error = function(e) TRUE
  )
  stopifnot(
    caught,
    identical(log_prob(prepared, upars, gradient = TRUE), expected)
  )
}
# An entry ignores an input it does not take, so a case naming one would test
# nothing: the name must be one of the prepared inputs.
with_input <- function(name, value) {
  inputs <- prepared
  stopifnot(name %in% names(inputs$inputs))
  inputs$inputs[name] <- list(value)
  inputs
}
refused(log_prob(prepared, "wrong type"))
refused(log_prob(prepared, upars[-1]))
refused(log_prob(prepared, c(upars, 0)))
refused(log_prob(with_input("observations.poisson_cases", integer()), upars))
refused(log_prob(with_input("gp_basis", numeric()), upars))
refused(log_prob(with_input("week_effect", NA_integer_), upars))
refused(log_prob(with_input("gp_on", 2), upars))
refused(log_prob(with_input("gp_M", 1.5), upars))
refused(prepare(within(group$stan_data, M <- -1)))
refused(prepare(group$stan_data[setdiff(names(group$stan_data), "cases")]))
refused(prepare(within(group$stan_data, prior_dist[1] <- 7L)))
refused(trajectories(prepared, upars[-1]))
refused(trajectories(with_input("gp_basis", numeric()), upars))
refused(prepare(group$stan_data, model = "estimate_secondary"))
refused(prepare(group$stan_data, model = "estimate_truncation"))
secondary_group <- secondary[[1]]
secondary_upars <- secondary_group$points[[1]]$stan_q
secondary_prepared <- prepare(secondary_group$stan_data,
  model = "estimate_secondary"
)
refused(log_prob(secondary_prepared, secondary_upars[-1]))
refused(trajectories(secondary_prepared, secondary_upars, which = "R"))
refused(prepare(
  secondary_group$stan_data[setdiff(names(secondary_group$stan_data), "obs")],
  model = "estimate_secondary"
))
refused(prepare(secondary_group$stan_data, 1, model = "estimate_secondary"))
cat("BOUNDARY_RECOVERY_PASS 19 cases; fits 0 chains 0\n")

# 6. Daily-update carry entries and private R helpers (.rk_coordinate_layout,
# .rk_daily_carry_n_new, .rk_daily_carry).
coord_layout <- get(".rk_coordinate_layout", ns)
daily_n_new <- get(".rk_daily_carry_n_new", ns)
daily_carry <- get(".rk_daily_carry", ns)

# Layout matches every real builder configuration's coordinate count and order.
for (name in names(builders)) {
  g <- builders[[name]]
  p <- prepare(g$stan_data, g$data$delay_params_sample)
  lay <- coord_layout(p)
  stopifnot(
    lay$n == length(p$order),
    sum(lay$blocks) == lay$n,
    length(lay$rk_names) == lay$n,
    length(lay$stan_names) == lay$n
  )
}

# Same-day carry on matern32 (n_new = 0): identity rotation + zero re-centring.
m32_group <- builders$matern32
m32_prep <- prepare(m32_group$stan_data, m32_group$data$delay_params_sample)
m32_u <- m32_group$points[[1]]$stan_q
stopifnot(daily_n_new(m32_prep, m32_prep) == 0L)
m32_same <- daily_carry(m32_prep, m32_prep, m32_u, new_normals = numeric(0))
stopifnot(
  max(abs(m32_same$upars - m32_u)) < 1e-13,
  abs(m32_same$log_new) < 1e-15,
  abs(m32_same$p0 - log_prob(m32_prep, m32_u)) < 1e-13
)

# Adding one day (t -> t + 1, gp_M -> gp_M + 1) preserves log R on source days
# up to the basis-change residual and returns exact p0 = lp_src + log_new.
m32_next_sd <- m32_group$stan_data
m32_next_sd$t <- m32_next_sd$t + 1L
m32_next_sd$M <- m32_next_sd$M + 1L
m32_next_sd$cases <- c(m32_next_sd$cases, tail(m32_next_sd$cases, 1L))
m32_next_sd$case_times <- c(m32_next_sd$case_times, max(m32_next_sd$case_times) + 1L)
m32_next_sd$day_of_week <- c(
  m32_next_sd$day_of_week,
  (tail(m32_next_sd$day_of_week, 1L) %% m32_next_sd$week_effect) + 1L
)
m32_next_sd$accumulate <- c(m32_next_sd$accumulate, 0L)
m32_next_sd$breakpoints <- c(m32_next_sd$breakpoints, tail(m32_next_sd$breakpoints, 1L))
m32_next_sd$shifted_cases <- c(m32_next_sd$shifted_cases, tail(m32_next_sd$shifted_cases, 1L))
m32_next_prep <- prepare(m32_next_sd, m32_group$data$delay_params_sample)
stopifnot(daily_n_new(m32_prep, m32_next_prep) == 1L)
m32_step <- daily_carry(m32_prep, m32_next_prep, m32_u, new_normals = 0.25)
m32_src_R <- trajectories(m32_prep, m32_u, which = "R")$R
m32_dst_R <- trajectories(m32_next_prep, m32_step$upars, which = "R")$R
nc <- m32_prep$inputs$n_centre
mean_log_diff <- abs(mean(log(m32_src_R[seq_len(nc)]) - log(m32_dst_R[seq_len(nc)])))
stopifnot(
  length(m32_step$upars) == length(m32_next_prep$order),
  mean_log_diff < 1e-12,
  abs(m32_step$p0 - (log_prob(m32_prep, m32_u) + m32_step$log_new)) < 1e-13
)

# Disabled GP carry (fixed_rt: gp_on = FALSE, gp_L = 0) works cleanly.
fixed_group <- builders$fixed_rt
fixed_prep <- prepare(fixed_group$stan_data, fixed_group$data$delay_params_sample)
fixed_u <- fixed_group$points[[1]]$stan_q
fixed_same <- daily_carry(fixed_prep, fixed_prep, fixed_u, new_normals = numeric(0))
stopifnot(max(abs(fixed_same$upars - fixed_u)) < 1e-13)

# Periodic GP carry and wrong new_normals length are refused cleanly.
per_group <- builders$periodic
per_prep <- prepare(per_group$stan_data, per_group$data$delay_params_sample)
per_u <- per_group$points[[1]]$stan_q
refused(daily_carry(per_prep, per_prep, per_u, new_normals = numeric(0)))
refused(daily_carry(m32_prep, m32_next_prep, m32_u, new_normals = c(0.1, 0.2)))
refused(coord_layout(secondary_prepared))
cat("DAILY_CARRY_PACKAGE_PASS mean_log_R_diff", format(mean_log_diff, digits = 3), "\n")
