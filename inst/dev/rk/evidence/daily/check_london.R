# The daily update on London, through the installed package alone: one compiled
# library serves every day, whose models differ only in their data.
#
# 1. Each day's density and gradient against Stan's (london_points.R, converted
#    by package/program_points.R): Stan minus the density is one constant per
#    day, spread below 1e-9 + 1e-12 |value|, and the gradient is within 2e-7
#    of Stan's relative to 1 + |gradient|.
# 2. The density with the newest count left out (dropped from `cases` and
#    `case_times`) is the full density minus that count's log likelihood,
#    within 1e-9.
# 3. The carry of each day's model to the next day's: the rotation against the
#    dense matrix exponential within 1e-12, the map's log |det| by central
#    differences within 1e-6 of the log Jacobian it returns, and the mean of
#    log R over the source's days kept within 1e-12. A day with posterior
#    draws is checked at its draws, the others at Stan's points.
# 4. Where DRAWS_DIR holds posterior draws of day t: the share of them still
#    worth counting after the carry to day t + 1 with plain Pareto-smoothed
#    weights, 1 / (N sum of squared normalised weights), with every Pareto k
#    below 0.7.
#
# DRAWS_DIR holds draws in Stan's coordinates as convert_draws.py writes them.
# package/stan_coordinates.R converts them to the program's, with R0 from
# Stan's R at each draw, which the program's R must then match within 1e-8.
# Usage: Rscript check_london.R LONDON_PROGRAM.rds DRAWS_DIR OUTPUT.json [LIMIT]
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 3:4)
suppressPackageStartupMessages(library(EpiNow2))
here <- dirname(sub("^--file=", "", grep("^--file=", commandArgs(FALSE),
  value = TRUE
)[1]))
source(file.path(here, "..", "..", "package", "stan_coordinates.R"))
models <- getFromNamespace("stanmodels", "EpiNow2")
groups <- readRDS(args[[1]])
draws_dir <- args[[2]]
limit <- if (length(args) == 4) as.integer(args[[4]]) else Inf
rk <- function(name) getFromNamespace(paste0(".rk_", name), "EpiNow2")
prepare <- rk("prepare")
log_prob <- rk("log_prob")
trajectories <- rk("trajectories")
layout <- rk("coordinate_layout")
carry <- rk("daily_carry")
n_new <- rk("daily_carry_n_new")

prepared <- lapply(groups, function(g) prepare(g$stan_data))
log_R <- function(day, u, days) log(trajectories(day, u, "R")$R[days])

# 1 and 2. Every day against Stan, and without its newest count.
check_day <- function(group, day) {
  s <- group$stan_data
  blocks <- layout(day)$blocks
  compared <- vapply(group$points, function(p) {
    rk <- log_prob(day, p$unconstrained, gradient = TRUE)
    gap <- abs(p$program_gradient - rk$gradient)
    c(
      offset = p$program_value - rk$value, magnitude = abs(p$program_value),
      gradient = max(gap / (1 + abs(p$program_gradient)))
    )
  }, c(offset = 0, magnitude = 0, gradient = 0))
  newest <- length(s$cases)
  without <- s
  without$cases <- s$cases[-newest]
  without$case_times <- s$case_times[-newest]
  without$lt <- s$lt - 1L
  without <- prepare(without)
  left_out <- vapply(group$points, function(p) {
    u <- p$unconstrained
    dispersion <- u[sum(blocks[1:6]) + day$inputs$param_id_dispersion]
    expected <- trajectories(day, u, "obs_reports")$obs_reports
    score <- day$inputs$obs_weight * dnbinom(s$cases[newest],
      mu = expected[s$case_times[newest]], size = exp(-2 * dispersion),
      log = TRUE
    )
    log_prob(day, u) - log_prob(without, u) - score
  }, 0)
  list(
    t = group$t, coordinates = sum(blocks), M = blocks[["gp_noise"]],
    bp_n = blocks[["bp_raw"]], spread = diff(range(compared["offset", ])),
    magnitude = max(compared["magnitude", ]),
    gradient = max(compared["gradient", ]),
    newest_left_out = max(abs(left_out))
  )
}
days <- Map(check_day, groups, prepared)
field <- function(rows, name) vapply(rows, function(r) as.numeric(r[[name]]), 0)
stopifnot(
  field(days, "spread") < 1e-9 + 1e-12 * field(days, "magnitude"),
  field(days, "gradient") < 2e-7,
  field(days, "newest_left_out") < 1e-9
)
cat(sprintf(
  paste(
    "LONDON_DAYS_PASS days %d spread %.2e gradient %.2e",
    "newest_left_out %.2e\n"
  ),
  length(days), max(field(days, "spread")), max(field(days, "gradient")),
  max(field(days, "newest_left_out"))
))

