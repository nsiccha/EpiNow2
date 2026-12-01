pkgname <- "rkgpeval"
source(file.path(R.home("share"), "R", "examples-header.R"))
options(warn = 1)
library('rkgpeval')

base::assign(".oldSearch", base::search(), pos = 'CheckExEnv')
base::assign(".old_wd", base::getwd(), pos = 'CheckExEnv')
cleanEx()
nameEx("gp_evaluate")
### * gp_evaluate

flush(stderr()); flush(stdout())

### Name: gp_evaluate
### Title: Evaluate the compiled model density and parameter gradient
### Aliases: gp_evaluate

### ** Examples

fixture_data <- new.env(parent = baseenv())
sys.source(system.file("test-data", "fixtures.R", package = "rkgpeval"),
           envir = fixture_data)
fixture <- fixture_data$fixtures[[1L]]
basis <- gp_basis(fixture$data)
result <- gp_evaluate(fixture$q, fixture$data, mode = "staged", basis = basis)
result$value



cleanEx()
nameEx("gp_trajectories")
### * gp_trajectories

flush(stderr()); flush(stdout())

### Name: gp_trajectories
### Title: Return deterministic compiled model trajectories
### Aliases: gp_trajectories

### ** Examples

fixture_data <- new.env(parent = baseenv())
sys.source(system.file("test-data", "fixtures.R", package = "rkgpeval"),
           envir = fixture_data)
fixture <- fixture_data$fixtures[[1L]]
paths <- gp_trajectories(fixture$q, fixture$data)
length(paths$R)
length(paths$infections)
paths$expected_reports



### * <FOOTER>
###
cleanEx()
options(digits = 7L)
base::cat("Time elapsed: ", proc.time() - base::get("ptime", pos = 'CheckExEnv'),"\n")
grDevices::dev.off()
###
### Local variables: ***
### mode: outline-minor ***
### outline-regexp: "\\(> \\)?### [*]+" ***
### End: ***
quit('no')
