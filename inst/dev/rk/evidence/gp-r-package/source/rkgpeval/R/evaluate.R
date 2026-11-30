gp_evaluate <- function(q, data, mode = c("original", "full", "staged"), basis = NULL) {
    mode <- match.arg(mode)
    .Call(C_rkgp_evaluate, q, data, mode,
          if (mode == "staged") basis else NULL)
}

gp_basis <- function(data) {
    .Call(C_rkgp_basis, data)
}
