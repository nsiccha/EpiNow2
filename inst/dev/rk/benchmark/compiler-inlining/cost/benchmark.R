suppressPackageStartupMessages(library(jsonlite))
args <- commandArgs(trailingOnly=TRUE)
stopifnot(length(args)==1L)
out <- normalizePath(args[[1]])
config <- read_json(file.path(out,'inputs.json'),simplifyVector=FALSE)
fixtures <- read_json(config$fixture_path,simplifyVector=FALSE)$fixtures
selected <- c('gp_off','default_GP_prior_settings','stationary_matern32','more_basis','extended_held_forecast')
backends <- names(config$variants)
dyn.load(file.path(out,'gp_bridge.so'))
normalize_data <- function(x) {
 d <- lapply(x,function(v)if(is.list(v))unlist(v,use.names=FALSE)else v)
 for(k in c('cases','case_times','breakpoints'))d[[k]] <- as.integer(d[[k]])
 for(k in c('generation_pmf','reporting_pmf'))d[[k]] <- as.double(d[[k]])
 d$rho_upper <- as.double(d$rho_upper);d$rho_lower <- as.double(d$rho_lower)
 d
}
raw_doubles <- function(x)writeBin(as.double(x),raw(),size=8L,endian='little')
scaled <- function(x,y)max(abs(x-y)/(1+abs(y)))
contexts <- list();parity <- list()
for(name in selected) {
 f <- Filter(function(x)identical(x$name,name),fixtures);stopifnot(length(f)==1L);f<-f[[1]]
 d<-normalize_data(f$data);points<-matrix(as.double(unlist(f$q)),ncol=1L)
 before<-serialize(list(d,points),NULL)
 writeBin(before,file.path(out,paste0('input-',name,'.bin')))
 handles<-list();snapshots<-list();gradients<-list();values<-list();checks<-list()
 for(backend in backends) {
  h<-.Call('gp_bench_open',config$variants[[backend]]$library,d)
  snap<-.Call('gp_bench_snapshot',h)
  q<-as.double(points[,1L]);qb<-raw_doubles(q)
  g<-.Call('gp_bench_gradient',h,q);v<-.Call('gp_bench_value',h,q)
  stopifnot(all(is.finite(g)),is.finite(v),abs(v-f$expected$log_density)<3e-10,
   scaled(g,as.double(unlist(f$gradient_fd)))<2e-7,
   identical(raw_doubles(g),raw_doubles(.Call('gp_bench_gradient',h,q))),
   identical(qb,raw_doubles(q)),identical(snap,.Call('gp_bench_snapshot',h)),
   identical(before,serialize(list(d,points),NULL)))
  handles[[backend]]<-h;snapshots[[backend]]<-snap;gradients[[backend]]<-g;values[[backend]]<-v
  ref<-gradients[[backends[[1L]]]]
  stopifnot(scaled(g,ref)<1e-12)
  checks[[backend]]<-list(value=v,gradient=g,gradient_hex=paste(sprintf('%02x',as.integer(raw_doubles(g))),collapse=''),
   identical_gradient_bytes_to_baseline_LLVM=identical(raw_doubles(g),raw_doubles(ref)),
   max_abs_gradient_difference=max(abs(g-ref)),max_scaled_gradient_difference=scaled(g,ref),
   input_bytes_preserved=TRUE)
 }
 contexts[[name]]<-list(data=d,points=points,before=before,handles=handles,snapshots=snapshots,gradients=gradients,values=values)
 parity[[name]]<-list(n_time=d$n_time,M=d$gp_M,parameters=nrow(points),gp_on=d$gp_on,
  stationary=d$gp_stationary,backends=checks)
}
# All binding, validation, warmup and pilots are outside timed rounds.
batch <- function(context,backend,count).Call('gp_bench_timed_batch',context$handles[[backend]],context$points,as.integer(count))
expected_checksum <- function(context,backend,count) {
 g<-context$gradients[[backend]];p<-length(g)
 (count%/%p)*sum(g)+sum(head(g,count%%p))
}
counts<-list()
for(name in selected)for(backend in backends) {
 c<-contexts[[name]];invisible(batch(c,backend,30L))
 pilot<-batch(c,backend,300L)
 counts[[paste(name,backend,sep='/')]]<-as.integer(min(200000,max(30,ceiling(.05*300/max(pilot[[2]],.0001)))))
}
set.seed(20261130L)
schedule<-expand.grid(name=selected,backend=backends,stringsAsFactors=FALSE)
load_before<-readLines('/proc/loadavg',warn=FALSE)
timings<-list();measured_elapsed<-0;rounds_completed<-0L
for(round in seq_len(7L)) {
 for(index in sample(seq_len(nrow(schedule)))) {
  name<-schedule$name[[index]];backend<-schedule$backend[[index]];c<-contexts[[name]]
  count<-counts[[paste(name,backend,sep='/')]];r<-batch(c,backend,count)
  expected<-expected_checksum(c,backend,count)
  stopifnot(is.finite(r[[1]]),abs(r[[1]]-expected)<1e-9*(1+abs(expected)),
   identical(c$before,serialize(list(c$data,c$points),NULL)),
   identical(c$snapshots[[backend]],.Call('gp_bench_snapshot',c$handles[[backend]])))
  measured_elapsed<-measured_elapsed+r[[2]]
  timings[[length(timings)+1L]]<-list(fixture=name,backend=backend,round=round,iterations=count,
   elapsed=r[[2]],cpu=r[[3]],checksum=r[[1]],expected_checksum=expected,input_bytes_preserved=TRUE)
 }
 rounds_completed<-round
 if(measured_elapsed>=15)break
}
load_after<-readLines('/proc/loadavg',warn=FALSE)
for(name in selected)for(backend in backends) {
 c<-contexts[[name]];q<-as.double(c$points[,1L]);qb<-raw_doubles(q)
 g<-.Call('gp_bench_gradient',c$handles[[backend]],q);v<-.Call('gp_bench_value',c$handles[[backend]],q)
 stopifnot(identical(raw_doubles(g),raw_doubles(c$gradients[[backend]])),
  identical(raw_doubles(v),raw_doubles(c$values[[backend]])),identical(qb,raw_doubles(q)),
  identical(c$before,serialize(list(c$data,c$points),NULL)),
  identical(c$snapshots[[backend]],.Call('gp_bench_snapshot',c$handles[[backend]])))
 parity[[name]]$backends[[backend]]$post_timing_gradient_and_value_bytes_identical<-TRUE
}
summaries<-lapply(selected,function(name) {
 rows<-Filter(function(x)x$fixture==name,timings)
 b<-lapply(backends,function(backend) {
  hits<-Filter(function(x)x$backend==backend,rows)
  w<-vapply(hits,function(x)1e6*x$elapsed/x$iterations,numeric(1))
  c<-vapply(hits,function(x)1e6*x$cpu/x$iterations,numeric(1))
  list(backend=backend,median_us=median(w),median_cpu_us=median(c),wall_range_us=range(w),wall_iqr_us=unname(quantile(w,c(.25,.75))))
 });names(b)<-backends
 list(fixture=name,backends=b,inline_speedup=lapply(c('native','oldCBE','newCBE'),function(kind)
  list(backend_kind=kind,ratio=b[[paste0('baseline_',kind)]]$median_us/b[[paste0('inline_',kind)]]$median_us)),
  bit_count_speedup=lapply(c('baseline','inline'),function(compiler)
   list(compiler=compiler,ratio=b[[paste0(compiler,'_oldCBE')]]$median_us/b[[paste0(compiler,'_newCBE')]]$median_us)))
})
result<-list(status='PASS',model_sha256=config$model_sha256,seed=20261130L,
 selected_fixtures=selected,rounds_completed=rounds_completed,measured_elapsed_seconds=measured_elapsed,
 fits=0L,chains=0L,model_recompiles=0L,AD_recompiles=0L,Stan_loads=0L,
 method='Seven planned randomized complete rounds across five fixtures and six variants, calibrated to about 50 ms per native batch; fixed bound data and existing q per fixture. Stop after a complete round if measured time reaches 15 s.',
 timing_scope='Warm gradient calls through the unchanged historical C ABI, including per-gradient allocation and current numerical preprocessing. Native C loop; no per-gradient R or Python call. Compilation, binding, validation, warmup, pilots, checksums and input snapshots are outside timed rounds; output allocation and checksum accumulation inside each native batch remain included.',
 comparison_scope='Same historical GP model 65f8, Matérn 3/2 and five small existing layouts only. Baseline compiler 7ae vs closure-inlining 6f; each native LLVM, existing old-CBE GCC C, and exact optimized IR re-exported by landed bit-count CBE then GCC C17 O2. No inference or basis staging and no new Stan comparison.',
 host_load_note='Shared gordito timing; randomized interleaving reduces drift but does not establish isolated machine performance. Wall/CPU distributions and host load retained.',
 load_before=load_before,load_after=load_after,parity=parity,timings=timings,summaries=summaries,
 session=capture.output(sessionInfo()))
write_json(result,file.path(out,'results.json'),pretty=TRUE,auto_unbox=TRUE,digits=17)
for(x in summaries)cat(x$fixture,paste(vapply(x$backends,function(y)paste(y$backend,signif(y$median_us,5),'us'),character(1)),collapse='; '),'\n')
