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
  stopifnot(d$bp_n >= 0, length(q) == if (d$bp_n > 0) 3L+d$bp_n else 2L,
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
  log_prior <- initial_rt_log_prior+relative_logjac+positive_logjac+bp_prior+
    dnorm(q[2],initial_guess,d$initial_sd,log=TRUE)
  log_lik <- d$obs_weight*dpois(d$cases,reports[d$case_times],log=TRUE)
  list(log_density=log_prior+sum(log_lik),log_prior=log_prior,log_lik=log_lik,
       R=R,log_R=log_R,breakpoint_levels=levels,growth=growth,
       initial_guess=initial_guess,gt_rev_pmf=gt,infections=infections,reports=reports,
       reporting_rev_pmf=rev(d$reporting_pmf),initial_rt_log_prior=initial_rt_log_prior,
       initial_rt_relative_log_jacobian=relative_logjac,
       positive_log_jacobian=positive_logjac,breakpoint_log_prior=bp_prior)
}
rt_delay_fixture <- function() list(
 n_time=15L,n_centre=12L,seeding_time=3L,
 cases=c(9L,12L,12L,13L,13L,15L,16L,16L,18L,19L,20L,22L),case_times=seq_len(12L),
 generation_pmf=c(0,.2,.5,.3),rt_meanlog=log(1.1),rt_sdlog=.4,initial_sd=2,
 initial_window=7L,growth_tolerance=1e-3,growth_max_steps=100L,obs_weight=1,
 bp_n=2L,breakpoints=c(rep(1L,4),rep(2L,4),rep(3L,7)),
 reporting_pmf=c(.2,.5,.3),bp_prior_sd=.1)
if (sys.nframe()==0L) {
 d <- rt_delay_fixture(); q <- c(log(1.15),log(10),log(.15),.12,-.2)
 fixture_inputs <- list(
  list(name='two_breakpoints',q=q,data=d),
  list(name='changed_coordinates',q=c(log(.8),log(18),log(.3),-.1,.25),data=d),
  list(name='extended_horizon',q=q,data=modifyList(d,list(n_time=27L,breakpoints=c(d$breakpoints,rep(3L,12))))),
  list(name='zero_breakpoints',q=q[1:2],data=modifyList(d,list(bp_n=0L,breakpoints=rep(1L,15)))),
  list(name='no_reporting_delay',q=q,data=modifyList(d,list(reporting_pmf=numeric()))),
  list(name='lag_zero_only',q=q,data=modifyList(d,list(reporting_pmf=1))),
  list(name='one_day',q=c(log(.7),log(4)),data=modifyList(d,list(n_time=1L,n_centre=1L,seeding_time=1L,cases=0L,case_times=1L,bp_n=0L,breakpoints=1L,reporting_pmf=c(.2,.1,.3,.4)))),
  list(name='empty_cases',q=q,data=modifyList(d,list(cases=integer(),case_times=integer()))),
  list(name='one_breakpoint_short_seed',q=c(log(1.05),log(3),log(.2),.1),data=modifyList(d,list(n_time=5L,n_centre=3L,seeding_time=1L,cases=c(1L,3L),case_times=c(1L,3L),bp_n=1L,breakpoints=c(1L,1L,2L,2L,2L),generation_pmf=c(0,.1,.2,.3,.4),reporting_pmf=c(.1,.1,.2,.2,.1,.3))))
 )
 fixtures <- lapply(fixture_inputs,function(x) {
  x$expected <- primary_rt_delay_reference(x$q,x$data)
  eps <- 1e-6
  x$gradient_fd <- vapply(seq_along(x$q),function(j) {
   a <- b <- x$q; a[j] <- a[j]+eps; b[j] <- b[j]-eps
   (primary_rt_delay_reference(a,x$data)$log_density-primary_rt_delay_reference(b,x$data)$log_density)/(2*eps)
  },numeric(1)); x
 })
 stopifnot(max(abs(fixtures[[1]]$expected$R-fixtures[[3]]$expected$R[1:15]))==0,
           abs(mean(fixtures[[1]]$expected$log_R[1:12])-q[1])<1e-14,
           max(abs(fixtures[[5]]$expected$reports-fixtures[[6]]$expected$reports))==0)
 args <- commandArgs(trailingOnly=TRUE)
 jsonlite::write_json(list(source_commit='5f089a4da983c0d35b0b2ca3ea04f01c1231dd6c',reference_kind='independent deterministic R equations; finite differences diagnostic only',fixtures=fixtures),args[1],pretty=TRUE,auto_unbox=TRUE,digits=17)
 print(vapply(fixtures,function(x)x$expected$log_density,numeric(1)))
}
