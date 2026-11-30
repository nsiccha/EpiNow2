source('reference.R')
f <- jsonlite::read_json('emitted/gradient-failure.json',simplifyVector=FALSE)
x <- f$fixture;d <- lapply(x$data,function(v)if(is.list(v))unlist(v) else v)
for(k in c('cases','case_times','generation_pmf','reporting_pmf','breakpoints'))d[[k]]<-as.numeric(unlist(d[[k]]))
d$rho_upper<-as.numeric(d$rho_upper);q<-as.numeric(unlist(x$q));ad<-as.numeric(unlist(f$gradient))
rows<-lapply(c(1e-6,1e-5,1e-4,5e-4),function(h) {
 derivatives<-lapply(seq_along(q),function(j) {
  at<-function(delta){changed<-q;changed[j]<-changed[j]+delta;primary_rt_delay_reference(changed,d)$log_density}
  c(central=(at(h)-at(-h))/(2*h),five_point=(at(-2*h)-8*at(-h)+8*at(h)-at(2*h))/(12*h))
 })
 m<-do.call(rbind,derivatives)
 list(step=h,central=m[,1],five_point=m[,2],central_max_scaled_error=max(abs(m[,1]-ad)/(1+abs(m[,1]))),five_point_max_scaled_error=max(abs(m[,2]-ad)/(1+abs(m[,2]))))
})
jsonlite::write_json(list(kind='Independent finite-difference roundoff diagnostic only; no model or derivative implementation changed',fixture=x$name,density=x$expected$log_density,ordinary_enzyme=ad,rows=rows),'oracle-diagnostic.json',pretty=TRUE,auto_unbox=TRUE,digits=17)
print(lapply(rows,function(r)r[c('step','central_max_scaled_error','five_point_max_scaled_error')]))
