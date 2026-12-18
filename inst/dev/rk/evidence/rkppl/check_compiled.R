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
# With a gradient entry, the gradient is also compared with central
# differences (step 1e-6) of the value entry, within 1e-5 relative to
# 1 + |gradient|. A point that carries the R oracle's log density
# (`oracle_value`, every constant included) is compared with it within 1e-10
# relative to 1 + |oracle|.
#
# Malformed input (an unconstrained vector of the wrong type or length, and
# per program a few data fields emptied, missing, of the wrong type or out of
# range) must raise an R error: a malformed unconstrained vector in the density
# and each trajectory, a malformed data field in the data entry or in the
# density on inputs rebuilt from it. After each, the well-formed call returns
# the same bits.
#
# An entry's nonzero status is the R error the binding raises. In the density
# it fails that point, whose trajectories are still compared; in the data
# entry or a trajectory it fails the group. The check goes on either way.
#
# Usage: Rscript check_compiled.R LIBRARY INPUTS.json NATIVE.json OUTPUT.json
#   [PROGRAM]
# LIBRARY is a shared library, or package:EpiNow2 for the entries of the
# installed package. PROGRAM is epinow2 (the default), epinow2_secondary,
# epinow2_truncation or a BRM class name from programs.tsv. Use - for NATIVE.json to omit the native comparison.
args <- commandArgs(trailingOnly = TRUE)
program <- if (length(args) >= 5) args[[5]] else "epinow2"
installed <- grepl("^package:", args[[1]])
if (installed) {
  entries <- asNamespace(sub("^package:", "", args[[1]]))
} else {
  dll <- dyn.load(normalizePath(args[[1]]))
}
groups <- jsonlite::fromJSON(args[[2]], simplifyVector = FALSE)
native <- if (args[[3]] == "-") {
  list()
} else {
  jsonlite::fromJSON(args[[3]], simplifyVector = FALSE)$results
}
names(native) <- vapply(native, `[[`, "", "name")

number <- function(x) {
  if (is.logical(x)) return(x)
  if (setequal(names(x), c("data", "rows", "cols"))) {
    return(matrix(number(x$data), x$rows, x$cols))
  }
  if (is.list(x)) return(vapply(x, function(e) as.numeric(e), 0.0))
  as.numeric(x)
}
call_entry <- function(name, inputs) {
  if (installed) return(get(paste0(".rk_", name), entries)(inputs))
  .Call(paste0("rk_r_", name), inputs, PACKAGE = dll[["name"]])
}
has_entry <- function(name) {
  if (installed) return(exists(paste0(".rk_", name), entries))
  is.loaded(paste0("rk_r_", name), PACKAGE = dll[["name"]])
}
lp <- paste0(program, "_lp")
has_gradient <- has_entry(paste0(lp, "_gradient"))
cat("gradient entry:", has_gradient, "\n")
same_bits <- function(a, b) identical(serialize(a, NULL), serialize(b, NULL))
scaled <- function(a, b) max(c(0, abs(a - b) / (1 + abs(b))))

# BRM emits one trajectory entry per class. The generated binding returns
# a vector for a single output and a named list for multiple outputs.
paths <- paste0(program, "_paths")
combined <- has_entry(paths)
secondary <- program == "epinow2_secondary"
cuts <- switch(program,
  epinow2_secondary = "secondary",
  epinow2_truncation = c(
    "truncation_cmf", "trunc_obs", "recon_obs", "pointwise"
  ),
  c("R_adj", "gen_R", "infections", "r")
)
trajectories <- if (combined) {
  paths
} else if (secondary) {
  c(secondary = program)
} else if (program == "epinow2") {
  setNames(paste0(program, "_", cuts), cuts)
} else {
  stop("unknown program ", program)
}

# The inputs as the package derives them: from upstream's fields by the
# compiled input entry, equal to those the points record.
derives <- has_entry(paste0(program, "_inputs"))
cat("input entry:", derives, "\n")
read_data <- function(group) {
  data <- lapply(group$data, number)
  if (!derives) return(data)
  upstream <- lapply(group$upstream, number)
  derived <- call_entry(paste0(program, "_inputs"), upstream)
  made <- c(derived, upstream[setdiff(names(upstream), names(derived))])
  for (name in names(data)) {
    identical(as.numeric(made[[name]]), as.numeric(data[[name]])) &&
      identical(dim(made[[name]]), dim(data[[name]])) ||
      fail(group$name, "derived input", name)
  }
  made[names(data)]
}

