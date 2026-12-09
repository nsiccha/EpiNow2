# The simulation cuts' compiled entries (emit_cuts.jl), through
# ReactiveKernels' generated R bindings, as check_compiled.R calls the
# estimating entries. A cut's entry takes the model's data and the data
# entry's values by the model's names (ReactiveKernelsPPL 0.1.390). At each
# draw a given value that is a datum (the secondary model's primary series)
# replaces the group's, the program's data entry runs on the draw's data,
# and its record joins the call's inputs with the data, the other given
# values by name, zeros for each value the cut takes but does not read
# (`unread`, check_simulations.jl's SIMULATION_UNREAD) and an empty
# `unconstrained`, which no cut reads.
#
# At each draw every output is compared with the native Julia cut's, the R
# oracle's and upstream's (where the draw has it) within 1e-10 scaled by
# max(1, |reference|), NaN exactly where the reference is, as
# check_simulations.jl compares. Each call is repeated with other unread
# values, and must return the same bits and leave its inputs unchanged.
#
# Malformed input, at each program's first group: the first given vector one
# element short, a given value of the wrong type, and a given value missing,
# must raise an R error. An unread vector one element too long is recorded
# but not required to fail, since no output reads it. After each, the
# well-formed call returns the same bits.
#
# With OUTPUTS.rds, every draw's outputs are saved there, so that builds can
# be compared bit for bit.
#
# Usage: Rscript check_cuts_compiled.R LIBRARY CUT_INPUTS.json OUTPUT.json
#   [OUTPUTS.rds]
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) %in% 3:4)
dll <- dyn.load(normalizePath(args[[1]]))
groups <- jsonlite::fromJSON(args[[2]], simplifyVector = FALSE)

entries <- list(
  epinow2 = c(cut = "epinow2_simulate_infections", data = "epinow2_data"),
  epinow2_secondary = c(
    cut = "epinow2_simulate_secondary", data = "epinow2_secondary_data"
  )
)
tolerance <- 1e-10

number <- function(x) {
  if (is.logical(x)) return(x)
  if (is.list(x)) return(vapply(x, function(e) as.numeric(e), 0.0))
  as.numeric(x)
}
call_entry <- function(name, inputs) {
  .Call(paste0("rk_r_", name), inputs, PACKAGE = dll[["name"]])
}
same_bits <- function(a, b) identical(serialize(a, NULL), serialize(b, NULL))
scaled_gap <- function(value, reference) {
  if (length(value) != length(reference)) return(Inf)
  if (!identical(is.nan(value), is.nan(reference))) return(Inf)
  keep <- !is.nan(reference)
  max(c(0, abs(value[keep] - reference[keep]) /
    pmax(1, abs(reference[keep]))))
}

failures <- character()
fail <- function(...) {
  failures <<- c(failures, paste(...))
  message("FAIL ", paste(...))
}
refusals <- list()
results <- list()
outputs <- list()

# The well-formed call must raise no error; a malformed one must, after which
# the well-formed call returns the same bits.
refused <- function(group, label, inputs, bad, expected, required = TRUE) {
  outcome <- tryCatch(
    {
      call_entry(entries[[group$program]][["cut"]], bad)
      "accepted"
    },
    error = function(e) conditionMessage(e)
  )
  ok <- outcome != "accepted"
  if (!ok && required) fail(group$name, label, "was accepted")
  again <- call_entry(entries[[group$program]][["cut"]], inputs)
  recovered <- same_bits(again, expected)
  if (!recovered) fail(group$name, label, ": the next call changed bits")
  refusals[[length(refusals) + 1L]] <<- list(
    group = group$name, case = label, refused = ok, message = outcome,
    recovered = recovered
  )
}

for (group in groups) {
  names_ <- entries[[group$program]]
  data <- lapply(group$data, number)
  worst <- list()
  for (k in seq_along(group$draws)) {
    draw <- group$draws[[k]]
    where <- paste(group$name, "draw", k)
    given <- lapply(draw$given, number)
    datum <- intersect(names(given), names(data))
    data_k <- data
    data_k[datum] <- given[datum]
    record <- call_entry(names_[["data"]], data_k)
    inputs <- c(list(unconstrained = numeric(0)), data_k, record,
                given[setdiff(names(given), datum)])
    unread <- function(value, extra = 0L) {
      lapply(group$unread, function(n) rep(value, n + extra))
    }
    inputs[names(group$unread)] <- unread(0)
    kept <- inputs
    value <- call_entry(names_[["cut"]], inputs)
    outputs[[where]] <- value
    moved <- inputs
    moved[names(group$unread)] <- unread(0.3)
    again <- call_entry(names_[["cut"]], moved)
    if (!same_bits(value, again)) {
      fail(where, ": other unread values changed the outputs")
    }
    if (!same_bits(inputs, kept)) fail(where, ": the inputs changed")
    references <- list(
      native = draw$native, oracle = draw$oracle, upstream = draw$upstream
    )
    for (reference in names(references)) {
      values <- references[[reference]]
      if (is.null(values)) next
      for (output in names(values)) {
        port <- group$outputs[[output]]
        gap <- scaled_gap(as.numeric(value[[port]]), number(values[[output]]))
        key <- paste(reference, output)
        worst[[key]] <- max(worst[[key]], gap, 0)
        if (!(gap < tolerance)) {
          fail(where, ":", output, "differs from the", reference, "by", gap)
        }
      }
    }
    if (k == 1L && !any(vapply(refusals, function(r) {
      identical(r$program, group$program)
    }, TRUE))) {
      first <- names(draw$given)[vapply(given, length, 0L) > 1L][1]
      second <- names(draw$given)[2]
      cases <- list(
        replace(inputs, first, list(head(inputs[[first]], -1L))),
        replace(inputs, first, list(as.character(inputs[[first]]))),
        inputs[setdiff(names(inputs), second)]
      )
      names(cases) <- c(
        paste(first, "one element short"), paste(first, "as character"),
        paste(second, "missing")
      )
      long <- character()
      if (length(group$unread) > 0L) {
        long <- paste(names(group$unread)[1], "one element too long")
        cases[[long]] <- replace(inputs, names(group$unread)[1],
                                 unread(0, 1L)[1])
      }
      for (label in names(cases)) {
        refused(group, label, inputs, cases[[label]], value,
                required = !(label %in% long))
        refusals[[length(refusals)]]$program <- group$program
      }
    }
  }
  cat(sprintf("%-40s %s\n", group$name, paste(
    sprintf("%s %.2g", names(worst), unlist(worst)), collapse = ", "
  )))
  results[[length(results) + 1L]] <- list(
    name = group$name, program = group$program,
    draws = length(group$draws), worst = worst
  )
}

for (r in refusals) {
  cat(sprintf(
    "%-28s %-48s refused %s, recovered %s: %s\n", r$group, r$case, r$refused,
    r$recovered, r$message
  ))
}
jsonlite::write_json(
  list(results = results, refusals = refusals, failures = failures),
  args[[3]], auto_unbox = TRUE, digits = NA, pretty = TRUE
)
cat(length(results), "groups checked,", length(refusals),
    "refusals checked,", length(failures), "failures\n")
if (length(args) == 4L) saveRDS(outputs, args[[4]])
if (length(failures) > 0) quit(status = 1)
