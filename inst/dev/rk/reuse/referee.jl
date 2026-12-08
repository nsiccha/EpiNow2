# An independent high-precision evaluation of flatppl_epinow2.jl's model, for
# its acceptance only: check.jl compares the program, which runs EpiNow2's
# kernels in Float64, with this. It evaluates the model's mathematics directly
# in BigFloat (primary-censored masses from closed-form integrals of the delay
# CDF, the HSGP, Newton's Euler–Lotka growth, renewal, report convolution, the
# negative binomial), so neither the kernels nor FlatPPL's numerics are its
# source. Coordinates follow FlatPPL's order: alpha, rho, eta[1:45], R_mean,
# dispersion, initial_infections, gt_shape, gt_rate, inc_meanlog, inc_sdlog,
# then the weekday share's six coordinates. The share takes either Stan's
# current simplex transform (Stan 2.37+, which the program samples) or the
# stick-breaking one FlatPPL samples (Stan's classic transform, offset
# log(1 / (K - k))), chosen by `simplex = :isometric` or `:stick_breaking`.
import SpecialFunctions

const REFEREE_NAMES = vcat([:alpha, :rho], [Symbol("eta.$i") for i in 1:45],
    [:R_mean, :dispersion, :initial_infections, :gt_shape, :gt_rate,
        :inc_meanlog, :inc_sdlog], [Symbol("weekday_share.$i") for i in 1:6])

# Regularised lower incomplete gamma P(a, z) by its power series.
function referee_gamma_p(a::BigFloat, z::BigFloat)
    z <= 0 && return zero(z)
    term = one(z) / a
    total = term
    n = 1
    while !(n > z && abs(term) < eps(total) / 1000)
        term *= z / (a + n)
        total += term
        n += 1
    end
    exp(a * log(z) - z - SpecialFunctions.loggamma(a)) * total
end
referee_normal_cdf(x::BigFloat) =
    SpecialFunctions.erfc(-x / sqrt(BigFloat(2))) / 2

# G(x) = E[max(x - D, 0)], the integral of the delay CDF up to x. A primary
# event uniform within its day gives lag k the mass G(k + 1) - 2G(k) + G(k - 1).
referee_gamma_G(x, a, b) = x <= 0 ? zero(x) :
    x * referee_gamma_p(a, b * x) - a / b * referee_gamma_p(a + 1, b * x)
referee_lognormal_G(x, m, s) = x <= 0 ? zero(x) :
    x * referee_normal_cdf((log(x) - m) / s) -
    exp(m + s^2 / 2) * referee_normal_cdf((log(x) - m - s^2) / s)
referee_masses(G, lags) =
    [G(BigFloat(k + 1)) - 2G(BigFloat(k)) + G(BigFloat(k - 1)) for k in lags]

referee_normal(x, m, s) =
    -log(s) - log(2 * BigFloat(pi)) / 2 - (x - m)^2 / (2s^2)
referee_lognormal(x, m, s) = referee_normal(log(x), m, s) - log(x)
referee_logistic(x) = 1 / (1 + exp(-x))

# Stan's sum-to-zero map (Stan 2.36+): an isometry from R^N onto the vectors
# of length N + 1 that sum to zero.
function referee_sum_to_zero(y::AbstractVector{BigFloat})
    N = length(y)
    z = zeros(BigFloat, N + 1)
    total = zero(BigFloat)
    for i in N:-1:1
        n = BigFloat(i)
        w = y[i] / sqrt(n * (n + 1))
        total += w
        z[i] += total
        z[i + 1] -= w * n
    end
    z
end

