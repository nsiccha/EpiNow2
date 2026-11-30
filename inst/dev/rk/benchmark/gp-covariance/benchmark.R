suppressPackageStartupMessages(library(Rcpp))
suppressPackageStartupMessages(library(rstan))
suppressPackageStartupMessages(library(jsonlite))
args <- commandArgs(trailingOnly=TRUE)
stopifnot(length(args)==1L)
out <- normalizePath(args[[1]])
root <- '/home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran'
experiment <- file.path(root,'epinow2-gp-covariance')
source(file.path(root,'gradient-benchmark/stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325/stan_native.cpp.R'))
source(file.path(experiment,'stan_data.R'))
dyn.load(file.path(out,'gp_bridge.so'))
accepted <- read_json(file.path(experiment,'upstream-comparison/results.json'),simplifyVector=FALSE)
compiled <- read_json(file.path(experiment,'upstream-comparison/compiled-points.json'),simplifyVector=FALSE)
selected <- c('gp_off','stationary_matern32','default_GP_prior_settings','more_basis',
              'SE_stationary_matern32','SE_one_basis_short_series','SE_length100_basis16')
find_group <- function(doc,name) {
 matches <- Filter(function(x)identical(x$name,name),doc$groups)
 stopifnot(length(matches)==1L);matches[[1]]
}
normalize_data <- function(x) {
 d <- lapply(x,function(v)if(is.list(v))unlist(v,use.names=FALSE)else v)
 for(k in c('cases','case_times','breakpoints'))d[[k]] <- as.integer(d[[k]])
 for(k in c('generation_pmf','reporting_pmf'))d[[k]] <- as.double(d[[k]])
 d$rho_upper <- as.double(d$rho_upper)
 d
}
scaled_error <- function(x,y)max(abs(x-y)/(1+abs(y)))
contexts <- list(); parity <- list()
for(name in selected) {
 saved <- find_group(accepted,name); native <- find_group(compiled,name)
 d <- normalize_data(native$data)
 rk_points <- do.call(cbind,lapply(native$points,function(x)as.double(unlist(x$q))))
 storage.mode(rk_points) <- 'double'
 permutation <- as.integer(unlist(saved$points[[1]]$rk_to_stan))
 stopifnot(identical(sort(permutation),seq_len(nrow(rk_points))))
 stan_points <- matrix(0,nrow(rk_points),ncol(rk_points));stan_points[permutation,] <- rk_points
 for(j in seq_along(saved$points)) {
  stopifnot(identical(permutation,as.integer(unlist(saved$points[[j]]$rk_to_stan))))
  stopifnot(identical(stan_points[,j],as.double(unlist(saved$points[[j]]$unconstrained))))
 }
 rk <- .Call('gp_bench_open',file.path(experiment,'emitted/gp-llvm.so'),d)
 stan_data <- primary_gp_stan_data(d)
 stan <- native_stan_open(stan_data)
 before <- serialize(list(d,rk_points,stan_points,stan_data),NULL)
 bound_before <- .Call('gp_bench_snapshot',rk)
 point_results <- list();rk_gradients <- list();stan_gradients <- list()
 for(j in seq_len(ncol(rk_points))) {
  q <- rk_points[,j];u <- stan_points[,j]
  point_before <- serialize(list(q,u),NULL)
  rg <- .Call('gp_bench_gradient',rk,q);rv <- .Call('gp_bench_value',rk,q)
  sg <- native_stan_gradient(stan,u);sv <- attr(sg,'log_prob');mapped <- as.numeric(sg)[permutation]
  expected_rk <- as.double(unlist(native$points[[j]]$compiled$gradient))
  expected_stan <- as.double(unlist(saved$points[[j]]$stan_gradient))
  own_errors <- c(RK_gradient=scaled_error(rg,expected_rk),Stan_gradient=scaled_error(mapped,expected_stan),
   RK_value=abs(rv-native$points[[j]]$compiled$value)/(1+abs(native$points[[j]]$compiled$value)),
   Stan_value=abs(sv-saved$points[[j]]$stan_value)/(1+abs(saved$points[[j]]$stan_value)))
  stopifnot(all(is.finite(c(rg,sg,rv,sv))),all(own_errors<1e-9))
  stopifnot(identical(rg,.Call('gp_bench_gradient',rk,q)),
   identical(as.numeric(sg),as.numeric(native_stan_gradient(stan,u))))
  stopifnot(identical(point_before,serialize(list(q,u),NULL)),
   identical(before,serialize(list(d,rk_points,stan_points,stan_data),NULL)),
   identical(bound_before,.Call('gp_bench_snapshot',rk)))
  rk_gradients[[j]]<-rg;stan_gradients[[j]]<-as.numeric(sg)
  point_results[[j]] <- list(point=native$points[[j]]$point,q=q,stan_order=u,
   rk_gradient=rg,stan_gradient=mapped,rk_value=rv,stan_value=sv,
   accepted_reference_scaled_errors=own_errors,
   raw_gradient_max_abs_error=max(abs(rg-mapped)),raw_gradient_max_scaled_error=scaled_error(rg,mapped),
   raw_stan_minus_rk_value=sv-rv,expected_omitted_constant_offset=saved$expected_stan_minus_compiled,
   density_offset_residual=sv-rv-saved$expected_stan_minus_compiled,input_bytes_preserved=TRUE)
 }
 contexts[[name]] <- list(data=d,rk=rk,stan=stan,rk_points=rk_points,stan_points=stan_points,
  stan_data=stan_data,before=before,bound_before=bound_before,
  rk_gradients=rk_gradients,stan_gradients=stan_gradients)
 parity[[name]] <- list(name=name,n_time=d$n_time,M=d$gp_M,parameters=nrow(rk_points),
  gp_on=d$gp_on,stationary=d$gp_stationary,covariance=if(d$gp_squared_exponential)'SE' else 'Matern32',points=point_results)
}
# All construction, package loading, validation, warm-up and pilot work is outside timing rounds.
call_batch <- function(context,backend,count) {
 if(backend=='RKpp_LLVM_C_ABI') .Call('gp_bench_batch',context$rk,context$rk_points,count)
 else native_stan_batch(context$stan,context$stan_points,count)
}
expected_checksum <- function(context,backend,count) {
 gradients <- if(backend=='RKpp_LLVM_C_ABI')context$rk_gradients else context$stan_gradients
 p<-length(gradients[[1]]);m<-length(gradients)
 gcd<-function(a,b){while(b!=0L){r<-a%%b;a<-b;b<-r};a}
 period<-p*m/gcd(p,m)
 cycle<-vapply(0:(period-1),function(i)gradients[[i%%m+1]][i%%p+1],numeric(1))
 count%/%period*sum(cycle)+sum(head(cycle,count%%period))
}
backends <- c('RKpp_LLVM_C_ABI','Stan_cached_native')
counts <- list();set.seed(20261130)
for(name in selected)for(backend in backends) {
 context<-contexts[[name]];invisible(call_batch(context,backend,30L))
 pilot<-300L;start<-proc.time()[['elapsed']];invisible(call_batch(context,backend,pilot));elapsed<-proc.time()[['elapsed']]-start
 count<-3L*ceiling(min(250000,max(30,0.08*pilot/max(elapsed,.001)))/3)
 counts[[paste(name,backend,sep='/')]]<-as.integer(count)
}
load_before <- readLines('/proc/loadavg',warn=FALSE)
timing <- list();measured_elapsed<-0;rounds_completed<-0L
schedule <- expand.grid(name=selected,backend=backends,stringsAsFactors=FALSE)
for(round in seq_len(7L)) {
 for(index in sample(seq_len(nrow(schedule)))) {
  name<-schedule$name[index];backend<-schedule$backend[index];context<-contexts[[name]]
  count<-counts[[paste(name,backend,sep='/')]]
  start<-proc.time();checksum<-call_batch(context,backend,count);elapsed<-proc.time()-start
  measured_elapsed<-measured_elapsed+elapsed[['elapsed']]
  expected<-expected_checksum(context,backend,count)
  stopifnot(is.finite(checksum),abs(checksum-expected)<1e-9*(1+abs(expected)))
  stopifnot(identical(context$before,serialize(list(context$data,context$rk_points,context$stan_points,context$stan_data),NULL)),
   identical(context$bound_before,.Call('gp_bench_snapshot',context$rk)))
  timing[[length(timing)+1L]]<-list(fixture=name,backend=backend,round=round,iterations=count,
   elapsed=unname(elapsed[['elapsed']]),cpu=unname(elapsed[['user.self']]+elapsed[['sys.self']]),
   checksum=checksum,expected_checksum=expected,input_bytes_preserved=TRUE)
 }
 rounds_completed<-round
 # Finish complete randomized rounds, then stop early if shared-host noise stretches the planned ~8 seconds.
 if(measured_elapsed>=12)break
}
summaries <- lapply(selected,function(name) {
 rows<-Filter(function(x)x$fixture==name,timing)
 list(fixture=name,backends=lapply(backends,function(backend) {
  hits<-Filter(function(x)x$backend==backend,rows)
  wall<-vapply(hits,function(x)1e6*x$elapsed/x$iterations,numeric(1));cpu<-vapply(hits,function(x)1e6*x$cpu/x$iterations,numeric(1))
  list(backend=backend,median_us=median(wall),median_cpu_us=median(cpu),wall_range_us=range(wall),wall_iqr_us=unname(quantile(wall,c(.25,.75))))
 }))
})
result<-list(status='Completed benchmark with independently checked raw gradients; exact Stan gradient parity is not claimed',
 seed=20261130,sampler_chains=0L,fits=0L,Stan_recompiles=0L,selected_fixtures=selected,
 measured_elapsed_seconds=measured_elapsed,rounds_completed=rounds_completed,
 method='Seven planned randomized rounds across all fixture/backend pairs; calibrated~80ms native batches. Existing LLVM-Enzyme GP C ABI versus cached full native Stan. Same accepted parameter points under previously verified permutation; raw discrepancies retained.',
 timing_scope='Warm gradient-only native batches. Startup, model/data binding, compilation, validation, pilots excluded. Per-gradient runtime allocations and Stan parameter-vector copy remain included. No exported-C GP backend is claimed.',
 numerical_preprocessing='For active GP, cached Stan constructor precomputes PHI once; the current RK covariance kernel computes the graph-visible sine basis per gradient. Timing includes these current execution paths.',
 gradient_semantics='RK differentiates finite Newton iterations; upstream Stan applies implicit-root gradient at its approximate primal. Both raw gradients reported unchanged; no attribution/substitution enters timing or equality checks.',
 load_before=load_before,load_after=readLines('/proc/loadavg',warn=FALSE),parity=parity,timings=timing,summaries=summaries,
 session=capture.output(sessionInfo()))
write_json(result,file.path(out,'results.json'),pretty=TRUE,auto_unbox=TRUE,digits=17)
for(x in summaries)cat(x$fixture,paste(vapply(x$backends,function(y)paste(y$backend,signif(y$median_us,5),'us'),character(1)),collapse='; '),'\n')
