# Deterministic manual R oracle; no sampler/model fit is invoked.
# EpiNow2 main 5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c, MIT EpiForecasts.
# Newton growth solver upstream derives from Apache2 CDCgov/Rt-without-renewal.
growth_reference <- function(R, gt_rev_pmf, tolerance, max_steps) {
  lag <- seq_along(gt_rev_pmf) - 1L
  pmf <- rev(gt_rev_pmf)
  mean_gt <- sum(pmf * lag)
  r <- max((R - 1) / (R * mean_gt), -1)
  step <- tolerance + 1
  iterations <- 0L
  while (iterations < max_steps && abs(step) > tolerance) {
    weighted <- pmf * exp(-r * lag)
    step <- (R * sum(weighted) - 1) / (-R * sum(weighted * lag))
    r <- r - step
    iterations <- iterations + 1L
  }
  r
}
# Stan's per-element transform for vector<lower = L, upper = U>.
bounded_value <- function(u, lower, upper) {
  if (is.finite(lower) && is.finite(upper)) lower + (upper - lower) * plogis(u)
  else if (is.finite(lower)) lower + exp(u)
  else if (is.finite(upper)) upper - exp(u)
  else u
}
bounded_log_jacobian <- function(u, lower, upper) {
  if (is.finite(lower) && is.finite(upper)) log(upper - lower) + dlogis(u, log = TRUE)
  else if (is.finite(lower) || is.finite(upper)) u
  else 0
}
# Upstream's prior families: 0 lognormal, 1 gamma (shape, rate), 2 normal.
prior_log_density <- function(x, dist, a, b) {
  switch(as.character(dist),
    "0" = dlnorm(x, a, b, log = TRUE),
    "1" = dgamma(x, shape = a, rate = b, log = TRUE),
    "2" = dnorm(x, a, b, log = TRUE),
    stop("dist must be 0, 1 or 2")
  )
}
# The GP's alpha and rho: estimated (one coordinate each, in that order, with
# bounds and a prior family) or fixed at alpha_value / rho_value. Older data
# carry neither setting: both estimated, alpha half-normal and rho lognormal.
gp_hyper_settings <- function(d) {
  setting <- function(name, default) if (is.null(d[[name]])) default else d[[name]]
  list(alpha_estimated = isTRUE(as.logical(setting("alpha_estimated", TRUE))),
    rho_estimated = isTRUE(as.logical(setting("rho_estimated", TRUE))),
    alpha_lower = setting("alpha_lower", 0), alpha_upper = as.numeric(setting("alpha_upper", Inf)),
    alpha_prior_dist = setting("alpha_prior_dist", 2L), rho_prior_dist = setting("rho_prior_dist", 0L),
    alpha_value = setting("alpha_value", 0), rho_value = setting("rho_value", 0))
}
# The kernel as upstream's gp_type (0 SE, 1 periodic, 2 Matérn) and nu;
# older data choose with gp_squared_exponential (else the Matérn 3/2).
gp_kernel <- function(d) {
  list(type = if (!is.null(d$gp_type)) as.integer(d$gp_type) else
      if (isTRUE(as.logical(d$gp_squared_exponential))) 0L else 2L,
    nu = if (!is.null(d$nu)) as.numeric(d$nu) else 1.5)
}
gp_basis_count <- function(d) {
  if (gp_kernel(d)$type == 1L) 2L * d$gp_M else d$gp_M
}
gp_coordinates <- function(d) {
  h <- gp_hyper_settings(d)
  if (d$gp_on) h$alpha_estimated + h$rho_estimated + gp_basis_count(d) else 0L
}
primary_rt_delay_reference <- function(q, d) {
  # Back-calculation (upstream estimate_r = 0) has no R_mean or
  # initial_infections coordinates, no Rt and no renewal: the infections are
  # deconvolve_infections' from shifted_cases and the GP noise.
  backcalc <- identical(as.integer(d$estimate_r), 0L)
  rt_n <- if (backcalc) 0L else 2L
  # Upstream removes day-zero generation mass and normalises the remainder.
  stopifnot(d$bp_n >= 0, length(q) == rt_n + (if (d$bp_n > 0) 1L+d$bp_n else 0L) + gp_coordinates(d),
            d$bp_n == 0 || length(d$breakpoints) == d$n_time,
            d$n_centre >= 1, d$n_centre <= d$n_time,
            d$bp_n == 0 || all(d$breakpoints >= 1),
            d$bp_n == 0 || all(d$breakpoints <= d$bp_n + 1),
            d$seeding_time >= 1,
            length(d$generation_pmf) >= 2,
            sum(d$generation_pmf[-1]) > 0, all(d$generation_pmf >= 0),
            length(d$cases) == length(d$case_times), all(d$cases >= 0),
            all(d$case_times >= 1), all(d$case_times <= d$n_centre),
            all(d$reporting_pmf >= 0), length(d$reporting_pmf) == 0 ||
              abs(sum(d$reporting_pmf)-1) < 1e-12)
  effects <- if (d$bp_n) q[rt_n+1+seq_len(d$bp_n)] else numeric()
  levels <- c(0,cumsum(effects))
  log_R <- if (backcalc) numeric() else q[1] +
    if (d$bp_n) levels[d$breakpoints] else rep(0, d$n_time)
  if (d$bp_n && !backcalc) log_R <- log_R - mean(levels[head(d$breakpoints,d$n_centre)])
  gp_offset <- rt_n + if(d$bp_n)1L+d$bp_n else 0L
  # Upstream setup_noise: back-calculation's noise covers every day.
  gp_noise_time <- if (backcalc) d$seeding_time+d$n_time else if(d$gp_stationary)d$n_time else d$n_time-1L
  gp_dimension <- if(d$gp_on) { if(d$gp_future_fixed)gp_noise_time-(d$n_time-d$n_centre)+d$gp_fixed_from else gp_noise_time } else 0L
  h <- gp_hyper_settings(d)
  u_alpha <- q[gp_offset+1]
  rho_at <- gp_offset+h$alpha_estimated+1
  eta_offset <- gp_offset+h$alpha_estimated+h$rho_estimated
  gp_alpha <- if(!d$gp_on) 0 else if (h$alpha_estimated) bounded_value(u_alpha, h$alpha_lower, h$alpha_upper) else h$alpha_value
  gp_rho <- if(!d$gp_on) 1 else if (h$rho_estimated) bounded_value(q[rho_at], d$rho_lower, as.numeric(d$rho_upper)) else h$rho_value
  gp_alpha_log_jacobian <- if(d$gp_on && h$alpha_estimated) bounded_log_jacobian(u_alpha, h$alpha_lower, h$alpha_upper) else 0
  gp_rho_log_jacobian <- if(d$gp_on && h$rho_estimated) bounded_log_jacobian(q[rho_at], d$rho_lower, as.numeric(d$rho_upper)) else 0
  gp_path <- numeric(d$n_time)
  gp_x <- gp_spectral <- gp_noise <- numeric()
  gp_log_jacobian <- gp_log_prior <- 0
  if(d$gp_on) {
    stopifnot(gp_dimension>=2,d$gp_M>=1,d$gp_L>0)
    gp_x <- seq_len(gp_dimension)
    gp_x <- 2*(gp_x-mean(gp_x))/(max(gp_x)-1)
    rho <- 2*gp_rho/max(gp_dimension-1,1)
    indices <- (pi/(2*d$gp_L)*seq_len(d$gp_M))^2
    kernel <- gp_kernel(d)
    gp_spectral <- if (kernel$type == 0L) {
      gp_alpha*sqrt(sqrt(2*pi)*rho)*exp(-0.25*rho^2*indices)
    } else if (kernel$type == 1L) {
      rep(gp_alpha * sqrt(2 * besselI(1 / rho^2,
        seq_len(d$gp_M), expon.scaled = TRUE)), 2L)
    } else if (kernel$type == 2L && kernel$nu == 1.5) {
      2*gp_alpha*(sqrt(3)/rho)^1.5/(3/rho^2+indices)
    } else if (kernel$type == 2L && kernel$nu == 0.5) {
      gp_alpha*sqrt(2/(1/rho+rho*indices))
    } else if (kernel$type == 2L && kernel$nu == 2.5) {
      gp_alpha*sqrt(16*(sqrt(5)/rho)^5/(3*(5/rho^2+indices)^3))
    } else rep(NaN, d$gp_M)
    PHI <- if (kernel$type == 1L) {
      w0 <- if (is.null(d$w0)) 1 else d$w0
      angle <- outer(w0 * gp_x, seq_len(d$gp_M))
      cbind(cos(angle), sin(angle))
    } else sin(outer(pi/(2*d$gp_L)*(gp_x+d$gp_L),seq_len(d$gp_M)))/sqrt(d$gp_L)
    eta <- q[eta_offset+seq_len(gp_basis_count(d))]
    gp_noise <- as.vector(PHI %*% (gp_spectral*eta))
    raw_path <- if(d$gp_stationary)gp_noise else c(0,cumsum(gp_noise))
    gp_path <- raw_path[pmin(seq_len(d$n_time),length(raw_path))]
    if (!backcalc) {
      log_R <- log_R + gp_path
      if(!d$gp_stationary) log_R <- log_R-mean(head(gp_path,d$n_centre))
    }
    gp_log_jacobian <- gp_alpha_log_jacobian+gp_rho_log_jacobian
    gp_log_prior <- (if (h$alpha_estimated) prior_log_density(gp_alpha,h$alpha_prior_dist,d$alpha_prior_mean,d$alpha_prior_sd) else 0)+
      (if (h$rho_estimated) prior_log_density(gp_rho,h$rho_prior_dist,d$rho_prior_meanlog,d$rho_prior_sdlog) else 0)+
      sum(dnorm(eta,log=TRUE))+gp_log_jacobian
  }
  R <- exp(log_R)
  gt <- rev(c(0, d$generation_pmf[-1]/sum(d$generation_pmf[-1])))
  susceptible_margin <- Inf
  if (backcalc) {
    growth <- NA_real_
    days <- d$seeding_time + d$n_time
    stopifnot(length(d$shifted_cases) == days)
    noise <- exp(gp_noise)
    infections <- if (!d$gp_on) 1e-5 + d$shifted_cases else switch(
      as.character(d$backcalc_prior),
      "0" = 1e-5 + noise,
      "1" = 1e-5 + d$shifted_cases*noise,
      # A random walk from the first day: cumulative products of exp(noise).
      "2" = (1e-5 + d$shifted_cases[1]*noise[1])*cumprod(c(1, noise[-1])),
      rep(1e-5, days))
  } else {
    growth <- growth_reference(R[1],gt,d$growth_tolerance,d$growth_max_steps)
    infections <- numeric(d$seeding_time + d$n_time)
    infections[1] <- exp(q[2] - growth*d$seeding_time)
    # Later layers may divide the seed (upstream's obs_scale) before renewal.
    if (!is.null(d$seed_divisor)) infections[1] <- infections[1]/d$seed_divisor
    if (d$seeding_time > 1) for (t in 2:d$seeding_time)
      infections[t] <- infections[t-1]*exp(growth)
    # Susceptible depletion (upstream renewal_infections): on every day with
    # use_pop 2, and on the last future_time days with use_pop 1, the
    # susceptibles are max(pop_floor, pop - cumulative infections so far) and the
    # new infections susceptibles * max(0, 1 - exp(-R * infectiousness /
    # susceptibles)). pop_value is the population after any estimation.
    use_pop <- if (is.null(d$use_pop)) 0L else d$use_pop
    cumulative <- sum(infections[seq_len(d$seeding_time)])
    for (day in seq_len(d$n_time)) {
      t <- day+d$seeding_time
      inds <- seq.int(max(1,t-length(gt)+1),t)
      infectiousness <- sum(infections[inds]*tail(gt,length(inds)))
      if (use_pop == 2L || (use_pop == 1L && day > d$n_time - d$future_time)) {
        remaining <- d$pop_value - cumulative
        # Distance of the susceptibles' selection from its tie, for the record.
        susceptible_margin <- min(susceptible_margin, abs(remaining - d$pop_floor)/d$pop_value)
        susceptible <- max(d$pop_floor, remaining)
        # -expm1(-a) is upstream's 1 - exp(-a) without its cancellation at small
        # a, which would make the finite differences noisy for large pop.
        infections[t] <- susceptible*max(0, -expm1(-R[day]*infectiousness/susceptible))
      } else infections[t] <- R[day]*infectiousness
      cumulative <- cumulative + infections[t]
    }
  }
  # Upstream calculate_Rt(infections, seeding_time, gt_rev_pmf, 0), the R_adj
  # generated quantity: infections over 1e-5 plus the infectiousness.
  R_adj <- vapply(seq_len(d$n_time), function(day) {
    t <- day+d$seeding_time
    inds <- seq.int(max(1,t-length(gt)+1),t)
    infections[t]/(1e-5 + sum(infections[inds]*tail(gt,length(inds))))
  }, numeric(1))
  if (length(d$reporting_pmf)) {
    # Whole convolution followed by seed removal, independent of graph loop layout.
    full <- numeric(length(infections)+length(d$reporting_pmf)-1)
    for (lag in seq_along(d$reporting_pmf))
      full[seq_along(infections)+lag-1] <- full[seq_along(infections)+lag-1] +
        infections*d$reporting_pmf[lag]
    reports <- full[d$seeding_time+seq_len(d$n_time)]
  } else reports <- infections[d$seeding_time+seq_len(d$n_time)]
  initial_count <- min(length(d$cases), d$initial_window)
  initial_guess <- if (!initial_count) 0 else max(0,log(mean(head(d$cases,initial_count))))
  # Keep upstream corrected factors explicit in the oracle to catch Jacobian errors.
  # Back-calculation has no initial-Rt prior and skips rt_lp (the breakpoint
  # and initial-infection priors); bp_sd keeps its Jacobian.
  # Upstream's init_priors_lp: the R0 prior on R[1], family rt_prior_dist
  # (default lognormal) truncated to [rt_prior_lower, rt_prior_upper]; the
  # truncation's data-only normaliser is left out.
  rt_dist <- if (is.null(d$rt_prior_dist)) 0L else d$rt_prior_dist
  rt_lower <- if (is.null(d$rt_prior_lower)) 0 else d$rt_prior_lower
  rt_upper <- if (is.null(d$rt_prior_upper)) Inf else as.numeric(d$rt_prior_upper)
  initial_rt_log_prior <- if (backcalc) 0 else if (R[1] < rt_lower || R[1] > rt_upper) -Inf else
    prior_log_density(R[1],rt_dist,d$rt_meanlog,d$rt_sdlog)
  relative_logjac <- if (backcalc) 0 else log(R[1])-q[1]
  positive_logjac <- (if (backcalc) 0 else q[1]) + if(d$bp_n) q[rt_n+1] else 0
  bp_prior <- if(d$bp_n && !backcalc) dnorm(exp(q[rt_n+1]),0,d$bp_prior_sd,log=TRUE) +
    sum(dnorm(effects,0,exp(q[rt_n+1]),log=TRUE)) else 0
  initial_prior <- if (backcalc) 0 else dnorm(q[2],initial_guess,d$initial_sd,log=TRUE)
  log_prior <- gp_log_prior+initial_rt_log_prior+relative_logjac+positive_logjac+bp_prior+
    initial_prior
  log_lik <- d$obs_weight*dpois(d$cases,reports[d$case_times],log=TRUE)
  list(log_density=log_prior+sum(log_lik),log_prior=log_prior,log_lik=log_lik,
       R=R,log_R=log_R,breakpoint_levels=levels,growth=growth,
       initial_guess=initial_guess,gt_rev_pmf=gt,infections=infections,reports=reports,
       gp_x=gp_x,gp_spectral=gp_spectral,gp_noise=gp_noise,gp_alpha=gp_alpha,
       gp_rho=gp_rho,gp_log_prior=gp_log_prior,gp_log_jacobian=gp_log_jacobian,
       gp_path=gp_path,gp_rho_log_jacobian=gp_rho_log_jacobian,
       susceptible_margin=susceptible_margin,R_adj=R_adj,
       reporting_rev_pmf=rev(d$reporting_pmf),initial_rt_log_prior=initial_rt_log_prior,
       initial_rt_relative_log_jacobian=relative_logjac,
       positive_log_jacobian=positive_logjac,breakpoint_log_prior=bp_prior)
}
if(sys.nframe()==0L) {
 reference_dir <- dirname(normalizePath(sub('^--file=', '', grep('^--file=',commandArgs(),value=TRUE)[1])))
 previous <- jsonlite::read_json(file.path(reference_dir,'regression-inputs.json'),simplifyVector=FALSE)$fixtures
 inputs <- lapply(previous,function(x) {
   x$data <- lapply(x$data,function(y)if(is.list(y))unlist(y) else y)
   for(n in c("cases","case_times","generation_pmf","reporting_pmf","breakpoints")) x$data[[n]] <- as.numeric(unlist(x$data[[n]]))
   x$data$rho_upper <- as.numeric(x$data$rho_upper)
   x$q <- unlist(x$q); x$data$gp_squared_exponential <- FALSE
   x
 })
 lookup <- setNames(inputs,vapply(inputs,`[[`,character(1),'name'))
 additions <- lapply(c('stationary_matern32','default_GP_prior_settings','bounded_exact_midpoint',
  'one_basis_short_series','more_basis','nonstationary_hold','nonstationary_extended_hold',
  'changed_bounds','nonstationary_empty_cases','GP_off_nonstationary_bounded'),function(name) {
    x <- lookup[[name]];x$name <- paste0('SE_',name);x$data$gp_squared_exponential <- TRUE;x
 })
 long <- lookup[['default_GP_prior_settings']]
 long$name <- 'SE_length100_basis16';long$data$gp_squared_exponential <- TRUE
 long$data$n_time <- 100L;long$data$n_centre <- 80L;long$data$gp_M <- 16L
 long$data$cases <- round(20+4*sin(seq_len(80)/10));long$data$case_times <- seq_len(80)
 long$data$breakpoints <- c(rep(1L,27),rep(2L,27),rep(3L,46))
 long$q <- c(log(1.03),log(20),log(.15),.01,-.02,log(.015),qlogis(21/60),seq(-.2,.2,length.out=16))
 inputs <- c(inputs,additions,list(long))
 fixtures <- lapply(inputs,function(x) {
   x$expected <- primary_rt_delay_reference(x$q,x$data)
   # A fourth-order centered difference balances truncation and cancellation
   # in longer-series densities. This is a test oracle, never an AD rule.
   step <- 1e-4
   x$gradient_fd <- vapply(seq_along(x$q),function(j) {
     at <- function(delta) {
       changed <- x$q;changed[j] <- changed[j]+delta
       primary_rt_delay_reference(changed,x$data)$log_density
     }
     (at(-2*step)-8*at(-step)+8*at(step)-at(2*step))/(12*step)
   },numeric(1));x
 })
 jsonlite::write_json(list(source_commit='5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c',reference_kind='independent R matrix oracle; fixed points only; gradients use fourth-order centered differences with step1e-4',fixtures=fixtures),commandArgs(trailingOnly=TRUE)[1],pretty=TRUE,auto_unbox=TRUE,digits=17)
 cat('Generated',length(fixtures),'fixtures, including',length(additions)+1L,'SE configurations\n')
}
