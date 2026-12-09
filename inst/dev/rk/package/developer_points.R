# The compiled entries' exact results at the developer points: every
# reference group of evidence/rkppl, at each of its points in the program's
# coordinates (compiled_inputs.jl writes them). `call_entry(name, inputs)`
# calls one entry, either through a library's own .Call symbol or through
# the installed package, so both are held to the same record.
#
# A result is kept as the hexadecimal little-endian bytes of the density and
# its gradient, and the SHA-256 of each trajectory's bytes; an entry's error
# is kept as its message.
developer_entries <- c(
  "epinow2_R", "epinow2_infections", "epinow2_reports",
  "epinow2_obs_reports", "epinow2_R_adj", "epinow2_gen_R", "epinow2_r"
)

developer_bits <- function(x) {
  paste(format(writeBin(as.numeric(x), raw(), size = 8, endian = "little")),
    collapse = ""
  )
}

developer_digest <- function(x) {
  unname(tools::sha256sum(
    bytes = writeBin(as.numeric(x), raw(), size = 8, endian = "little")
  ))
}

developer_number <- function(x) {
  if (is.logical(x)) {
    return(x)
  }
  if (is.list(x)) {
    return(vapply(x, function(e) as.numeric(e), 0.0))
  }
  as.numeric(x)
}

developer_attempt <- function(expr) {
  tryCatch(expr, error = function(e) structure(conditionMessage(e),
    class = "developer_error"
  ))
}

# One group's prepared inputs: its data and the data entry's record.
developer_inputs <- function(call_entry, group) {
  data <- lapply(group$data, developer_number)
  c(data, call_entry("epinow2_data", data))
}

developer_point <- function(call_entry, inputs, point) {
  inputs$unconstrained <- developer_number(point$unconstrained)
  density <- developer_attempt(call_entry("epinow2_lp_gradient", inputs))
  out <- if (inherits(density, "developer_error")) {
    list(error = unclass(density))
  } else {
    list(
      value = developer_bits(density$value),
      gradient = developer_bits(density$gradient$unconstrained)
    )
  }
  out$trajectories <- lapply(
    stats::setNames(developer_entries, developer_entries),
    function(name) {
      result <- developer_attempt(call_entry(name, inputs))
      if (inherits(result, "developer_error")) {
        list(error = unclass(result))
      } else {
        list(length = length(result), sha256 = developer_digest(result))
      }
    }
  )
  out
}

developer_results <- function(call_entry, groups) {
  lapply(groups, function(group) {
    inputs <- developer_inputs(call_entry, group)
    list(name = group$name, points = lapply(group$points, function(point) {
      c(list(point = point$point), developer_point(call_entry, inputs, point))
    }))
  })
}
