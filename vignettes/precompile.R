# Vignettes and website articles that have long run times. Run from
# vignettes/: each is knitted in its own directory, so that its figures
# are written beside it.

library(knitr)
for (dir in c(".", "articles")) {
  owd <- setwd(dir)
  for (f in list.files(pattern = "Rmd.orig$")) {
    knit(f, sub(".orig$", "", f))
  }
  setwd(owd)
}
