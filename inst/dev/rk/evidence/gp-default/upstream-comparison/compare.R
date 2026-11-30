# Fixed-point evaluation only: chains=0 creates the model/data evaluator.
# Never invoke constrain_pars(), which unconditionally runs generated quantities
# in the installed rstan version and has no include_gqs=false option.
args <- commandArgs(trailingOnly=TRUE)
stopifnot(length(args)==2L)
out <- normalizePath(args[[1]])
model_path <- normalizePath(args[[2]])
source(file.path(dirname(out),'stan_data.R'))
source(file.path(dirname(out),'reference.R'))
suppressPackageStartupMessages(library(rstan))
record <- jsonlite::read_json(file.path(out,'compiled-points.json'),simplifyVector=FALSE)
model <- readRDS(model_path)
cpp_lines <- strsplit(model@model_cpp$model_cppcode,'\n',fixed=TRUE)[[1]]
writeLines(cpp_lines,file.path(out,'upstream-generated.cpp'))
all_results <- list()
for (group in record$groups) {
  d <- lapply(group$data, function(x) if(is.list(x))unlist(x,use.names=FALSE) else x)
  # JSON empty arrays become NULL after unlist; canonicalize typed empties.
  for (name in c('cases','case_times','breakpoints')) d[[name]] <- as.integer(d[[name]])
  for (name in c('generation_pmf','reporting_pmf')) d[[name]] <- as.numeric(d[[name]])
  d$rho_upper <- as.numeric(d$rho_upper); d$rho_lower <- as.numeric(d$rho_lower)
  stan_data <- primary_gp_stan_data(d)
  evaluator <- rstan::sampling(model, data=stan_data, chains=0, refresh=0)
  stopifnot(length(evaluator@sim$samples) == 0L)
  results <- list()
  q_original <- as.numeric(unlist(group$points[[1]]$q))
  map_parameters <- function(q) {
    pars <- primary_gp_stan_parameters(q,d)
    pars$day_of_week_simplex <- as.array(pars$day_of_week_simplex)
    pars$bp_effects <- as.array(pars$bp_effects)
    pars$eta <- as.array(pars$eta)
    as.numeric(rstan::unconstrain_pars(evaluator,pars))
  }
  u_original <- map_parameters(q_original)
  rk_to_stan <- vapply(seq_along(q_original),function(k) {
    changed <- q_original
    changed[k] <- changed[k]+0.125
    delta <- map_parameters(changed)-u_original
    position <- which.max(abs(delta))
    expected <- numeric(length(q_original)); expected[position] <- 0.125
    stopifnot(max(abs(delta-expected)) < 1e-8)
    position
  },integer(1))
  stopifnot(identical(sort(rk_to_stan),seq_along(q_original)))
  q_names <- c('log_R_mean','initial_infections',
    if(d$bp_n>0)c('log_bp_sd',paste0('bp_effects[',seq_len(d$bp_n),']')),
    if(d$gp_on)c('log_alpha','rho_coordinate',paste0('eta[',seq_len(d$gp_M),']')))
  stopifnot(length(q_names)==length(q_original))
  for (point in group$points) {
    q <- as.numeric(unlist(point$q))
    pars <- primary_gp_stan_parameters(q,d)
    # The mapper's scalar 1 has dimension (); Stan's simplex[1] requires (1).
    pars$day_of_week_simplex <- as.array(pars$day_of_week_simplex)
    pars$bp_effects <- as.array(pars$bp_effects)
    pars$eta <- as.array(pars$eta)
    before <- serialize(list(q,d,pars),NULL)
    u_mapped <- as.numeric(rstan::unconstrain_pars(evaluator,pars))
    stopifnot(length(u_mapped)==length(q))
    map_error <- max(abs(u_mapped[rk_to_stan]-q))
    # Finite bounded inverse loses digits in the tails. Validate the inferred
    # one-to-one permutation, then evaluate both implementations at identical
    # unconstrained inputs rather than perturbing one by an inverse round trip.
    u <- numeric(length(q)); u[rk_to_stan] <- q
    lp <- rstan::log_prob(evaluator,u,adjust_transform=TRUE)
    raw_grad <- as.numeric(rstan::grad_log_prob(evaluator,u,adjust_transform=TRUE))
    grad <- raw_grad[rk_to_stan]
    stopifnot(identical(before,serialize(list(q,d,pars),NULL)))
    compiled_grad <- as.numeric(unlist(point$compiled$gradient))
    compiled_value <- as.numeric(point$compiled$value)
    oracle <- primary_rt_delay_reference(q,d)
    result <- list(point=point$point,q=q,q_names=q_names,unconstrained=u,rk_to_stan=rk_to_stan,mapping_abs_error=map_error,
                   stan_value=as.numeric(lp),compiled_value=compiled_value,
                   manual_R_value=oracle$log_density,
                   stan_minus_compiled=as.numeric(lp)-compiled_value,
                   compiled_minus_manual_R=compiled_value-oracle$log_density,
                   stan_gradient_raw_order=raw_grad,stan_gradient=grad,compiled_gradient=compiled_grad,
                   gradient_difference=grad-compiled_grad,
                   gradient_max_abs_error=max(abs(grad-compiled_grad)),
                   gradient_max_scaled_error=max(abs(grad-compiled_grad)/(1+abs(grad))))
    stopifnot(all(is.finite(grad)),is.finite(lp),map_error<1e-8)
    results[[length(results)+1L]] <- result
  }
  offsets <- vapply(results,function(x)x$stan_minus_compiled,numeric(1))
  # This installed StanHeaders lognormal_lpdf retains -0.5*log(2*pi)
  # even with propto=true (prim/prob/lognormal_lpdf.hpp:72). normal_lpdf
  # drops it. The scale of bp effects is active, so its log(sd) is retained.
  expected_offset <- 0.5*log(2*pi) + log(d$rt_sdlog) + log(d$initial_sd) +
    d$obs_weight*sum(lgamma(d$cases+1))
  if(d$bp_n>0) expected_offset <- expected_offset +
    (d$bp_n+1)*0.5*log(2*pi) + log(d$bp_prior_sd)
  # params_lp uses local_scalar_t__ for p1/p2, promoting data hyperparameters
  # with the active params argument. Thus Stan retains both GP log(sd) terms.
  # normal(alpha) and std_normal(eta) omit their Gaussian constants; lognormal
  # rho retains its Gaussian constant in this installed StanHeaders version.
  if(d$gp_on) expected_offset <- expected_offset +
    (d$gp_M+1)*0.5*log(2*pi)
  comparison <- list(name=group$name,sampler_chains=0L,
                     observation_count=length(d$cases),observed_window=d$n_centre,
                     expected_stan_minus_compiled=expected_offset,
                     constant_offset_max_error=max(abs(offsets-expected_offset)),
                     density_difference_max_error=max(abs(offsets-offsets[1])),
                     points=results)
  all_results[[length(all_results)+1L]] <- comparison
  cat(group$name,': mapping=',max(vapply(results,function(x)x$mapping_abs_error,numeric(1))),
      ' density-difference=',comparison$density_difference_max_error,
      ' constant-error=',comparison$constant_offset_max_error,
      ' gradient=',max(vapply(results,function(x)x$gradient_max_abs_error,numeric(1))),'\n')
}
points <- unlist(lapply(all_results,function(x)x$points),recursive=FALSE)
summary <- list(fixtures=length(all_results),points=length(points),
  mapping_max_abs_error=max(vapply(points,function(x)x$mapping_abs_error,numeric(1))),
  density_difference_max_error=max(vapply(all_results,function(x)x$density_difference_max_error,numeric(1))),
  omitted_constant_max_error=max(vapply(all_results,function(x)x$constant_offset_max_error,numeric(1))),
  compiled_manual_R_max_error=max(abs(vapply(points,function(x)x$compiled_minus_manual_R,numeric(1)))),
  gradient_max_abs_error=max(vapply(points,function(x)x$gradient_max_abs_error,numeric(1))),
  gradient_max_scaled_error=max(vapply(points,function(x)x$gradient_max_scaled_error,numeric(1))))