prepare_inputs <- function(data) {
  c(data, call_entry(paste0(program, "_data"), data))
}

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
  value_only <- call_entry(lp, inputs)
  evaluate <- function() {
    if (has_gradient) call_entry(paste0(lp, "_gradient"), inputs) else
      list(value = call_entry(lp, inputs), gradient = NULL)
  }
  first <- evaluate()
  same_bits(first, evaluate()) || fail(where, "repeat differs")
  same_bits(inputs, kept) || fail(where, "input changed")
  identical(value_only, first$value) || fail(where, "value entry differs")
  out <- list(point = point$point, value = first$value, gradient = NA_real_,
              residual_abs = NA_real_, residual_scaled = NA_real_,
              fd_scaled = NA_real_, oracle_scaled = NA_real_)
  if (!is.null(point$oracle_value)) {
    out$oracle_scaled <- scaled(first$value, number(point$oracle_value))
    track("oracle_value_scaled", out$oracle_scaled)
    out$oracle_scaled <= 1e-10 || fail(where, "oracle value")
  }
  if (has_gradient) {
    full <- first$gradient$unconstrained
    fd <- vapply(seq_along(full), function(k) {
      step <- replace(numeric(length(full)), k, 1e-6)
      at <- function(u) {
        shifted <- inputs
        shifted$unconstrained <- u
        call_entry(lp, shifted)
      }
      (at(inputs$unconstrained + step) - at(inputs$unconstrained - step)) /
        2e-6
    }, 0.0)
    out$fd_scaled <- max(c(0, abs(fd - full) / (1 + abs(full))))
    track("finite_difference_scaled", out$fd_scaled)
    out$fd_scaled <= 1e-5 || fail(where, "finite differences")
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

# Each trajectory the oracle has at one point. A combined entry runs at every
# point, so that it must succeed where the oracle has no trajectory too.
check_trajectories <- function(group, point, inputs) {
  differences <- list()
  available <- intersect(names(point$cuts), cuts)
  if (combined) {
    values <- call_entry(paths, inputs)
    if (secondary) {
      values <- list(secondary = values)
    }
    # `pointwise` holds one array per observed site; these programs observe
    # `cases` alone.
    if (!is.null(values[["pointwise"]])) {
      if (!identical(names(values[["pointwise"]]), "cases")) {
        stop("pointwise has the sites ", toString(names(values[["pointwise"]])))
      }
      values[["pointwise"]] <- values[["pointwise"]][["cases"]]
    }
  }
  if (!length(available)) {
    return(differences)
  }
  if (!combined) {
    values <- lapply(trajectories[available], call_entry, inputs = inputs)
  }
  for (cut in available) {
    value <- values[[cut]]
    if (is.null(value)) {
      stop("missing trajectory ", cut)
    }
    oracle <- number(point$cuts[[cut]])
    known <- !is.nan(oracle)
    d <- if (length(value) != length(oracle) ||
      !identical(is.nan(value), !known)) {
      Inf
    } else {
      scaled(value[known], oracle[known])
    }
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
  inputs <- prepare_inputs(read_data(group))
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
# Malformed input, at the first group's first point: each case must raise an
# R error, after which the well-formed call returns the same bits.
refusals <- list(
  `unconstrained of the wrong type` = list(unconstrained = "wrong type"),
  `unconstrained one short` = function(u) list(unconstrained = u[-1]),
  `unconstrained one long` = function(u) list(unconstrained = c(u, 0))
)
refusals <- c(refusals, switch(program,
  epinow2 = list(),
  epinow2_secondary = list(
    `observed counts emptied` = list(cases = integer()),
    `primary emptied` = list(primary = numeric()),
    `week_effect missing` = list(week_effect = NA_integer_),
    `cumulative not a flag` = list(cumulative = 2L),
    `predict not an integer` = list(predict = 1.5),
    `reporting delay out of range` = list(delay_id_reporting = 99L)
  ),
  epinow2_truncation = list(
    `observed counts emptied` = list(cases = integer()),
    `latest snapshot emptied` = list(latest_reports = numeric()),
    `sigma not a parameter` = list(param_id_sigma = 99L),
    `truncation delay out of range` = list(delay_id_truncation = 99L)
  )))
refusal_count <- 0L
if (length(groups) > 0 && isTRUE(groups[[1]]$mapped)) {
  group <- groups[[1]]
  data <- lapply(group$data, number)
  inputs <- prepare_inputs(data)
  inputs$unconstrained <- number(group$points[[1]]$unconstrained)
  entry <- if (has_gradient) paste0(lp, "_gradient") else lp
  expected <- call_entry(entry, inputs)
  refused <- function(label, name, call) {
    caught <- tryCatch({
      call()
      FALSE
    }, error = function(e) TRUE)
    caught || fail("refusal", label, "accepted by", name)
    same_bits(call_entry(entry, inputs), expected) ||
      fail("refusal", label, "changed the next result")
    refusal_count <<- refusal_count + 1L
  }
  for (label in names(refusals)) {
    change <- refusals[[label]]
    if (is.function(change)) change <- change(inputs$unconstrained)
    if (identical(names(change), "unconstrained")) {
      malformed <- inputs
      malformed$unconstrained <- change$unconstrained
      for (name in c(entry, trajectories)) {
        refused(label, name, function() call_entry(name, malformed))
      }
    } else {
      # A changed data field reaches the density through the data entry's
      # record, so the inputs are rebuilt from the changed data; the refusal
      # may come from either entry.
      bad <- data
      bad[names(change)] <- change
      refused(label, entry, function() {
        rebuilt <- prepare_inputs(bad)
        rebuilt$unconstrained <- inputs$unconstrained
        call_entry(entry, rebuilt)
      })
    }
  }
  refused("a data field removed", paste0(program, "_data"),
          function() call_entry(paste0(program, "_data"), data[-1]))
  if (derives) {
    upstream <- lapply(group$upstream, number)
    # One bound too many is malformed even without estimated parameters.
    changes <- list(prior_dist = 5, delay_np_pmf_groups = numeric(),
                    params_upper = c(upstream$params_upper, 1),
                    delay_weight = NULL)
    for (field in names(changes)) {
      bad <- upstream
      bad[field] <- changes[field]
      if (is.null(changes[[field]])) bad[[field]] <- NULL
      refused(paste("upstream", field), paste0(program, "_inputs"),
              function() call_entry(paste0(program, "_inputs"), bad))
    }
  }
}
cat("refusals checked:", refusal_count, "\n")
str(worst)
cat(length(results), "groups checked,", length(failures), "failures\n")
for (f in failures) cat("FAIL", f, "\n")
jsonlite::write_json(
  list(gradient_checked = has_gradient, worst = worst, results = results,
       errors = errors, failures = failures),
  args[[4]], auto_unbox = TRUE, digits = NA, pretty = TRUE)
if (length(failures) > 0) quit(status = 1)
