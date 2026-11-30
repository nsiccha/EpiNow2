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
primary_rt_delay_reference <- function(q, d) {
  stopifnot(d$bp_n >= 0, length(q) == (if (d$bp_n > 0) 3L+d$bp_n else 2L) + (if(d$gp_on)2L+d$gp_M else 0L),
            length(d$breakpoints) == d$n_time, d$n_centre >= 1,
            d$n_centre <= d$n_time, all(d$breakpoints >= 1),
            all(d$breakpoints <= d$bp_n + 1), d$seeding_time >= 1,
            length(d$generation_pmf) >= 2, d$generation_pmf[1] == 0,
            sum(d$generation_pmf) > 0, all(d$generation_pmf >= 0),
            length(d$cases) == length(d$case_times), all(d$cases >= 0),
            all(d$case_times >= 1), all(d$case_times <= d$n_centre),
            all(d$reporting_pmf >= 0), length(d$reporting_pmf) == 0 ||
              abs(sum(d$reporting_pmf)-1) < 1e-12)
  effects <- if (d$bp_n) q[3+seq_len(d$bp_n)] else numeric()
  levels <- c(0,cumsum(effects))
  log_R <- q[1] + levels[d$breakpoints]
  if (d$bp_n) log_R <- log_R - mean(levels[head(d$breakpoints,d$n_centre)])
  gp_offset <- if(d$bp_n)3L+d$bp_n else 2L
  gp_noise_time <- if(d$gp_stationary)d$n_time else d$n_time-1L
  gp_dimension <- if(d$gp_on) { if(d$gp_future_fixed)gp_noise_time-(d$n_time-d$n_centre)+d$gp_fixed_from else gp_noise_time } else 0L
  gp_alpha <- if(d$gp_on)exp(q[gp_offset+1]) else 0
  gp_rho <- if(d$gp_on) {
    if(is.finite(d$rho_upper)) d$rho_lower+(d$rho_upper-d$rho_lower)*plogis(q[gp_offset+2]) else d$rho_lower+exp(q[gp_offset+2])
  } else 1
  gp_rho_log_jacobian <- if(d$gp_on) {
    if(is.finite(d$rho_upper)) log(d$rho_upper-d$rho_lower)+dlogis(q[gp_offset+2],log=TRUE) else q[gp_offset+2]
  } else 0
  gp_path <- numeric(d$n_time)
  gp_x <- gp_spectral <- gp_noise <- numeric()
  gp_log_jacobian <- gp_log_prior <- 0
  if(d$gp_on) {
    stopifnot(gp_dimension>=2,d$gp_M>=1,d$gp_L>0)
    gp_x <- seq_len(gp_dimension)
    gp_x <- 2*(gp_x-mean(gp_x))/(max(gp_x)-1)
    rho <- 2*gp_rho/max(gp_dimension-1,1)
    indices <- (pi/(2*d$gp_L)*seq_len(d$gp_M))^2
    gp_spectral <- 2*gp_alpha*(sqrt(3)/rho)^1.5/(3/rho^2+indices)
    PHI <- sin(outer(pi/(2*d$gp_L)*(gp_x+d$gp_L),seq_len(d$gp_M)))/sqrt(d$gp_L)
    eta <- q[gp_offset+2+seq_len(d$gp_M)]
    gp_noise <- as.vector(PHI %*% (gp_spectral*eta))
    raw_path <- if(d$gp_stationary)gp_noise else c(0,cumsum(gp_noise))
    gp_path <- raw_path[pmin(seq_len(d$n_time),length(raw_path))]
    log_R <- log_R + gp_path
    if(!d$gp_stationary) log_R <- log_R-mean(head(gp_path,d$n_centre))
    gp_log_jacobian <- q[gp_offset+1]+gp_rho_log_jacobian
    gp_log_prior <- dnorm(gp_alpha,d$alpha_prior_mean,d$alpha_prior_sd,log=TRUE)+
      dlnorm(gp_rho,d$rho_prior_meanlog,d$rho_prior_sdlog,log=TRUE)+sum(dnorm(eta,log=TRUE))+gp_log_jacobian
  }
  R <- exp(log_R)
  gt <- rev(c(0, d$generation_pmf[-1]/sum(d$generation_pmf[-1])))
  growth <- growth_reference(R[1],gt,d$growth_tolerance,d$growth_max_steps)
  infections <- numeric(d$seeding_time + d$n_time)
  infections[1] <- exp(q[2] - growth*d$seeding_time)
  if (d$seeding_time > 1) for (t in 2:d$seeding_time)
    infections[t] <- infections[t-1]*exp(growth)
  for (day in seq_len(d$n_time)) {
    t <- day+d$seeding_time
    inds <- seq.int(max(1,t-length(gt)+1),t)
    infections[t] <- R[day]*sum(infections[inds]*tail(gt,length(inds)))
  }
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
  initial_rt_log_prior <- dlnorm(R[1],d$rt_meanlog,d$rt_sdlog,log=TRUE)
  relative_logjac <- log(R[1])-q[1]
  positive_logjac <- q[1] + if(d$bp_n) q[3] else 0
  bp_prior <- if(d$bp_n) dnorm(exp(q[3]),0,d$bp_prior_sd,log=TRUE) +
    sum(dnorm(effects,0,exp(q[3]),log=TRUE)) else 0
  log_prior <- gp_log_prior+initial_rt_log_prior+relative_logjac+positive_logjac+bp_prior+
    dnorm(q[2],initial_guess,d$initial_sd,log=TRUE)
  log_lik <- d$obs_weight*dpois(d$cases,reports[d$case_times],log=TRUE)
  list(log_density=log_prior+sum(log_lik),log_prior=log_prior,log_lik=log_lik,
       R=R,log_R=log_R,breakpoint_levels=levels,growth=growth,
       initial_guess=initial_guess,gt_rev_pmf=gt,infections=infections,reports=reports,
       gp_x=gp_x,gp_spectral=gp_spectral,gp_noise=gp_noise,gp_alpha=gp_alpha,
       gp_rho=gp_rho,gp_log_prior=gp_log_prior,gp_log_jacobian=gp_log_jacobian,
       gp_path=gp_path,gp_rho_log_jacobian=gp_rho_log_jacobian,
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
   x$q <- unlist(x$q); x$expected <- x$gradient_fd <- NULL
   x$data$gp_stationary <- TRUE; x$data$rho_lower <- 0; x$data$rho_upper <- Inf
   x
 })
 d <- inputs[[1]]$data; q <- inputs[[1]]$q
 bounded <- modifyList(d,list(gp_stationary=FALSE,rho_lower=0,rho_upper=60))
 bq <- q; bq[7] <- qlogis(5/60)
 default_d <- modifyList(bounded,list(alpha_prior_sd=.01,
   rho_prior_meanlog=log(21)-.5*log1p((7/21)^2),rho_prior_sdlog=sqrt(log1p((7/21)^2))))
 default_q <- bq; default_q[6] <- log(.015);default_q[7] <- qlogis(21/60)
 changed <- bq;changed[7] <- qlogis((5-2)/(35-2))
 upper <- lower <- midpoint <- bq;upper[7] <- 12;lower[7] <- -12;midpoint[7] <- 0
 inputs <- c(inputs,list(
  list(name='nonstationary_bounded60',q=bq,data=bounded),
  list(name='default_GP_prior_settings',q=default_q,data=default_d),
  list(name='stationary_bounded',q=bq,data=modifyList(bounded,list(gp_stationary=TRUE))),
  list(name='nonstationary_unbounded',q=q,data=modifyList(d,list(gp_stationary=FALSE))),
  list(name='nonstationary_hold',q=bq,data=modifyList(bounded,list(gp_future_fixed=TRUE))),
  list(name='nonstationary_extended_hold',q=bq,data=modifyList(bounded,list(gp_future_fixed=TRUE,n_time=30L,breakpoints=c(d$breakpoints,rep(3L,15))))),
  list(name='changed_bounds',q=changed,data=modifyList(bounded,list(rho_lower=2,rho_upper=35))),
  list(name='bounded_upper_tail',q=upper,data=bounded),
  list(name='bounded_lower_tail',q=lower,data=bounded),
  list(name='nonstationary_no_breakpoints',q=c(bq[1:2],bq[-(1:5)]),data=modifyList(bounded,list(bp_n=0L,breakpoints=rep(1L,15)))),
  list(name='nonstationary_empty_cases',q=bq,data=modifyList(bounded,list(cases=integer(),case_times=integer()))),
  list(name='GP_off_nonstationary_bounded',q=q[1:5],data=modifyList(bounded,list(gp_on=FALSE))),
  list(name='bounded_exact_midpoint',q=midpoint,data=bounded)
 ))
 fixtures <- lapply(inputs,function(x) {
   x$expected <- primary_rt_delay_reference(x$q,x$data)
   step <- 1e-6
   x$gradient_fd <- vapply(seq_along(x$q),function(j) {
     up <- down <- x$q;up[j] <- up[j]+step;down[j] <- down[j]-step
     (primary_rt_delay_reference(up,x$data)$log_density-primary_rt_delay_reference(down,x$data)$log_density)/(2*step)
   },numeric(1));x
 })
 stopifnot(max(abs(fixtures[[15]]$expected$R-fixtures[[16]]$expected$R[1:15]))<1e-14,
   abs(mean(fixtures[[11]]$expected$log_R[1:12])-bq[1])<1e-14,
   fixtures[[11]]$expected$gp_path[1]==0)
 jsonlite::write_json(list(source_commit='5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c',reference_kind='independent deterministic matrix-based R oracle; no fits/chains; infinity bounds serialized as Inf strings',fixtures=fixtures),commandArgs(trailingOnly=TRUE)[1],pretty=TRUE,auto_unbox=TRUE,digits=17)
 print(vapply(fixtures,function(x)x$expected$log_density,numeric(1)))
}