output <- list(reference_commit=record$reference_commit,reference_model=model_path,
  reference_model_md5=unname(tools::md5sum(model_path)),sampler_chains=0L,
  method='rstan::sampling(chains=0) creates evaluator without chains or fits; unconstrain_pars/log_prob/grad_log_prob fixed points only',
  mapper_normalization='Finite-bound inverse roundtrip and perturbation residuals must be <1e-8 (conditioning near tails); Stan is evaluated at the original exact RK q under the independently verified permutation. day_of_week_simplex, bp_effects and eta use as.array for singleton vector dimensions; RK-to-Stan coordinate permutation verified independently by coordinate perturbations of unconstrain_pars',
  transformed_output='Not run: installed rstan::constrain_pars forwards write_array with generated quantities enabled and exposes no include_gqs=false switch. Avoided known upstream GQ dimension/one-day failures.',
  gradient_semantics='Stan R_to_r uses implicit-root derivative at final iterate; ordinary Enzyme differentiates finite Newton primal. Both gradients reported without substitution.',
  rstan=as.character(packageVersion('rstan')),StanHeaders=as.character(packageVersion('StanHeaders')),
  artifacts=record$artifacts,summary=summary,groups=all_results)
jsonlite::write_json(output,file.path(out,'results.json'),pretty=TRUE,auto_unbox=TRUE,digits=17)
print(summary)
stopifnot(summary$density_difference_max_error<1e-9,summary$omitted_constant_max_error<1e-9,
          summary$compiled_manual_R_max_error<1e-9)
cat('PASS fixed-point density differences, normalization constants and coordinates; gradient differences recorded; no chains run\n')
