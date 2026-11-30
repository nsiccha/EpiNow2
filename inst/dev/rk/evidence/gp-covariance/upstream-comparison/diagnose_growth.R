# Diagnostic only. No production derivative is implemented or replaced.
# Reconstruct the observed gradient discrepancy from scalar finite differences
# and the existing upstream implicit-root sensitivity formula.
args <- commandArgs(trailingOnly=TRUE)
out <- normalizePath(args[[1]])
source(file.path(dirname(out),'reference.R'))
reference <- jsonlite::read_json(file.path(out,'results.json'),simplifyVector=FALSE)
compiled <- jsonlite::read_json(file.path(out,'compiled-points.json'),simplifyVector=FALSE)
results <- list()
for (index in seq_along(reference$groups)) {
  group <- reference$groups[[index]]
  d <- lapply(compiled$groups[[index]]$data,function(x)if(is.list(x))unlist(x,use.names=FALSE)else x)
  for(name in c('cases','case_times','breakpoints'))d[[name]]<-as.integer(d[[name]])
  for(name in c('generation_pmf','reporting_pmf'))d[[name]]<-as.numeric(d[[name]])
  d$rho_upper <- as.numeric(d$rho_upper); d$rho_lower <- as.numeric(d$rho_lower)
  for (point in group$points) {
    q <- as.numeric(unlist(point$q))
    model <- primary_rt_delay_reference(q,d)
    pmf <- rev(model$gt_rev_pmf)
    lag <- seq_along(pmf)-1L
    weights <- pmf*exp(-model$growth*lag)
    implicit_dgrowth_dlogR <- sum(weights)/sum(weights*lag)
    # Independent diagnostic chain through initial GP-dependent log R.
    # Central differences here attribute discrepancies only; no derivative
    # implementation or model code is replaced.
    direction_step <- 1e-5
    dlogR_dq <- vapply(seq_along(q),function(j) {
      up <- down <- q
      up[j] <- up[j]+direction_step; down[j] <- down[j]-direction_step
      (primary_rt_delay_reference(up,d)$log_R[1] -
       primary_rt_delay_reference(down,d)$log_R[1])/(2*direction_step)
    },numeric(1))
    # Bind only the scalar growth intermediate inside an isolated copy of the
    # independent R oracle. This is a diagnostic cut, not a derivative rule.
    density_at_growth <- function(growth) {
      isolated <- primary_rt_delay_reference
      cut <- new.env(parent=environment(isolated))
      cut$growth_reference <- function(...) growth
      environment(isolated) <- cut
      isolated(q,d)$log_density
    }
    actual_difference <- as.numeric(unlist(point$gradient_difference))
    checks <- lapply(c(1e-4,1e-5,1e-6),function(h) {
      finite_dgrowth_dlogR <- (
        growth_reference(model$R[1]*exp(h),model$gt_rev_pmf,d$growth_tolerance,d$growth_max_steps)-
        growth_reference(model$R[1]*exp(-h),model$gt_rev_pmf,d$growth_tolerance,d$growth_max_steps))/(2*h)
      dtarget_dgrowth <- (density_at_growth(model$growth+h)-density_at_growth(model$growth-h))/(2*h)
      predicted <- dtarget_dgrowth*(implicit_dgrowth_dlogR-finite_dgrowth_dlogR)*dlogR_dq
      list(step=h,finite_dgrowth_dlogR=finite_dgrowth_dlogR,dtarget_dgrowth=dtarget_dgrowth,
           predicted_stan_minus_enzyme=predicted,residual=actual_difference-predicted,
           max_abs_residual=max(abs(actual_difference-predicted)))
    })
    results[[length(results)+1L]] <- list(fixture=group$name,point=point$point,
      implicit_dgrowth_dlogR=implicit_dgrowth_dlogR,initial_logR_q_direction=dlogR_dq,
      observed_stan_minus_enzyme=actual_difference,finite_difference_checks=checks)
  }
}
# The middle step balances cancellation and truncation in these scalar checks.
residual <- max(vapply(results,function(x)x$finite_difference_checks[[2]]$max_abs_residual,numeric(1)))
output <- list(kind='Diagnostic attribution only; no production derivative substitutions',
  upstream_formula='dr/dlogR = S0/S1 at the final Newton iterate, from R_to_r.hpp',
  discrepancy_identity='(d target/d growth) * (implicit dr/dlogR - finite-Newton dr/dlogR) * dlogR[1]/dq',
  points=length(results),step_used_for_residual=1e-5,max_abs_residual=residual,results=results)
jsonlite::write_json(output,file.path(out,'growth-discrepancy.json'),pretty=TRUE,auto_unbox=TRUE,digits=17)
stopifnot(residual<5e-7)
cat('Attributed all',length(results),'gradient differences to finite-Newton versus implicit growth sensitivity; maximum residual',residual,'\n')
