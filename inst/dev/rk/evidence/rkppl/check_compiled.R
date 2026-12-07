# The compiled model against Stan at the retained reference points, through
# ReactiveKernels' generated R bindings (cpp_r_bindings,
# docs/src/cpp-bindings.md), the route EpiNow2's package calls: the entries
# and their bindings, built into one shared library with R's compiler.
#
# For each group, the data entry runs once on the group's data and its record
# joins the inputs of every other entry. At each point the sampler density is
# compared with Stan under check_native.jl's thresholds (Stan minus the
# model's density one constant per group, spread < 1e-9; the gradient within
# 5e-7 absolute and 2e-7 scaled of Stan's after the predicted finite-Newton
# attribution), and each compiled trajectory with the R oracle within 1e-10
# relative to 1 + |oracle|, NaN exactly where the oracle is. Each call is
# repeated, and must return the same bits and leave its inputs unchanged; the
# value entry must equal the gradient entry's value. A library of value-only
# entries (no `epinow2_lp_gradient`) checks the values and trajectories alone
# and records the gradients as not checked.
#
# An entry's nonzero status is the R error the binding raises. In the density
# it fails that point, whose trajectories are still compared; in the data
# entry or a trajectory it fails the group. The check goes on either way.
#
# Usage: Rscript check_compiled.R LIBRARY INPUTS.json NATIVE.json OUTPUT.json
args <- commandArgs(trailingOnly = TRUE)
dll <- dyn.load(normalizePath(args[[1]]))
groups <- jsonlite::fromJSON(args[[2]], simplifyVector = FALSE)
native <- jsonlite::fromJSON(args[[3]], simplifyVector = FALSE)$results
names(native) <- vapply(native, `[[`, "", "name")

number <- function(x) {
  if (is.logical(x)) return(x)
  if (is.list(x)) return(vapply(x, function(e) as.numeric(e), 0.0))
  as.numeric(x)
}
call_entry <- function(name, inputs) {
  .Call(paste0("rk_r_", name), inputs, PACKAGE = dll[["name"]])
}
has_gradient <- is.loaded("rk_r_epinow2_lp_gradient", PACKAGE = dll[["name"]])
cat("gradient entry:", has_gradient, "\n")
same_bits <- function(a, b) identical(serialize(a, NULL), serialize(b, NULL))
scaled <- function(a, b) max(c(0, abs(a - b) / (1 + abs(b))))

trajectories <- c(R_adj = "epinow2_R_adj", gen_R = "epinow2_gen_R",
                  infections = "epinow2_infections", r = "epinow2_r")
worst <- list()
track <- function(key, value) {
  if (!is.na(value)) worst[[key]] <<- max(worst[[key]], value, 0)
}
failures <- character()
fail <- function(...) {
  failures <<- c(failures, paste(...))
  invisible(FALSE)
}
results <- list()
errors <- list()

# The density, its gradient where the library has one, and the native values,
# at one point.
check_density <- function(group, point, inputs, kept, map_old) {
  where <- paste(group$name, point$point)
  value_only <- call_entry("epinow2_lp", inputs)
  evaluate <- function() {
    if (has_gradient) call_entry("epinow2_lp_gradient", inputs) else
      list(value = call_entry("epinow2_lp", inputs), gradient = NULL)
  }
  first <- evaluate()
  same_bits(first, evaluate()) || fail(where, "repeat differs")
  same_bits(inputs, kept) || fail(where, "input changed")
  identical(value_only, first$value) || fail(where, "value entry differs")
  out <- list(point = point$point, value = first$value, gradient = NA_real_,
              residual_abs = NA_real_, residual_scaled = NA_real_)
  if (has_gradient) {
    out$gradient <- first$gradient$unconstrained[map_old]
    stan_gradient <- number(point$stan_gradient)
    residual <- stan_gradient - out$gradient - number(point$predicted)
    out$residual_abs <- max(c(0, abs(residual)))
    out$residual_scaled <- max(c(0, abs(residual) / (1 + abs(stan_gradient))))
    if (isTRUE(group$gradient_exception)) {
      track("excepted_attribution_abs_residual", out$residual_abs)
    } else {
      track("attribution_abs_residual", out$residual_abs)
      track("attribution_scaled_residual", out$residual_scaled)
      (out$residual_abs < 5e-7 && out$residual_scaled < 2e-7) ||
        fail(where, "attribution")
    }
  }
  reference <- Filter(function(p) identical(p$point, point$point),
                      native[[group$name]]$points)
  out$native_difference <- list(value = NA, gradient = NA)
  if (length(reference) == 1) {
    out$native_difference$value <- scaled(out$value,
                                          number(reference[[1]]$value))
    track("native_value_scaled", out$native_difference$value)
    if (has_gradient) {
      out$native_difference$gradient <- scaled(
        out$gradient, number(reference[[1]]$gradient))
      track("native_gradient_scaled", out$native_difference$gradient)
    }
  }
  out
}

