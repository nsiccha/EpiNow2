# The observation inputs added in 0.0.4, at the values that switch their
# components off. A data list that leaves one out gets this value, so data
# written for 0.0.3 evaluate the same model as before.
observation_defaults <- function(data) {
    defaults <- list(params_lower = numeric(0), params_upper = numeric(0),
                     prior_dist = integer(0), prior_dist_params = numeric(0),
                     overdispersion_index = 0L, week_effect = 1L,
                     obs_scale = FALSE, fraction_observed = 1,
                     fraction_index = 0L)
    for (name in names(defaults))
        if (is.null(data[[name]])) data[[name]] <- defaults[[name]]
    if (is.null(data[["day_of_week"]]) && !is.null(data[["n_time"]]))
        data[["day_of_week"]] <- rep(1L, data[["n_time"]])
    data
}

gp_evaluate <- function(q, data, mode = c("full", "staged"), basis = NULL) {
    mode <- match.arg(mode)
    .Call(C_rkgp_evaluate, q, observation_defaults(data), mode,
          if (mode == "staged") basis else NULL)
}

gp_basis <- function(data) {
    .Call(C_rkgp_basis, data)
}
