# Rscript inst/dev/rk/nb2/make_reference.R CACHED_STAN_MODEL OUTPUT_DIRECTORY
source("inst/dev/rk/nb2/reference.R")
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
dir.create(args[[2]], showWarnings = FALSE, recursive = TRUE)
model <- readRDS(args[[1]])
baseline <- jsonlite::read_json(
  "inst/dev/rk/fixed_rt_fixture.json",
  simplifyVector = TRUE
)
base <- baseline$data
base$observation_family <- 1L
base$reporting_overdispersion <- 0.25
qs <- baseline$points$q
groups <- list(list(name = "baseline_nb2", data = base, qs = qs))
counts <- c(
  0L, 1L, 15L, 16L, 17L, 31L, 32L, 33L,
  47L, 48L, 49L, 63L, 64L, 65L
)
for (phi in c(4, 256 - 1e-4, 256, 2^30 - 1024, 2^30, 2^30 + 1024)) {
  data <- base
  data$cases <- counts
  data$n_observed <- length(counts)
  data$n_time <- length(counts) + 3L
  data$case_times <- seq_along(counts)
  data$reporting_overdispersion <- 1 / sqrt(phi)
  groups[[length(groups) + 1L]] <- list(
    name = paste0("phi_", format(phi, scientific = FALSE, digits = 16)),
    data = data, qs = qs
  )
}
for (weight in c(0, 0.4)) {
  data <- base
  data$obs_weight <- weight
  groups[[length(groups) + 1L]] <- list(
    name = paste0("weight_", weight), data = data, qs = qs
  )
}
data <- base
data$observation_family <- 0L
groups[[length(groups) + 1L]] <- list(
  name = "runtime_poisson", data = data, qs = qs
)
data <- base
data$cases[] <- 0L
groups[[length(groups) + 1L]] <- list(
  name = "tiny_mean_no_density_clamp", data = data,
  qs = list(c(log(0.9), -25), c(log(1.15), -24), c(log(1.2), -26))
)
data <- base
data$reporting_overdispersion <- 1 / sqrt(20000)
groups[[length(groups) + 1L]] <- list(
  name = "large_mean_no_rng_fallback", data = data,
  qs = list(c(log(0.9), 20), c(log(1.15), 20), c(log(1.2), 21))
)

runtime <- jsonlite::read_json(
  "inst/dev/rk/runtime_stan_fixture.json", simplifyVector = TRUE
)
data <- runtime$data
data$observation_family <- 1L
data$reporting_overdispersion <- 0.25
data$obs_weight <- 0.7
groups[[length(groups) + 1L]] <- list(
  name = "changed_time_seed_and_generation_lengths", data = data,
  qs = runtime$points$q
)
data$cases <- c(0L, 2L, 0L)
data$case_times <- c(1L, 3L, 5L)
groups[[length(groups) + 1L]] <- list(
  name = "sparse_observations", data = data, qs = runtime$points$q
)
data$cases <- integer()
data$case_times <- integer()
groups[[length(groups) + 1L]] <- list(
  name = "empty_observations", data = data, qs = runtime$points$q
)

julia_number <- function(x) {
  paste(format(x, digits = 17, scientific = TRUE, trim = TRUE), collapse = ",")
}
julia_inputs <- character()
integer_fields <- c(
  "n_time", "seeding_time", "initial_window",
  "growth_max_steps", "observation_family"
)
scalar_fields <- c(
  "n_time", "seeding_time", "rt_meanlog", "rt_sdlog",
  "initial_sd", "initial_window", "growth_tolerance",
  "growth_max_steps", "obs_weight", "observation_family",
  "reporting_overdispersion"
)
results <- lapply(groups, function(group) {
  data <- group$data
  fit <- rstan::sampling(model,
    data = nb2_stan_data(data), chains = 0,
    refresh = 0, seed = 20261130
  )
  points <- lapply(group$qs, function(q) {
    uq <- rstan::unconstrain_pars(fit, primary_fixed_rt_stan_parameters(q))
    stopifnot(length(uq) == 2L, max(abs(uq - q)) < 1e-12)
    oracle <- nb2_reference(q, data)
    gradient <- central_gradient(function(p) {
      nb2_reference(p, data)$log_density
    }, q)
    fields <- c(
      paste0("q=Float64[", julia_number(q), "]"),
      paste0("cases=Int64[", paste(data$cases, collapse = ","), "]"),
      paste0("case_times=Int64[", paste(data$case_times, collapse = ","), "]"),
      paste0("generation_pmf=Float64[", julia_number(data$generation_pmf), "]"),
      vapply(scalar_fields, function(name) {
        kind <- if (name %in% integer_fields) "Int64" else "Float64"
        paste0(name, "=", kind, "(", julia_number(data[[name]]), ")")
      }, character(1))
    )
    julia_inputs <<- c(julia_inputs, paste0(
      "(;", paste(fields, collapse = ","),
      "),"
    ))
    list(
      q = q, expected = oracle, finite_difference_gradient = gradient,
      stan_value = rstan::log_prob(fit, uq, adjust_transform = TRUE),
      stan_gradient = as.vector(rstan::grad_log_prob(
        fit, uq,
        adjust_transform = TRUE
      )),
      predicted_stan_minus_finite_newton = growth_gradient_difference(q, data)
    )
  })
  offsets <- vapply(points, function(point) {
    point$stan_value - point$expected$log_density
  }, numeric(1))
  list(
    name = group$name, data = data, points = points,
    density_difference_error = max(abs(offsets - offsets[1]))
  )
})
jsonlite::write_json(
  list(
    sampler_chains = 0L, source_commit = baseline$source_commit,
    groups = results, session = capture.output(sessionInfo())
  ),
  file.path(args[[2]], "reference.json"),
  auto_unbox = TRUE, pretty = TRUE, digits = 17
)
writeLines(
  c("test_inputs = [", julia_inputs, "]"),
  file.path(args[[2]], "inputs.jl")
)
print(vapply(results, function(x) x$density_difference_error, numeric(1)))
point_count <- sum(vapply(results, function(x) length(x$points), integer(1)))
cat("Evaluated", point_count, "points; zero sampler chains\n")
