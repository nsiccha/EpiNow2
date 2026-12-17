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
#    log R over the source's days kept within 1e-12.
# 4. The share of the research's stored draws for day t still worth counting
#    after the carry to day t + 1 with plain Pareto-smoothed weights,
#    1 / (N sum of squared normalised weights), with every Pareto k below 0.7.
#    The research found a median share of 74.5 %.
#
# DRAWS_DIR holds the draws as convert_draws.py writes them.
# Usage: Rscript check_london.R LONDON_PROGRAM.rds DRAWS_DIR OUTPUT.json [LIMIT]
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 3:4)
suppressPackageStartupMessages(library(EpiNow2))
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

# The research's draws. Its day-of-week coordinates are
# log w = log_softmax(Q dow_u), Q the QR factor of [1, I[, 1:6]] without its
# first column; Stan's and the program's are an isometric sum-to-zero map of
# another basis.
research_week <- qr.Q(qr(cbind(1, diag(7)[, 1:6])))[, -1]
stan_week <- vapply(1:6, function(k) {
  w <- 1 / sqrt(k * (k + 1))
  c(rep(w, k), -k * w, rep(0, 6 - k))
}, numeric(7))

read_draws <- function(t) {
  con <- file(file.path(draws_dir, sprintf("day%d_x.npy", t)), "rb")
  on.exit(close(con))
  start <- readBin(con, "raw", 8L)
  stopifnot(start[7] == 1, identical(rawToChar(start[2:6]), "NUMPY"))
  size <- readBin(con, "integer", 1L, 2L, signed = FALSE, endian = "little")
  header <- readChar(con, size, useBytes = TRUE)
  stopifnot(grepl("'<f4'", header), grepl("'fortran_order': False", header))
  shape <- as.integer(strsplit(
    gsub("[^0-9,]", "", sub(".*'shape': \\(([^)]*)\\).*", "\\1", header)), ","
  )[[1]])
  x <- readBin(con, "numeric", prod(shape), 4L, endian = "little")
  names <- jsonlite::fromJSON(
    file.path(draws_dir, sprintf("day%d_names.json", t))
  )
  matrix(x,
    ncol = shape[3], byrow = TRUE, dimnames = list(NULL, names)
  )
}

# One research draw in the program's coordinates: its log_R_mean is the mean
# of log R over the observed days, and its walk steps have the walk's scale.
to_program <- function(x, day) {
  inputs <- day$inputs
  blocks <- layout(day)$blocks
  indexed <- function(name, at) x[sprintf("%s[%d]", name, at)]
  u <- c(
    crossprod(stan_week, research_week %*% indexed("dow_u", 1:6)),
    indexed("delay_u", c(
      inputs$dp_free_pos, inputs$dp_pos_pos, inputs$dp_flat_pos
    )),
    x[c("log_alpha", "rho_u", "log_fraction", "log_dispersion")],
    0, x["initial_infections"], if (blocks[["bp_sd"]]) x["log_bp_sd"],
    indexed("eta", seq_len(blocks[["gp_noise"]])),
    if (blocks[["bp_raw"]]) {
      indexed("bp_effects", seq_len(blocks[["bp_raw"]])) / exp(x["log_bp_sd"])
    }
  )
  stopifnot(length(u) == length(x), length(u) == sum(blocks), !anyNA(u))
  u <- unname(u)
  at <- sum(blocks[1:8])
  u[at] <- x["log_R_mean"] - mean(log_R(day, u, seq_len(inputs$n_centre)))
  u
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

# 3 and 4. Each day's model to the next day's.
check_pair <- function(t) {
  src <- prepared[[paste0("day", t)]]
  dst <- prepared[[paste0("day", t + 1)]]
  added <- n_new(src, dst)
  draws <- read_draws(t)
  draws <- draws[seq_len(min(nrow(draws), limit)), , drop = FALSE]
  source_days <- seq_len(src$inputs$n_centre)

  u <- to_program(draws[1, ], src)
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

  weighed <- apply(draws, 1, function(x) {
    u <- to_program(x, src)
    to <- carry(src, dst, u)
    before <- log_R(src, u, source_days)
    after <- log_R(dst, to$unconstrained, source_days)
    c(
      log_ratio = log_prob(dst, to$unconstrained) - to$p0,
      mean_gap = abs(mean(after) - mean(before)),
      change = sqrt(sum((after - before)^2) / sum((before - mean(before))^2))
    )
  })
  smoothed <- suppressWarnings(loo::psis(weighed["log_ratio", ], r_eff = 1))
  w <- weights(smoothed, log = FALSE)
  row <- list(
    t = t, draws = ncol(weighed), added = added,
    rotation = max(abs(
      step$unconstrained[coefficients(blocks$dst)] - rotated
    )),
    jacobian = abs(log_det - step$log_jacobian),
    mean_gap = max(weighed["mean_gap", ]),
    log_R_change = median(weighed["change", ]),
    share = 1 / (length(w) * sum(w^2)),
    pareto_k = unname(loo::pareto_k_values(smoothed))
  )
  cat(sprintf(
    paste(
      "day %d to %d: added %d, share %.1f%%, Pareto k %.2f, rotation %.1e,",
      "Jacobian %.1e, mean log R %.1e, log R change %.3f%%\n"
    ),
    t, t + 1L, added, 100 * row$share, row$pareto_k, row$rotation,
    row$jacobian, row$mean_gap, 100 * row$log_R_change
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
stopifnot(
  field(pairs, "rotation") < 1e-12, field(pairs, "jacobian") < 1e-6,
  field(pairs, "mean_gap") < 1e-12, field(pairs, "pareto_k") < 0.7
)
shares <- field(pairs, "share")
cat(sprintf(
  "LONDON_CARRY_PASS pairs %d median %.1f%% lowest %.1f%% highest_k %.2f\n",
  length(pairs), 100 * median(shares), 100 * min(shares),
  max(field(pairs, "pareto_k"))
))