# Each trajectory the oracle has at one point.
check_trajectories <- function(group, point, inputs) {
  differences <- list()
  for (cut in intersect(names(point$cuts), names(trajectories))) {
    value <- call_entry(trajectories[[cut]], inputs)
    oracle <- number(point$cuts[[cut]])
    known <- !is.nan(oracle)
    d <- if (length(value) != length(oracle) ||
             !identical(is.nan(value), !known)) Inf else
      scaled(value[known], oracle[known])
    differences[[cut]] <- d
    track(paste0("cut_", cut, "_scaled"), d)
    d <= 1e-10 || fail(group$name, point$point, cut)
  }
  differences
}

check_group <- function(group) {
  if (!isTRUE(group$mapped)) {
    fail(group$name, "coordinates not mapped")
    return(invisible())
  }
  started <- Sys.time()
  data <- lapply(group$data, number)
  inputs <- c(data, call_entry("epinow2_data", data))
  map_old <- unlist(group$old_to_program)
  offsets <- numeric()
  points <- list()
  for (point in group$points) {
    inputs$unconstrained <- number(point$unconstrained)
    kept <- unserialize(serialize(inputs, NULL))
    result <- tryCatch(check_density(group, point, inputs, kept, map_old),
      error = function(e) {
        message <- conditionMessage(e)
        fail(group$name, point$point, "error:", message)
        errors[[paste(group$name, point$point)]] <<- message
        list(point = point$point, error = message)
      })
    result$cut_differences <- check_trajectories(group, point, inputs)
    if (is.null(result$error)) {
      offsets <- c(offsets, number(point$stan_value) - result$value)
    }
    points[[length(points) + 1]] <- result
  }
  spread <- if (length(offsets) > 0) max(abs(offsets - offsets[[1]])) else NA
  if (isTRUE(group$value_exception)) {
    track("excepted_stan_minus_model_spread", spread)
  } else {
    track("stan_minus_model_spread", spread)
    is.na(spread) || spread < 1e-9 || fail(group$name, "spread")
  }
  residuals <- unlist(lapply(points, `[[`, "residual_abs"))
  cat(sprintf("%-48s spread %.3g attribution %.3g seconds %.1f\n",
              group$name, spread,
              if (length(residuals) > 0) max(residuals) else NA,
              as.numeric(Sys.time() - started, units = "secs")))
  results[[length(results) + 1]] <<- list(
    name = group$name, spread = spread,
    gradient_exception = group$gradient_exception,
    value_exception = group$value_exception, points = points)
}

for (group in groups) {
  tryCatch(check_group(group), error = function(e) {
    message <- conditionMessage(e)
    fail(group$name, "error:", message)
    errors[[group$name]] <<- message
    cat(sprintf("%-48s ERROR %s\n", group$name, message))
  })
}
str(worst)
cat(length(results), "groups checked,", length(failures), "failures\n")
for (f in failures) cat("FAIL", f, "\n")
jsonlite::write_json(
  list(gradient_checked = has_gradient, worst = worst, results = results,
       errors = errors, failures = failures),
  args[[4]], auto_unbox = TRUE, digits = NA, pretty = TRUE)
