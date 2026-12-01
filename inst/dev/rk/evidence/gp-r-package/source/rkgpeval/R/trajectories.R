gp_trajectories <- function(q, data) {
    .Call(C_rkgp_trajectories, q, observation_defaults(data))
}
