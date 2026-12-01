\name{gp_evaluate}
\alias{gp_evaluate}
\title{Evaluate the compiled model density and parameter gradient}
\description{Evaluate a precompiled model query and its gradient with respect
to the parameter vector, using runtime data and optional prepared basis values.}
\usage{gp_evaluate(q, data, mode = c("full", "staged"), basis = NULL)}
\arguments{
  \item{q}{Numeric parameter vector. Its runtime length is passed to the model.}
  \item{data}{Named list of the fields listed in Details. Extra fields are ignored.}
  \item{mode}{Full or staged query cut of the same model.}
  \item{basis}{Numeric basis vector for the staged cut. NULL supplies length zero.
    The full cut does not evaluate this argument.}}
\value{A list with numeric scalar \code{value} and numeric vector \code{gradient},
  the ordinary Enzyme derivative with respect to \code{q} only.}
\details{The source package contains pre-generated C and requires ordinary C17 and C++17
compilation. Numerical acceptance covers Poisson and negative binomial
observations with \code{q} active, with a fixed or estimated dispersion, the
day-of-week effect and reporting-fraction scaling, together with the GP,
breakpoints and reporting delay. A fixed \code{reporting_overdispersion} is
data: no derivative with respect to it is returned; an estimated dispersion is
a coordinate of \code{q}. This evaluator does not fit
models and makes no inference or whole EpiNow2 package acceptance claim.

Model guards determine shape and domain errors. The boundary checks R storage,
scalar arity, and lossless conversion to the native Int64/Bool representation.
Float64 values, including NaN and infinity, are passed through. Int64 fields
accept integer or exactly integral numeric values in the signed 64-bit range;
R missing integers have no Int64 mapping. Bool fields accept nonmissing logical
values or numeric zero/one. No additional observation-family policy is imposed.
A model status error is reported before calling the gradient.

The staged basis is borrowed only during the call. Only its required prefix is
read; a surplus tail is ignored. The caller must refresh it when any of the eight
inputs documented by \code{gp_basis} changes. Same-length stale data are not
identified automatically. Input and output arrays have independent ownership.

Required data fields:
\describe{
    \item{\code{cases}}{Vector(Int64) storage.}
    \item{\code{case_times}}{Vector(Int64) storage.}
    \item{\code{generation_pmf}}{Vector(Float64) storage.}
    \item{\code{n_time}}{Int64 storage.}
    \item{\code{seeding_time}}{Int64 storage.}
    \item{\code{rt_meanlog}}{Float64 storage.}
    \item{\code{rt_sdlog}}{Float64 storage.}
    \item{\code{initial_sd}}{Float64 storage.}
    \item{\code{initial_window}}{Int64 storage.}
    \item{\code{growth_tolerance}}{Float64 storage.}
    \item{\code{growth_max_steps}}{Int64 storage.}
    \item{\code{obs_weight}}{Float64 storage.}
    \item{\code{bp_n}}{Int64 storage.}
    \item{\code{breakpoints}}{Vector(Int64) storage.}
    \item{\code{n_centre}}{Int64 storage.}
    \item{\code{reporting_pmf}}{Vector(Float64) storage.}
    \item{\code{bp_prior_sd}}{Float64 storage.}
    \item{\code{gp_on}}{Bool storage.}
    \item{\code{gp_M}}{Int64 storage.}
    \item{\code{gp_L}}{Float64 storage.}
    \item{\code{gp_future_fixed}}{Bool storage.}
    \item{\code{gp_fixed_from}}{Int64 storage.}
    \item{\code{alpha_prior_mean}}{Float64 storage.}
    \item{\code{alpha_prior_sd}}{Float64 storage.}
    \item{\code{rho_prior_meanlog}}{Float64 storage.}
    \item{\code{rho_prior_sdlog}}{Float64 storage.}
    \item{\code{gp_stationary}}{Bool storage.}
    \item{\code{rho_lower}}{Float64 storage.}
    \item{\code{rho_upper}}{Float64 storage.}
    \item{\code{observation_family}}{Int64 storage.}
    \item{\code{reporting_overdispersion}}{Float64 storage.}
    \item{\code{gp_squared_exponential}}{Bool storage.}
}
The observation fields below are optional, except that \code{day_of_week} is
required when \code{week_effect} is not 1. A field that is left out takes the
value that switches its component off, given in brackets.
\describe{
    \item{\code{params_lower}, \code{params_upper}}{Vector(Float64) storage: the
      bounds of the estimated observation parameters, one entry each; an infinite
      bound selects Stan's one-sided or unbounded transform. [length zero]}
    \item{\code{prior_dist}}{Vector(Int64) storage: each parameter's prior, 0
      lognormal, 1 gamma (shape, rate), 2 normal. [length zero]}
    \item{\code{prior_dist_params}}{Vector(Float64) storage: two prior parameters
      per estimated parameter. [length zero]}
    \item{\code{overdispersion_index}}{Int64 storage: 0 uses
      \code{reporting_overdispersion}; \code{k} uses estimated parameter \code{k}. [0]}
    \item{\code{week_effect}}{Int64 storage: the week length; 1 turns the
      day-of-week effect off. [1]}
    \item{\code{day_of_week}}{Vector(Int64) storage: each model day's position in
      the week, at least \code{n_time} entries. [all ones]}
    \item{\code{obs_scale}}{Bool storage: scale expected reports by the
      reporting fraction. [FALSE]}
    \item{\code{fraction_observed}}{Float64 storage: the fixed fraction. [1]}
    \item{\code{fraction_index}}{Int64 storage: 0 uses \code{fraction_observed};
      \code{k} uses estimated parameter \code{k}. [0]}
}
The parameter vector \code{q} then continues with the estimated parameters'
unconstrained values and, when \code{week_effect > 1}, the
\code{week_effect - 1} coordinates of the week simplex.}
\seealso{\code{\link{gp_basis}}, \code{\link{gp_trajectories}}}
\examples{
fixture_data <- new.env(parent = baseenv())
sys.source(system.file("test-data", "fixtures.R", package = "rkgpeval"),
           envir = fixture_data)
fixture <- fixture_data$fixtures[[1L]]
basis <- gp_basis(fixture$data)
result <- gp_evaluate(fixture$q, fixture$data, mode = "staged", basis = basis)
result$value
}
