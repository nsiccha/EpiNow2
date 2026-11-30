\name{gp_basis}
\alias{gp_basis}
\title{Prepare the compiled Gaussian process basis}
\description{Compute the data-only Gaussian process basis for the staged
compiled density evaluator.}
\usage{gp_basis(data)}
\arguments{\item{data}{Named list containing the eight required fields:
\code{gp_on}, \code{gp_M}, \code{gp_L}, \code{n_time}, \code{n_centre},
\code{gp_stationary}, \code{gp_future_fixed}, and \code{gp_fixed_from}.
Other fields are ignored.}}
\value{An owned numeric vector in time-major order, with basis index varying
fastest. GP-off returns an empty vector and preserves the model's lazy branches.}
\details{The same compiled model supplies a length query and a fill operation.
Both operations preserve inputs. No parameter vector or observation data are
needed by this preparation slice. Refresh the vector whenever any of its eight
inputs changes, including changes that leave its length unchanged.}
\seealso{\code{\link{gp_evaluate}}}