# A float32 array of draws x coordinates from an NPY file.
read_npy <- function(path) {
  con <- file(path, "rb")
  on.exit(close(con))
  start <- readBin(con, "raw", 8L)
  stopifnot(start[7] == 1, identical(rawToChar(start[2:6]), "NUMPY"))
  size <- readBin(con, "integer", 1L, 2L, signed = FALSE, endian = "little")
  header <- readChar(con, size, useBytes = TRUE)
  stopifnot(grepl("'<f4'", header), grepl("'fortran_order': False", header))
  shape <- as.integer(strsplit(
    gsub("[^0-9,]", "", sub(".*'shape': \\(([^)]*)\\).*", "\\1", header)), ","
  )[[1]])
  stopifnot(length(shape) == 2L)
  x <- readBin(con, "numeric", prod(shape), 4L, endian = "little")
  matrix(x, ncol = shape[2], byrow = TRUE)
}

# Day t's posterior draws in the program's coordinates, or NULL without any,
# and the largest relative difference between the program's R and Stan's.
program_draws <- function(t) {
  path <- file.path(draws_dir, sprintf("day%d_q.npy", t))
  if (!file.exists(path)) {
    return(NULL)
  }
  q <- read_npy(path)
  q <- q[seq_len(min(nrow(q), limit)), , drop = FALSE]
  s <- groups[[paste0("day", t)]]$stan_data
  day <- prepared[[paste0("day", t)]]
  map <- program_order(s, day$inputs, TRUE)
  stopifnot(ncol(q) == length(map$order))
  evaluator <- rstan::sampling(models$estimate_infections,
    data = s, chains = 0, refresh = 0
  )
  converted <- apply(q, 1, function(x) {
    R <- rstan::constrain_pars(evaluator, x)$R
    u <- program_values(x, map, s, log(R[[1L]]))[map$order]
    gap <- max(abs(trajectories(day, u, "R")$R[seq_along(R)] / R - 1))
    c(u, gap)
  })
  list(
    u = t(converted[-nrow(converted), , drop = FALSE]),
    R_gap = max(converted[nrow(converted), ])
  )
}

# The GP coefficients' map from one day's basis to the next day's, by the dense
# matrix exponential of its generator.
dense_rotation <- function(from, to, M) {
  half <- function(n, L) L * (n - 1) / 2
  ratio <- half(from$gp_dim, from$gp_L) / half(to$gp_dim, to$gp_L)
  left <- function(n, L) (n + 1) / 2 - half(n, L)
  moved <- (left(from$gp_dim, from$gp_L) - left(to$gp_dim, to$gp_L)) /
    (2 * half(to$gp_dim, to$gp_L))
  b <- -log(ratio)
  a <- if (abs(1 - ratio) < 1e-12) -moved else moved * log(ratio) / (1 - ratio)
  generator <- outer(1:M, 1:M, function(j, k) {
    parity <- (-1)^(j + k)
    entry <- 2 * j * k / (j^2 - k^2) * (a * (1 - parity) - b * parity)
    ifelse(j == k, 0, entry)
  })
  # Each squaring doubles the rounding error: halve to norm 1, no further.
  halvings <- max(0, ceiling(log2(norm(generator, "1"))))
  scaled <- generator / 2^halvings
  term <- total <- diag(M)
  for (i in 1:20) {
    term <- term %*% scaled / i
    total <- total + term
  }
  for (i in seq_len(halvings)) total <- total %*% total
  total
}

# The half-width in days of a day's basis interval.
half_width <- function(day) day$inputs$gp_L * (day$inputs$gp_dim - 1) / 2

