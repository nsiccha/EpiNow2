suppressPackageStartupMessages(library(Rcpp))
suppressPackageStartupMessages(library(rstan))
suppressPackageStartupMessages(library(jsonlite))
args<-commandArgs(trailingOnly=TRUE);stopifnot(length(args)==1L);out<-normalizePath(args[[1]])
root<-'/home/niko/scratch/kb-agent-tmp/ReactiveKernels-cran'
experiment<-file.path(root,'epinow2-gp-covariance');prototype<-dirname(out)
source(file.path(root,'gradient-benchmark/stan-native-cache/sourceCpp-x86_64-pc-linux-gnu-1.1.2/sourcecpp_250d827e1e325/stan_native.cpp.R'))
source(file.path(experiment,'stan_data.R'))
dyn.load(file.path(out,'gp_bridge.so'))
clock<-function().Call('gp_bench_clock')
accepted<-read_json(file.path(experiment,'upstream-comparison/results.json'),simplifyVector=FALSE)
compiled<-read_json(file.path(experiment,'upstream-comparison/compiled-points.json'),simplifyVector=FALSE)
runtime_root<-file.path(root,'epinow2-gp-staged-inline')
new_acceptance<-list(Static_LLVM=read_json(file.path(prototype,'emitted/compiled-llvm-receipt.json'),simplifyVector=FALSE),Static_C=read_json(file.path(prototype,'emitted/compiled-c-receipt.json'),simplifyVector=FALSE),Runtime_LLVM=read_json(file.path(runtime_root,'emitted/compiled-llvm-receipt.json'),simplifyVector=FALSE),Runtime_C=read_json(file.path(runtime_root,'emitted/compiled-c-receipt.json'),simplifyVector=FALSE))
selected<-c('gp_off','default_GP_prior_settings','more_basis','SE_length100_basis16')
rk_backends<-c('Static_LLVM','Static_C','Runtime_LLVM','Runtime_C')
backends<-c(rk_backends,'Stan_cached_native',paste0(rk_backends,'_basis_prepare'))
find_group<-function(doc,name){hits<-Filter(function(x)identical(x$name,name),doc$groups);stopifnot(length(hits)==1L);hits[[1]]}
normalize_data<-function(x){
 d<-lapply(x,function(v)if(is.list(v))unlist(v,use.names=FALSE)else v)
 for(k in c('cases','case_times','breakpoints'))d[[k]]<-as.integer(d[[k]])
 for(k in c('generation_pmf','reporting_pmf'))d[[k]]<-as.double(d[[k]])
 d$rho_upper<-as.double(d$rho_upper);d$observation_family<-0L;d$reporting_overdispersion<-.25;d
}
scaled_error<-function(x,y)max(abs(x-y)/(1+abs(y)))
contexts<-list();parity<-list()
for(name in selected){
 saved<-find_group(accepted,name);native<-find_group(compiled,name);d<-normalize_data(native$data)
 rk_points<-do.call(cbind,lapply(native$points,function(x)as.double(unlist(x$q))));storage.mode(rk_points)<-'double'
 permutation<-as.integer(unlist(saved$points[[1]]$rk_to_stan));stopifnot(identical(sort(permutation),seq_len(nrow(rk_points))))
 stan_points<-matrix(0,nrow(rk_points),ncol(rk_points));stan_points[permutation,]<-rk_points
 for(j in seq_along(saved$points))stopifnot(identical(permutation,as.integer(unlist(saved$points[[j]]$rk_to_stan))),identical(stan_points[,j],as.double(unlist(saved$points[[j]]$unconstrained))))
 rk<-setNames(lapply(seq_along(rk_backends),function(j).Call('gp_bench_open',file.path(if(j<=2)prototype else runtime_root,if(j%%2==1)'emitted/basis-llvm.so' else 'emitted/basis-c.so'),d,2L)),rk_backends)
 stan_data<-primary_gp_stan_data(d);start<-clock();stan<-native_stan_open(stan_data);stan_constructor_seconds<-clock()-start
 before<-serialize(list(d,rk_points,stan_points,stan_data),NULL)
 bound_before<-lapply(rk,function(pointer).Call('gp_bench_snapshot',pointer))
 point_results<-list();rk_gradients<-setNames(lapply(rk_backends,function(x)list()),rk_backends);stan_gradients<-list()
 for(j in seq_len(ncol(rk_points))){
  q<-rk_points[,j];u<-stan_points[,j];point_before<-serialize(list(q,u),NULL)
  rg<-lapply(rk,function(pointer).Call('gp_bench_gradient',pointer,q));rv<-vapply(rk,function(pointer).Call('gp_bench_value',pointer,q),numeric(1))
  sg<-native_stan_gradient(stan,u);sv<-attr(sg,'log_prob');mapped<-as.numeric(sg)[permutation]
  expected_rk<-as.double(unlist(native$points[[j]]$compiled$gradient));expected_stan<-as.double(unlist(saved$points[[j]]$stan_gradient))
  own_errors<-c(vapply(rg,scaled_error,numeric(1),y=expected_rk),Stan_gradient=scaled_error(mapped,expected_stan),RK_value=max(abs(rv-native$points[[j]]$compiled$value))/(1+abs(native$points[[j]]$compiled$value)),Stan_value=abs(sv-saved$points[[j]]$stan_value)/(1+abs(saved$points[[j]]$stan_value)))
  stopifnot(all(is.finite(c(unlist(rg),sg,rv,sv))),all(own_errors<1e-9),scaled_error(rg[[1]],rg[[3]])<2e-11,scaled_error(rg[[2]],rg[[4]])<2e-11)
  if(j==1L)for(family in rk_backends){fresh<-Filter(function(x)identical(x$name,name),new_acceptance[[family]]$fixtures)[[1]];stopifnot(identical(rg[[family]],as.double(unlist(fresh$gradient))))}
  stopifnot(identical(point_before,serialize(list(q,u),NULL)),identical(before,serialize(list(d,rk_points,stan_points,stan_data),NULL)),identical(bound_before,lapply(rk,function(pointer).Call('gp_bench_snapshot',pointer))))
  for(backend in rk_backends)rk_gradients[[backend]][[j]]<-rg[[backend]]
  stan_gradients[[j]]<-as.numeric(sg)
  point_results[[j]]<-list(point=native$points[[j]]$point,q=q,stan_order=u,rk_gradients=rg,stan_gradient=mapped,rk_values=as.list(rv),stan_value=sv,accepted_reference_scaled_errors=own_errors,static_runtime_gradient_scaled=c(LLVM=scaled_error(rg[[1]],rg[[3]]),C=scaled_error(rg[[2]],rg[[4]])),static_runtime_gradients_identical=c(LLVM=identical(rg[[1]],rg[[3]]),C=identical(rg[[2]],rg[[4]])),raw_gradient_max_abs_errors=vapply(rg,function(g)max(abs(g-mapped)),numeric(1)),raw_gradient_max_scaled_errors=vapply(rg,function(g)scaled_error(g,mapped),numeric(1)),raw_gradient_max_abs_error=max(abs(rg[[1]]-mapped)),raw_gradient_max_scaled_error=scaled_error(rg[[1]],mapped),raw_stan_minus_rk_value=sv-rv[[1]],expected_omitted_constant_offset=saved$expected_stan_minus_compiled,density_offset_residual=sv-rv[[1]]-saved$expected_stan_minus_compiled,input_bytes_preserved=TRUE)
 }
 prep_checksum<-setNames(lapply(rk,function(pointer).Call('gp_bench_preparation_batch',pointer,1L)),paste0(rk_backends,'_basis_prepare'))
 contexts[[name]]<-list(data=d,rk=rk,stan=stan,rk_points=rk_points,stan_points=stan_points,stan_data=stan_data,before=before,bound_before=bound_before,rk_gradients=rk_gradients,stan_gradients=stan_gradients,prep_checksum=prep_checksum)
 parity[[name]]<-list(name=name,n_time=d$n_time,M=d$gp_M,parameters=nrow(rk_points),gp_on=d$gp_on,stationary=d$gp_stationary,covariance=if(d$gp_squared_exponential)'SE' else 'Matern32',stan_constructor_seconds=stan_constructor_seconds,points=point_results)
}
call_batch<-function(context,backend,count){
 if(backend=='Stan_cached_native')native_stan_batch(context$stan,context$stan_points,count)
 else if(grepl('_basis_prepare$',backend)).Call('gp_bench_preparation_batch',context$rk[[sub('_basis_prepare$','',backend)]],count)
 else .Call('gp_bench_batch',context$rk[[backend]],context$rk_points,count)
}
expected_checksum<-function(context,backend,count){
 if(grepl('_basis_prepare$',backend))return(context$prep_checksum[[backend]]*count)
 gradients<-if(backend=='Stan_cached_native')context$stan_gradients else context$rk_gradients[[backend]]
 p<-length(gradients[[1]]);m<-length(gradients);gcd<-function(a,b){while(b!=0L){r<-a%%b;a<-b;b<-r};a};period<-p*m/gcd(p,m)
 cycle<-vapply(0:(period-1),function(i)gradients[[i%%m+1]][i%%p+1],numeric(1));count%/%period*sum(cycle)+sum(head(cycle,count%%period))
}
counts<-list();set.seed(20261130)
for(name in selected)for(backend in backends){
 context<-contexts[[name]];invisible(call_batch(context,backend,15L));pilot<-150L;start<-clock();invisible(call_batch(context,backend,pilot));elapsed<-clock()-start
 count<-3L*ceiling(min(100000,max(30,.02*pilot/max(elapsed,.00001)))/3);counts[[paste(name,backend,sep='/')]]<-as.integer(count)
}
load_before<-readLines('/proc/loadavg',warn=FALSE);timing<-list();measured_elapsed<-0;rounds_completed<-0L
schedule<-expand.grid(name=selected,backend=backends,stringsAsFactors=FALSE)
for(round in seq_len(5L)){
 for(index in sample(seq_len(nrow(schedule)))){
  name<-schedule$name[index];backend<-schedule$backend[index];context<-contexts[[name]];count<-counts[[paste(name,backend,sep='/')]]
  cpu_start<-proc.time();start<-clock();checksum<-call_batch(context,backend,count);elapsed<-clock()-start;cpu<-proc.time()-cpu_start
  measured_elapsed<-measured_elapsed+elapsed;expected<-expected_checksum(context,backend,count)
  stopifnot(is.finite(checksum),abs(checksum-expected)<1e-9*(1+abs(expected)))
  stopifnot(identical(context$before,serialize(list(context$data,context$rk_points,context$stan_points,context$stan_data),NULL)),identical(context$bound_before,lapply(context$rk,function(pointer).Call('gp_bench_snapshot',pointer))))
  timing[[length(timing)+1L]]<-list(fixture=name,backend=backend,round=round,iterations=count,elapsed=elapsed,cpu=unname(cpu[['user.self']]+cpu[['sys.self']]),checksum=checksum,expected_checksum=expected,input_bytes_preserved=TRUE)
 }
 rounds_completed<-round;if(measured_elapsed>=12)break
}
summaries<-lapply(selected,function(name){
 rows<-Filter(function(x)x$fixture==name,timing)
 list(fixture=name,backends=lapply(backends,function(backend){hits<-Filter(function(x)x$backend==backend,rows);wall<-vapply(hits,function(x)1e6*x$elapsed/x$iterations,numeric(1));cpu<-vapply(hits,function(x)1e6*x$cpu/x$iterations,numeric(1));list(backend=backend,median_us=median(wall),median_cpu_us=median(cpu),wall_range_us=range(wall),wall_iqr_us=unname(quantile(wall,c(.25,.75))))}))
})
result<-list(status='Completed static-repair versus prior runtime-activity comparison; raw Stan gradient discrepancy preserved',seed=20261130,sampler_chains=0L,fits=0L,Stan_recompiles=0L,model_compiles_for_timing=0L,pre_timing_fresh_model_and_AD_compilation=TRUE,selected_fixtures=selected,measured_elapsed_seconds=measured_elapsed,rounds_completed=rounds_completed,method='Five planned randomized rounds across four fixtures and nine native operations; calibrated20ms batches. Four staged RK backends (new952fea static and prior runtime, LLVM and C), cached Stan, and four separate preparation operations. Same accepted native host bridge. Both plugin and activity setting differ across the compared implementations; this is not an isolated activity-toggle effect.',timing_scope='Gradient batches include per-gradient runtime allocations, common thin host dispatch, and Stan parameter-vector copy. Loading, model construction, validation and calibration excluded. The same frozen cec2 numerical C++ source was accepted with the repaired static plugin before timing; timing itself compiles nothing.',numerical_preprocessing='All four staged RK implementations supply the same-graph basis WANT once through runtime HAVE; cached native Stan also constructs PHI once. No staged gradient timing includes initial basis preparation.',basis_preparation_scope='Each separate basis_prepare is the public vector WANT length query, host allocation, fill query, and freeing of its result. Both queries evaluate the basis; no host formula or shape shortcut. Existing staged buffer stays unchanged. Stan constructor measurement is one whole-model construction, not isolated PHI or a precision benchmark.',gradient_semantics='RK differentiates finite Newton iterations; upstream Stan applies implicit-root derivative at its approximate primal. Raw gradients and differences retained without attribution/substitution.',invalid_input_scope='No claim of active invalid gp_L/rho/q first-error-order equivalence; this benchmark uses accepted finite fixtures.',load_before=load_before,load_after=readLines('/proc/loadavg',warn=FALSE),parity=parity,timings=timing,summaries=summaries,session=capture.output(sessionInfo()))
write_json(result,file.path(out,'results.json'),pretty=TRUE,auto_unbox=TRUE,digits=17)
for(x in summaries)cat(x$fixture,paste(vapply(x$backends,function(y)paste(y$backend,signif(y$median_us,5),'us'),character(1)),collapse='; '),'\n')
