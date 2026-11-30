args <- commandArgs(trailingOnly = TRUE)
dyn.load(args[[1]])
x <- c(0.001, 0.01, 0.1, 0.5, 1, 1.5, 2, 8, 20, 100, 1e4)
original <- x
result <- .C("gamma_batch", as.integer(length(x)), x,
             value = double(length(x)), gradient = double(length(x)))
h <- pmin(x * 1e-5, 1e-4)
fd <- (lgamma(x+h) - lgamma(x-h)) / (2*h)
stopifnot(identical(x, original), identical(result[[2]], original))
stopifnot(all(abs(result$value - lgamma(x)) < 1e-10 * pmax(1, abs(lgamma(x)))))
stopifnot(all(abs(result$gradient - digamma(x)) < 1e-12 * pmax(1, abs(digamma(x)))))
stopifnot(all(abs(result$gradient - fd) < 2e-6 * pmax(1, abs(fd))))
write.csv(data.frame(x=x, value=result$value, gradient=result$gradient,
                    reference=digamma(x), finite_difference=fd), args[[2]], row.names=FALSE)
cat("PASS: owned RK loggamma ordinary Enzyme reverse in GCC C + Rmath, 11 positive inputs\n")
