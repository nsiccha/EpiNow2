library(rstan)
library(jsonlite)
domain <- normalizePath("..")
args <- commandArgs(trailingOnly = TRUE)
source(file.path(domain,"fixed_rt_stan_data.R"))
reference_path <- if (length(args)) args[[1]] else
  file.path(domain, "../../../.cache/rk/reference-model.rds")
reference <- readRDS(reference_path)
dyn.load("bridge.so")
handles <- lapply(c(manual="manual.so",rkplusplus="rkplusplus.so"),function(x).Call("bench_open",normalizePath(x)))
f0 <- read_json(file.path(domain,"fixed_rt_fixture.json"),simplifyVector=TRUE)
pack <- function(d)as.double(c(d$n_time,d$n_observed,d$seeding_time,length(d$generation_pmf),length(d$cases),d$initial_window,d$growth_max_steps,d$growth_tolerance,d$rt_meanlog,d$rt_sdlog,d$initial_sd,d$obs_weight,d$generation_pmf,d$cases,d$case_times))
results <- list()
set.seed(20261130)
for (n in c(15L,100L,365L,1000L)) {
 d <- f0$data
 d$n_time <- d$n_observed <- n
 d$cases <- as.integer(10L+(seq_len(n)%%7L));d$case_times<-seq_len(n)
 data <- pack(d)
 sd <- primary_fixed_rt_stan_data(d)
 fit <- rstan::sampling(reference,data=sd,chains=0,seed=20261130,refresh=0)
 qs <- list(c(-0.02,log(10)),c(-0.005,log(20)),c(0.005,log(12)),c(0.02,log(8)))
 funcs <- list(stan=function(q)as.vector(rstan::grad_log_prob(fit,q,adjust_transform=TRUE)),manual=function(q).Call("bench_gradient",handles$manual,q,data),rkplusplus=function(q).Call("bench_gradient",handles$rkplusplus,q,data))
 parity <- lapply(qs,function(q){
  uq<-as.double(rstan::unconstrain_pars(fit,primary_fixed_rt_stan_parameters(q)))
  stopifnot(max(abs(uq-q))<1e-12)
  grads<-lapply(funcs,function(fn)fn(q));values<-c(stan=rstan::log_prob(fit,q,adjust_transform=TRUE),vapply(handles,function(h).Call("bench_value",h,q,data),numeric(1)))
  stopifnot(all(is.finite(unlist(grads))),max(abs(grads$manual-grads$rkplusplus)/(1+abs(grads$manual)))<1e-8)
  list(q=q,gradients=grads,values=values,stan_vs_rk_scaled=max(abs(grads$stan-grads$rkplusplus)/(1+abs(grads$stan))))
 })
 offsets<-vapply(parity,function(p)p$values['stan']-p$values['rkplusplus'],numeric(1))
 stopifnot(max(abs(offsets-offsets[1]))<1e-7)
 # Both implementations are checked against finite differences of their own primal;
 # the upstream implicit root and finite-Newton AD are reported separately.
 parity<-lapply(parity,function(p){q<-p$q;fd<-vapply(seq_along(q),function(j){hi<-lo<-q;hi[j]<-hi[j]+1e-6;lo[j]<-lo[j]-1e-6;(.Call("bench_value",handles$rkplusplus,hi,data)-.Call("bench_value",handles$rkplusplus,lo,data))/2e-6},numeric(1));p$rk_fd<-fd;p$rk_fd_scaled<-max(abs(fd-p$gradients$rkplusplus)/(1+abs(fd)));stopifnot(p$rk_fd_scaled<1e-5);p})
 for(fn in funcs)for(i in seq_len(30))invisible(fn(qs[[1L+(i%%4L)]]))
 counts<-vapply(funcs,function(fn){pilot<-1000L;start<-proc.time()[['elapsed']];for(i in seq_len(pilot))invisible(fn(qs[[1L+(i%%4L)]]));dt<-proc.time()[['elapsed']]-start;as.integer(min(200000L,max(200L,ceiling(.15*pilot/max(dt,.001)))))},integer(1))
 timing<-list()
 for(batch in seq_len(7L))for(name in sample(names(funcs))){
  count<-counts[[name]];fn<-funcs[[name]];gc();start<-proc.time();checksum<-0
  for(i in seq_len(count))checksum<-checksum+fn(qs[[1L+(i%%4L)]])[1]
  dt<-proc.time()-start
  timing[[length(timing)+1L]]<-list(backend=name,batch=batch,iterations=count,elapsed=unname(dt[['elapsed']]),cpu=unname(dt[['user.self']]+dt[['sys.self']]),checksum=checksum)
 }
 native<-list();points<-do.call(cbind,qs)
 for(name in names(handles))for(batch in seq_len(5L)){
  iterations<-as.integer(counts[[name]]*2L);start<-proc.time();checksum<-.Call("bench_batch",handles[[name]],points,data,iterations);dt<-proc.time()-start
  native[[length(native)+1L]]<-list(backend=name,batch=batch,iterations=iterations,elapsed=unname(dt[['elapsed']]),cpu=unname(dt[['user.self']]+dt[['sys.self']]),checksum=checksum)
 }
 results[[length(results)+1L]]<-list(n_time=n,parameters=2L,generation_pmf=d$generation_pmf,parity=parity,timings=timing,native_enzyme_timings=native)
 write_json(list(sampler_chains=0L,timing_scope="Warm gradient calls from R; data/evaluator construction and compilation excluded. Native C batch timings are separate and have no native Stan counterpart.",stan_reference=f0$source_commit,session=capture.output(sessionInfo()),cases=results),"results.json",auto_unbox=TRUE,pretty=TRUE,digits=17)
 med<-sapply(names(funcs),function(name)median(vapply(Filter(function(x)x$backend==name,timing),function(x)1e6*x$elapsed/x$iterations,numeric(1))))
 cat("T",n,"R call median microseconds",paste(names(med),signif(med,5),collapse="; "),"max Stan/RK scaled gradient delta",max(vapply(parity,function(p)p$stan_vs_rk_scaled,numeric(1))),"\n")
}