# Its matrix, column j the image of the j-th unit vector. Being an isometry,
# its transpose inverts it on vectors that sum to zero.
function referee_sum_to_zero_basis(N)
    V = reduce(hcat, [referee_sum_to_zero(BigFloat.(1:N .== j)) for j in 1:N])
    maximum(abs.(V' * V - [i == j for i in 1:N, j in 1:N])) <
        eps(BigFloat) * 100 &&
        maximum(abs.(sum(V; dims = 1))) < eps(BigFloat) * 100 ||
        error("the sum-to-zero map is not an isometry onto sum-zero vectors")
    V
end

# A K-simplex from K - 1 coordinates, and the log Jacobian of the transform.
# Stan 2.37+: the softmax of the sum-to-zero map, log Jacobian
# sum(log p) + log(K) / 2. Stan's classic stick-breaking: breaking off the
# fraction logistic(u[k] - log(K - k)) of what remains.
function referee_simplex(u::AbstractVector{BigFloat}, simplex::Symbol)
    K = length(u) + 1
    if simplex === :isometric
        z = referee_sum_to_zero(u)
        log_p = z .- log(sum(exp.(z)))
        return exp.(log_p), sum(log_p) + log(BigFloat(K)) / 2
    end
    simplex === :stick_breaking || error("unknown simplex transform $simplex")
    p = zeros(BigFloat, K)
    lj = zero(BigFloat)
    remaining = one(BigFloat)
    for k in 1:(K - 1)
        z = referee_logistic(u[k] - log(BigFloat(K - k)))
        p[k] = remaining * z
        lj += log(remaining) + log(z) + log(1 - z)
        remaining -= p[k]
    end
    p[K] = remaining
    p, lj
end

function referee_simplex_free(p::AbstractVector{BigFloat}, simplex::Symbol)
    K = length(p)
    if simplex === :isometric
        log_p = log.(p)
        return referee_sum_to_zero_basis(K - 1)' * (log_p .- sum(log_p) / K)
    end
    simplex === :stick_breaking || error("unknown simplex transform $simplex")
    u = zeros(BigFloat, K - 1)
    remaining = one(BigFloat)
    for k in 1:(K - 1)
        z = p[k] / remaining
        u[k] = log(z / (1 - z)) + log(BigFloat(K - k))
        remaining -= p[k]
    end
    u
end

# The constrained point and the transforms' log Jacobian.
function referee_constrain(q::AbstractVector{BigFloat};
        simplex::Symbol = :isometric)
    lj = q[1] + q[48] + q[49] + q[51] + q[52] + q[54]
    rho = 60 * referee_logistic(q[2])
    lj += log(rho) + log(60 - rho) - log(BigFloat(60))
    share, share_lj = referee_simplex(q[55:60], simplex)
    lj += share_lj
    (; alpha = exp(q[1]), rho, eta = q[3:47], R_mean = exp(q[48]),
        dispersion = exp(q[49]), initial_infections = q[50],
        gt_shape = exp(q[51]), gt_rate = exp(q[52]), inc_meanlog = q[53],
        inc_sdlog = exp(q[54]), weekday_share = share), lj
end

function referee_unconstrain(t; simplex::Symbol = :isometric)
    q = zeros(BigFloat, 60)
    q[1] = log(BigFloat(t.alpha))
    q[2] = log(BigFloat(t.rho) / (60 - BigFloat(t.rho)))
    q[3:47] .= BigFloat.(t.eta)
    q[48] = log(BigFloat(t.R_mean))
    q[49] = log(BigFloat(t.dispersion))
    q[50] = BigFloat(t.initial_infections)
    q[51] = log(BigFloat(t.gt_shape))
    q[52] = log(BigFloat(t.gt_rate))
    q[53] = BigFloat(t.inc_meanlog)
    q[54] = log(BigFloat(t.inc_sdlog))
    q[55:60] .= referee_simplex_free(BigFloat.(t.weekday_share), simplex)
    q
end

# The log density in the chosen coordinates, with the trajectories.
function referee(q::AbstractVector{BigFloat}, d; simplex::Symbol = :isometric)
    t, lj = referee_constrain(q; simplex)
    n_obs, horizon, n_seed, M = d.n_obs, d.horizon, d.n_seed, d.modes
    D = n_obs - 1
    L = BigFloat(d.gp_boundary)
    x = [-1 + 2 * BigFloat(i - 1) / (D - 1) for i in 1:D]
    rho = 2 * t.rho / (D - 1)
    omega = [BigFloat(pi) * j / (2L) for j in 1:M]
    weights = [2 * t.alpha * (sqrt(BigFloat(3)) / rho)^BigFloat(1.5) /
        (3 / rho^2 + omega[j]^2) for j in 1:M]
    noise = [sum(sin(omega[j] * (x[i] + L)) / sqrt(L) * weights[j] * t.eta[j]
        for j in 1:M) for i in 1:D]
    log_path = vcat(zero(BigFloat), cumsum(noise))
    path_mean = sum(log_path) / n_obs
    R = t.R_mean * exp(-path_mean) .*
        exp.(vcat(log_path, fill(log_path[n_obs], horizon)))

    gt = referee_masses(x -> referee_gamma_G(x, t.gt_shape, t.gt_rate),
        1:n_seed)
    gt ./= sum(gt)
    inc = referee_masses(
        x -> referee_lognormal_G(x, t.inc_meanlog, t.inc_sdlog), 0:n_seed)
    inc ./= sum(inc)
    reporting = BigFloat.(d.reporting_pmf)
    report = zeros(BigFloat, length(inc) + length(reporting) - 1)
    for i in eachindex(inc), j in eachindex(reporting)
        report[i + j - 1] += inc[i] * reporting[j]
    end

    mean_gt = sum(k * gt[k] for k in 1:n_seed)
    r = max((R[1] - 1) / (R[1] * mean_gt), -one(BigFloat))
    step = BigFloat(1.001)
    steps = 0
    while steps < 100 && abs(step) > BigFloat(0.001)
        w = [gt[k] * exp(-r * k) for k in 1:n_seed]
        step = (R[1] * sum(w) - 1) / (-R[1] * sum(k * w[k] for k in 1:n_seed))
        r -= step
        steps += 1
    end
    infections = [exp(t.initial_infections + (k - n_seed - 1) * r)
        for k in 1:n_seed]
    for day in 1:(n_obs + horizon)
        s = n_seed + day
        push!(infections,
            R[day] * sum(infections[s - k] * gt[k] for k in 1:n_seed))
    end
    reports = [sum((s - lag >= 1 ? infections[s - lag] : zero(BigFloat)) *
            report[lag + 1] for lag in 0:(length(report) - 1)) *
        7 * t.weekday_share[d.weekday[day]]
        for (day, s) in enumerate((n_seed + 1):(n_seed + n_obs + horizon))]

    phi = 1 / t.dispersion^2
    loglik = sum(SpecialFunctions.loggamma(y + phi) -
        SpecialFunctions.loggamma(BigFloat(y + 1)) -
        SpecialFunctions.loggamma(phi) +
        phi * (log(phi) - log(mu + phi)) + y * (log(mu) - log(mu + phi))
        for (y, mu) in zip(d.cases, reports[1:n_obs]))
    gp, rt = BigFloat.(d.gp_prior), BigFloat.(d.rt_prior)
    m = BigFloat.(d.delay_mean)
    s = BigFloat.(d.delay_sd) ./ sqrt(BigFloat(n_obs))
    guess = max(zero(BigFloat), log(BigFloat(sum(d.cases[1:7])) / 7))
    prior = referee_normal(t.alpha, gp[1], gp[2]) +
        referee_lognormal(t.rho, gp[3], gp[4]) +
        sum(referee_normal(e, 0, 1) for e in t.eta) +
        referee_normal(t.dispersion, gp[5], gp[6]) +
        referee_normal(t.initial_infections, guess, 2) +
        referee_normal(t.gt_shape, m[1], s[1]) +
        referee_normal(t.gt_rate, m[2], s[2]) +
        referee_normal(t.inc_meanlog, m[3], s[3]) +
        referee_normal(t.inc_sdlog, m[4], s[4]) +
        SpecialFunctions.loggamma(BigFloat(7)) +
        referee_lognormal(t.R_mean, rt[1] + path_mean, rt[2])
    (; lp = loglik + prior + lj, R, infections, reports, gt, inc, growth = r)
end

# Central differences in BigFloat: at 256 bits, h = 1e-30 leaves an error far
# below Float64 resolution.
referee_gradient(q, d; h = BigFloat(10)^-30, simplex::Symbol = :isometric) =
    [begin
        up = copy(q); down = copy(q); up[i] += h; down[i] -= h
        (referee(up, d; simplex).lp - referee(down, d; simplex).lp) / (2h)
    end for i in eachindex(q)]
