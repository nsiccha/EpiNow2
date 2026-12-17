# Prepare the reference for prepare_data.mjs on reports that cover several
# days, as a SitRep that reports two or more days at once does. The data are
# EpiNow2's documented estimate_infections example (example_confirmed[1:40]),
# with dates dropped so that the next report holds their total: reports
# covering 2, 3 and 7 days. fill_missing() restores the dropped dates with
# `accumulate` set (upstream's own representation), and estimate_infections
# assembles its Stan data with the example's options and is stopped before
# fitting. The Stan data are written as they are: their names are the model's
# input names for the observations (cases, case_times, accumulate,
# any_accumulate). No Stan model is compiled and nothing is sampled.
#
# Usage: Rscript prepare_accumulated.R EPINOW2_SOURCE OUTPUT_JSON
args <- commandArgs(trailingOnly = TRUE)
stopifnot(length(args) == 2L)
source_dir <- normalizePath(args[1])
output <- args[2]

here <- dirname(normalizePath(
  sub("^--file=", "", grep("^--file=", commandArgs(FALSE), value = TRUE))
))
source(file.path(here, "prepare_common.R"))
ns <- load_epinow2(source_dir)

reported <- data.table::copy(EpiNow2::example_confirmed[1:40])
# Each report keeps its date and holds the total of the dropped days before it.
covers <- list(`11` = 10:11, `22` = 20:22, `37` = 31:37)
for (day in names(covers)) {
  reported[as.integer(day), confirm := sum(reported$confirm[covers[[day]]])]
}
dropped <- unlist(lapply(covers, function(days) head(days, -1)))
reported <- reported[-dropped]
filled <- fill_missing(reported,
  missing_dates = "accumulate", initial_accumulate = 1
)
stopifnot(nrow(filled) == 40L, sum(filled$accumulate) == length(dropped))

captured <- capture(example_options(filled))
result <- list(
  description = paste(
    "EpiNow2's documented estimate_infections example",
    "(example_confirmed[1:40], its generation time, incubation period and",
    "reporting delay) with reports covering 2, 3 and 7 days, filled by",
    "fill_missing(missing_dates = \"accumulate\"): the Stan data",
    "estimate_infections assembles for them. No fit."
  ),
  epinow2_version = as.character(utils::packageDescription(
    "EpiNow2",
    lib.loc = dirname(getNamespaceInfo(ns, "path"))
  )$Version),
  observations = list(
    date = format(filled$date),
    confirm = filled$confirm,
    accumulate = filled$accumulate
  ),
  stan_data = captured$data
)
jsonlite::write_json(result, output,
  auto_unbox = TRUE, digits = I(17), na = "string", pretty = FALSE
)
cat(
  "wrote", output, "with", sum(filled$accumulate), "accumulated of",
  nrow(filled), "days and", length(captured$data), "Stan data entries\n"
)