# 3 and 4. Each day's model to the next day's.
check_pair <- function(t) {
  src <- prepared[[paste0("day", t)]]
  dst <- prepared[[paste0("day", t + 1)]]
  added <- n_new(src, dst)
  draws <- program_draws(t)
  points <- if (is.null(draws)) {
    do.call(rbind, lapply(
      groups[[paste0("day", t)]]$points, `[[`, "unconstrained"
    ))
  } else {
    draws$u
  }
  source_days <- seq_len(src$inputs$n_centre)

  u <- points[1, ]
  z <- rnorm(added)
  blocks <- list(src = layout(src)$blocks, dst = layout(dst)$blocks)
  coefficients <- function(b) sum(b[1:10]) + seq_len(b[["gp_noise"]])
  new <- seq_len(blocks$dst[["gp_noise"]] - blocks$src[["gp_noise"]])
  rotated <- dense_rotation(
    src$inputs, dst$inputs, blocks$dst[["gp_noise"]]
  ) %*% c(u[coefficients(blocks$src)], z[new])
  step <- carry(src, dst, u, z)
  point <- function(x) {
    carry(src, dst, x[seq_along(u)], x[-seq_along(u)],
      lp_src = 0
    )$unconstrained
  }
  x <- c(u, z)
  jacobian <- vapply(seq_along(x), function(k) {
    e <- replace(numeric(length(x)), k, 1e-5)
    (point(x + e) - point(x - e)) / 2e-5
  }, x)
  # Where the later day adds the walk's scale, its coordinate is log |z| plus
  # a constant, which log_new's density accounts for.
  scale_added <- blocks$dst[["bp_sd"]] > blocks$src[["bp_sd"]]
  log_det <- as.numeric(determinant(jacobian)$modulus) +
    if (scale_added) log(abs(z[length(new) + 1])) else 0

  weighed <- apply(points, 1, function(u) {
    to <- carry(src, dst, u)
    before <- log_R(src, u, source_days)
    after <- log_R(dst, to$unconstrained, source_days)
    c(
      log_ratio = log_prob(dst, to$unconstrained) - to$p0,
      mean_gap = abs(mean(after) - mean(before)),
      change = sqrt(sum((after - before)^2) / sum((before - mean(before))^2))
    )
  })
  row <- list(
    t = t, draws = if (is.null(draws)) 0L else ncol(weighed),
    points = ncol(weighed), added = added,
    M = c(blocks$src[["gp_noise"]], blocks$dst[["gp_noise"]]),
    half_width = c(half_width(src), half_width(dst)),
    rotation = max(abs(
      step$unconstrained[coefficients(blocks$dst)] - rotated
    )),
    jacobian = abs(log_det - step$log_jacobian),
    mean_gap = max(weighed["mean_gap", ]),
    log_R_change = median(weighed["change", ])
  )
  shared <- ""
  if (!is.null(draws)) {
    smoothed <- suppressWarnings(
      loo::psis(weighed["log_ratio", ], r_eff = 1)
    )
    w <- weights(smoothed, log = FALSE)
    row$R_gap <- draws$R_gap
    row$share <- 1 / (length(w) * sum(w^2))
    row$pareto_k <- unname(loo::pareto_k_values(smoothed))
    shared <- sprintf(
      ", %d draws: share %.1f%%, Pareto k %.2f, R against Stan %.1e",
      row$draws, 100 * row$share, row$pareto_k, row$R_gap
    )
  }
  cat(sprintf(
    paste(
      "day %d to %d: M %d to %d, half-width %.2f to %.2f days, added %d,",
      "rotation %.1e, Jacobian %.1e, mean log R %.1e, log R change %.3f%%%s\n"
    ),
    t, t + 1L, row$M[1], row$M[2], row$half_width[1], row$half_width[2],
    added, row$rotation, row$jacobian, row$mean_gap,
    100 * row$log_R_change, shared
  ))
  row
}
set.seed(20261214)
ts <- vapply(groups, `[[`, 0L, "t")
pairs <- lapply(unname(ts[(ts + 1L) %in% ts]), check_pair)
jsonlite::write_json(
  list(
    version = as.character(packageVersion("EpiNow2")),
    days = unname(days), pairs = pairs
  ),
  args[[3]],
  auto_unbox = TRUE, digits = NA, pretty = TRUE
)
sampled <- Filter(function(r) r$draws > 0L, pairs)
stopifnot(
  field(pairs, "rotation") < 1e-12, field(pairs, "jacobian") < 1e-6,
  field(pairs, "mean_gap") < 1e-12, length(sampled) > 0,
  field(sampled, "pareto_k") < 0.7, field(sampled, "R_gap") < 1e-8
)
shares <- field(sampled, "share")
cat(sprintf(
  paste(
    "LONDON_CARRY_PASS pairs %d, with draws %d: median share %.1f%%",
    "lowest %.1f%% highest_k %.2f\n"
  ),
  length(pairs), length(sampled), 100 * median(shares), 100 * min(shares),
  max(field(sampled, "pareto_k"))
))
