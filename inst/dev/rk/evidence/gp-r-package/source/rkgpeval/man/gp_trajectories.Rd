\name{gp_trajectories}
\alias{gp_trajectories}
\title{Return deterministic compiled model trajectories}
\description{Evaluate reproduction numbers, infections and expected reports
from three output queries of the same maintained model.}
\usage{gp_trajectories(q, data)}
\arguments{
\item{q}{Numeric parameter vector with the model's runtime coordinate layout.}
\item{data}{Named list containing the trajectory inputs listed in Details.
Other fields are ignored.}}
\value{A named list of independently owned numeric vectors:
\describe{
\item{\code{R}}{Reproduction numbers for model days 1 through \code{n_time}.}
\item{\code{infections}}{The complete infection trajectory, of length
\code{seeding_time + n_time}. Its first \code{seeding_time} entries are the
seeding history for relative days \code{1 - seeding_time} through zero;
the remaining entries cover model days 1 through \code{n_time}.}
\item{\code{expected_reports}}{Expected reports for model days 1 through
\code{n_time}, including the model's reporting delay, day-of-week effect and
reporting-fraction scaling.}
}}
\details{These are deterministic model outputs, not sampled observations,
posterior summaries or fitted results. Numerical work is performed by unchanged
portable C++ output queries generated from the same model as the evaluator.
Source installation uses an ordinary C++17 compiler; it needs no Julia, LLVM,
Enzyme or model generator.

The required inputs are the common dependency set of the three output queries.
Observation and prior-only fields such as \code{cases}, \code{case_times},
\code{observation_family} and \code{rt_sdlog} are not read and may be omitted.
No likelihood or parameter-prior evaluation is performed.

The boundary preserves the model's runtime guards and lazy branches. Numeric
values are passed through, including inactive nonfinite Float64 settings.
Checks establish native Int64/Bool representation and output allocation safety;
they add no model-domain restrictions. Inputs are preserved and each call returns
independent output storage. Model status errors are reported as R errors.

Required trajectory data fields:
\describe{
\item{\code{generation_pmf}}{Numeric vector.}
\item{\code{n_time}}{Whole-number scalar (R integer or numeric, exactly representable as a signed 64-bit integer).}
\item{\code{seeding_time}}{Whole-number scalar (R integer or numeric, exactly representable as a signed 64-bit integer).}
\item{\code{growth_tolerance}}{Numeric scalar.}
\item{\code{growth_max_steps}}{Whole-number scalar (R integer or numeric, exactly representable as a signed 64-bit integer).}
\item{\code{bp_n}}{Whole-number scalar (R integer or numeric, exactly representable as a signed 64-bit integer).}
\item{\code{breakpoints}}{Whole-number vector (R integer or numeric, exactly representable as signed 64-bit integers).}
\item{\code{n_centre}}{Whole-number scalar (R integer or numeric, exactly representable as a signed 64-bit integer).}
\item{\code{reporting_pmf}}{Numeric vector.}
\item{\code{gp_on}}{Logical scalar or numeric zero/one.}
\item{\code{gp_M}}{Whole-number scalar (R integer or numeric, exactly representable as a signed 64-bit integer).}
\item{\code{gp_L}}{Numeric scalar.}
\item{\code{gp_future_fixed}}{Logical scalar or numeric zero/one.}
\item{\code{gp_fixed_from}}{Whole-number scalar (R integer or numeric, exactly representable as a signed 64-bit integer).}
\item{\code{gp_stationary}}{Logical scalar or numeric zero/one.}
\item{\code{rho_lower}}{Numeric scalar.}
\item{\code{rho_upper}}{Numeric scalar.}
\item{\code{gp_squared_exponential}}{Logical scalar or numeric zero/one.}
}
Optional trajectory fields, as documented for \code{\link{gp_evaluate}}; a field
left out switches its component off: \code{params_lower}, \code{params_upper},
\code{week_effect}, \code{day_of_week}, \code{obs_scale},
\code{fraction_observed} and \code{fraction_index}; \code{day_of_week} is
required when \code{week_effect} is not 1. With \code{obs_scale}, the
infection trajectory is on the scale of all infections: its seed is divided by
the reporting fraction, as upstream does.}
\seealso{\code{\link{gp_evaluate}}, \code{\link{gp_basis}}}
\examples{
fixture_data <- new.env(parent = baseenv())
sys.source(system.file("test-data", "fixtures.R", package = "rkgpeval"),
           envir = fixture_data)
fixture <- fixture_data$fixtures[[1L]]
paths <- gp_trajectories(fixture$q, fixture$data)
length(paths$R)
length(paths$infections)
paths$expected_reports
}
