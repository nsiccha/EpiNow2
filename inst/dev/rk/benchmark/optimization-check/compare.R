library(Rcpp)
library(rstan)
library(jsonlite)
out <- normalizePath('.'); parent <- dirname(out)
prior <- file.path(parent,'compiler-comparison-rpackage')
source(file.path(parent,'stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325/stan_native.cpp.R'))
source(file.path(prior,'stan_data.R')); dyn.load(file.path(parent,'bridge.so'))
paths <- c(rk_gcc=file.path(prior,'rk-gcc.so'),rk_clang=file.path(prior,'rk-clang-21.so'),rk_native_llvm=file.path(parent,'native-llvm.so'), clang_O3=file.path(out,'clang_O3.so'), clang_O3_lto=file.path(out,'clang_O3_lto.so'), gcc_O3=file.path(out,'gcc_O3.so'), gcc_O3_lto=file.path(out,'gcc_O3_lto.so'))
handles <- lapply(paths,function(path).Call('bench_open',normalizePath(path)))
fixture <- read_json(file.path(prior,'fixture.json'),simplifyVector=TRUE)
reference <- read_json(file.path(prior,'reference-results.json'))
pack <- function(d)as.double(c(d$n_time,d$n_observed,d$seeding_time,length(d$generation_pmf),length(d$cases),d$initial_window,d$growth_max_steps,d$growth_tolerance,d$rt_meanlog,d$rt_sdlog,d$initial_sd,d$obs_weight,d$generation_pmf,d$cases,d$case_times))
results <- list();set.seed(20261130)
for(cas in reference$cases) {
 n <- as.integer(cas$n_time);d <- fixture$data;d$n_time <- d$n_observed <- n
 d$cases <- as.integer(10L+seq_len(n)%%7L);d$case_times <- seq_len(n)
 data <- pack(d);model <- native_stan_open(primary_fixed_rt_stan_data(d))
 qs <- lapply(cas$parity,function(p)as.double(unlist(p$q)));points <- do.call(cbind,qs)
 before <- serialize(list(qs,points,data,d),NULL)
 parity <- lapply(seq_along(qs),function(j) {
  q <- qs[[j]]
  point_before <- serialize(list(q,data),NULL)
  gradients <- lapply(handles,function(h) {
   g <- .Call('bench_gradient',h,q,data)
   stopifnot(identical(point_before,serialize(list(q,data),NULL)))
   g
  })
  values <- vapply(handles,function(h) {
   v <- .Call('bench_value',h,q,data)
   stopifnot(identical(point_before,serialize(list(q,data),NULL)))
   v
  },numeric(1))
  stan <- native_stan_gradient(model,q)
  stan_reference <- as.double(unlist(cas$parity[[j]]$gradients$stan))
  optimization_errors <- vapply(gradients, function(g)max(abs(g-gradients$rk_native_llvm)/(1+abs(gradients$rk_native_llvm))), numeric(1))
  stopifnot(max(optimization_errors)<1e-8, max(abs(values-values['rk_native_llvm'])/(1+abs(values['rk_native_llvm'])))<1e-10)
  errors <- c(c_compilers=max(abs(gradients$rk_gcc-gradients$rk_clang)/(1+abs(gradients$rk_gcc))),native_c_gcc=max(abs(gradients$rk_gcc-gradients$rk_native_llvm)/(1+abs(gradients$rk_gcc))),native_c_clang=max(abs(gradients$rk_clang-gradients$rk_native_llvm)/(1+abs(gradients$rk_clang))),stan_cached=max(abs(stan-stan_reference)/(1+abs(stan_reference))))
  value_errors <- c(c_compilers=abs(values['rk_gcc']-values['rk_clang'])/(1+abs(values['rk_gcc'])),native_c_gcc=abs(values['rk_gcc']-values['rk_native_llvm'])/(1+abs(values['rk_gcc'])))
  stopifnot(all(is.finite(unlist(gradients))),all(is.finite(values)),max(errors)<1e-8,max(value_errors)<1e-10)
  repeats <- lapply(handles,function(h).Call('bench_gradient',h,q,data));stopifnot(identical(gradients,repeats))
  stopifnot(identical(point_before,serialize(list(q,data),NULL)))
  list(q=q,gradients=gradients,stan_gradient=as.vector(stan),values=values,optimization_errors=optimization_errors,scaled_gradient_errors=errors,scaled_value_errors=value_errors,repeated_gradients_identical=TRUE,input_bytes_preserved=TRUE)
 })
 stopifnot(identical(before,serialize(list(qs,points,data,d),NULL)))
 funcs <- lapply(handles,function(h){force(h);function(count).Call('bench_batch',h,points,data,count)})
 funcs$stan_cached <- function(count)native_stan_batch(model,points,count)
 counts <- vapply(funcs,function(fn) {
  invisible(fn(100L));pilot <- 2000L;start <- proc.time()[['elapsed']];invisible(fn(pilot));dt <- proc.time()[['elapsed']]-start
  as.integer(4L*ceiling(min(1000000,max(200,ceiling(.15*pilot/max(dt,.001))))/4))
 },integer(1))
 timing <- list()
 for(batch in seq_len(7L))for(name in sample(names(funcs))) {
  gc();start <- proc.time();checksum <- funcs[[name]](counts[[name]]);dt <- proc.time()-start
  stopifnot(identical(before,serialize(list(qs,points,data,d),NULL)))
  timing[[length(timing)+1L]] <- list(backend=name,batch=batch,iterations=counts[[name]],elapsed=unname(dt[['elapsed']]),cpu=unname(dt[['user.self']]+dt[['sys.self']]),checksum=checksum)
 }
 summary <- lapply(names(funcs),function(name) {
  rows <- Filter(function(x)x$backend==name,timing)
  elapsed <- vapply(rows,function(x)1e6*x$elapsed/x$iterations,numeric(1));cpu <- vapply(rows,function(x)1e6*x$cpu/x$iterations,numeric(1))
  list(backend=name,median_us=median(elapsed),median_cpu_us=median(cpu),elapsed_us_range=range(elapsed),elapsed_us_iqr=unname(quantile(elapsed,c(.25,.75))))
 })
 results[[length(results)+1L]] <- list(n_time=n,parameters=2L,parity=parity,input_preservation=TRUE,timings=timing,summary=summary)
 record <- list(sampler_chains=0L,fits=0L,stan_recompiles=0L,seed=20261130,method='Strict -O3 and -O3 LTO builds of unchanged exported C and adapter, with existing GCC/Clang -O2 and native LLVM -O2 controls plus cached Stan. No fast-math flags or source edits. Same 16 fixed points and API. Seven randomized interleaved native batches per backend/length, full four-point cycles. Inputs verified per point and after every batch.',timing_scope='Warm gradient-only native batches. Construction/compilation/per-gradient R interface excluded; identical packed adapters/native allocations included. Shared host; CPU times and all raw batches retained.',builds=read_json('builds.json'),cases=results,session=capture.output(sessionInfo()))
 write_json(record,'results-optimization.json',pretty=TRUE,auto_unbox=TRUE,digits=17)
 cat('T',n,paste(vapply(summary,function(x)paste(x$backend,signif(x$median_us,6),'us'),character(1)),collapse='; '),'\n')
}
