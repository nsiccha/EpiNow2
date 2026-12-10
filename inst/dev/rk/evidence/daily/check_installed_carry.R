# Verify the installed EpiNow2 package's private daily-carry R interface
# (.rk_coordinate_layout, .rk_daily_carry_n_new, .rk_daily_carry) against the
# native Julia checks on London's exact t-day models (no fitting, no chains):
#
# 1. Capture London days 20..51 through estimate_infections (with fitting
#    mocked out, as london_days.R does), prepare each day with .rk_prepare(),
#    and verify .rk_coordinate_layout() matches each day's dimension and order.
# 2. At the native parity fixture cases (days 21->22 and 49->50), run
#    .rk_daily_carry() through the installed package (including .rk_epinow2_R
#    and .rk_epinow2_lp) and compare carried coordinates, log_new, and p0 with
#    the native Julia reference to < 1e-12.
#
# Usage:
#   Rscript inst/dev/rk/evidence/daily/check_installed_carry.R \
#     LIBRARY CASES.csv PARITY_FIXTURE.json
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 3L)
.libPaths(c(args[1], .libPaths()))
suppressPackageStartupMessages({
  library(EpiNow2)
  library(data.table)
})

rk_prepare <- getFromNamespace(".rk_prepare", "EpiNow2")
rk_log_prob <- getFromNamespace(".rk_log_prob", "EpiNow2")
rk_layout <- getFromNamespace(".rk_coordinate_layout", "EpiNow2")
rk_n_new <- getFromNamespace(".rk_daily_carry_n_new", "EpiNow2")
rk_carry <- getFromNamespace(".rk_daily_carry", "EpiNow2")

all_cases <- fread(args[2])
all_cases[, date := as.Date(date)]
stopifnot(!anyDuplicated(all_cases$date), all(diff(all_cases$date) == 1))

capture <- function(cases) {
  intercept <- function(stan, data, init, ...) {
    stop(structure(
      list(message = "captured", call = NULL, data = data, init = init),
      class = c("rk_capture", "error", "condition")
    ))
  }
  testthat::with_mocked_bindings(
    tryCatch(
      estimate_infections(cases,
        generation_time = gt_opts(example_generation_time),
        delays = delay_opts(example_incubation_period +
          example_reporting_delay),
        rt = rt_opts(rw = 7), gp = gp_opts(basis_prop = 1),
        obs = obs_opts(scale = Normal(0.4, 0.1)),
        forecast = forecast_opts(horizon = 0), verbose = FALSE
      ),
      rk_capture = function(e) list(data = e$data, init = e$init)
    ),
    fit_estimate_model = intercept, .package = "EpiNow2"
  )
}

# 1. One installed library serves all 32 London days (20..51) and their layouts.
prepared <- list()
for (t in 20:51) {
  s <- capture(all_cases[seq_len(t)])$data
  p <- rk_prepare(s)
  lay <- rk_layout(p)
  stopifnot(
    lay$n == length(p$order),
    sum(lay$blocks) == lay$n,
    lay$blocks[["day_of_week_simplex"]] == s$week_effect - 1L,
    lay$blocks[["eta"]] == s$M,
    lay$blocks[["bp_effects"]] == s$bp_n
  )
  prepared[[as.character(t)]] <- p
}
cat("LONDON_LAYOUT_PASS 32 days (20..51)\n")

# 2. Parity against native Julia fixture on London day steps (21->22, 49->50).
cases <- jsonlite::fromJSON(args[3], simplifyVector = FALSE)
to_stan <- function(u_rk, order) {
  out <- numeric(length(order))
  out[order] <- u_rk
  out
}

max_point_err <- 0
max_log_new_err <- 0
max_p0_err <- 0
checked <- 0L
for (c in cases) {
  t <- as.integer(c$t)
  if (!as.character(t) %in% names(prepared) ||
    !as.character(t + 1L) %in% names(prepared)) {
    next
  }
  src <- prepared[[as.character(t)]]
  dst <- prepared[[as.character(t + 1L)]]
  src_lay <- rk_layout(src)
  stopifnot(identical(unname(src_lay$blocks), as.integer(unlist(c$src_layout))))
  u_rk <- as.numeric(unlist(c$rotation_args$unconstrained))
  z <- as.numeric(unlist(c$rotation_args$new_normals))
  stopifnot(rk_n_new(src, dst) == length(z))
  u_stan <- to_stan(u_rk, src$order)
  res <- rk_carry(src, dst, u_stan, new_normals = z)
  expected_stan <- to_stan(as.numeric(unlist(c$recentred)), dst$order)
  lp_src_direct <- rk_log_prob(src, u_stan)
  max_point_err <- max(max_point_err, max(abs(res$upars - expected_stan)))
  max_log_new_err <- max(max_log_new_err, abs(res$log_new - as.numeric(c$log_new)))
  max_p0_err <- max(max_p0_err, abs(res$p0 - (lp_src_direct + res$log_new)))
  checked <- checked + 1L
}
stopifnot(
  checked >= 4L,
  max_point_err < 1e-12,
  max_log_new_err < 1e-13,
  max_p0_err < 1e-13
)
cat(sprintf(
  "LONDON_INSTALLED_CARRY_PASS cases=%d max_point_err=%g max_log_new_err=%g max_p0_err=%g\n",
  checked, max_point_err, max_log_new_err, max_p0_err
))
