# Data-preparation @kernel helpers for EpiNow2's `estimate_infections` model,
# complementing `primary.jl` so R-free callers (such as a browser or Node
# marshaller via `wasm_sources`) derive fixed primary-censored delay PMFs,
# truncated prior quantiles (`default_cdf_max` and `gp_ls_quantiles`), and
# Riutort-Mayol (2023) Hilbert-space GP `(M, L)` settings from the same
# ReactiveKernels equations rather than duplicating statistical code in JS.

include(joinpath(@__DIR__, "primary.jl"))
using ReactiveKernelsDistributionKernels.DistributionKernelSources: normal

# Quantiles at `probs` in (0, 1) of a prior truncated to (0, upper]:
# dist_code 0 is lognormal (meanlog, sdlog), 1 gamma (shape, rate),
# and 2 normal (mean, sd). Uses 64 bisection steps on the distribution
# kernel's CDF for IEEE-754 double accuracy without special-function
# approximations in host languages.
@kernel truncated_prior_quantiles(dist_code::Int64, p1::Float64, p2::Float64,
    upper::Float64, probs::AbstractVector{Float64}) = begin
    quantiles = begin
        f_low = dist_code == 2 ? normal(p1, p2).cdf(0.0) : 0.0
        f_high = isfinite(upper) ? (
            dist_code == 0 ? lognormal(p1, p2).cdf(upper) :
            dist_code == 1 ? exp(gamma(p1, p2).logcdf(upper)) :
            dist_code == 2 ? normal(p1, p2).cdf(upper) : NaN
        ) : 1.0
        out = zeros(length(probs))
        for k in 1:length(probs)
            target = f_low + probs[k] * (f_high - f_low)
            lo = 0.0
            hi = isfinite(upper) ? upper : (
                dist_code == 0 ? exp(p1 + 12.0 * p2) :
                dist_code == 1 ? (p1 + 12.0 * sqrt(p1)) / p2 :
                max(1.0, p1 + 12.0 * p2)
            )
            for _ in 1:32
                if !isfinite(upper)
                    c_hi = dist_code == 0 ? lognormal(p1, p2).cdf(hi) :
                           dist_code == 1 ? exp(gamma(p1, p2).logcdf(hi)) :
                           normal(p1, p2).cdf(hi)
                    if c_hi < target
                        hi = hi * 2.0
                    end
                end
            end
            for _ in 1:64
                mid = 0.5 * (lo + hi)
                c_mid = dist_code == 0 ? lognormal(p1, p2).cdf(mid) :
                        dist_code == 1 ? exp(gamma(p1, p2).logcdf(mid)) :
                        normal(p1, p2).cdf(mid)
                if c_mid < target
                    lo = mid
                else
                    hi = mid
                end
            end
            out[k] = 0.5 * (lo + hi)
        end
        out
    end
    return quantiles
end

# Riutort-Mayol et al. (2023) GP basis count M and boundary factor L
# (`gp_approx_constants` and `gp_basis_settings` in R/create.R), reusing
# `gp_noise_terms` from `primary.jl`. Pass negative `basis_prop` or
# `boundary_scale` when unset (`NULL` in R) so they are chosen from the 5% and
# 95% quantiles of the truncated length-scale prior. Returns `[M, L, noise_terms]`.
@kernel gp_basis_settings(gp_on::Bool, estimate_r::Int64, gp_stationary::Bool,
    gp_future_fixed::Bool, n_time::Int64, n_centre::Int64, seeding_time::Int64,
    gp_fixed_from::Int64, gp_type::Int64, nu::Float64, basis_prop::Float64,
    boundary_scale::Float64, ls_dist::Int64, ls_p1::Float64, ls_p2::Float64,
    ls_upper::Float64) = begin
    noise_terms = gp_noise_terms(gp_on, estimate_r, gp_stationary,
        gp_future_fixed, n_time, n_centre, seeding_time, gp_fixed_from)
    ls_q = truncated_prior_quantiles(ls_dist, ls_p1, ls_p2, ls_upper, [0.05, 0.95])
    settings = begin
        S = max(noise_terms - 1, 1) / 2.0
        periodic = gp_type == 1
        m_factor = periodic ? 3.72 :
            (gp_type == 0 || !isfinite(nu)) ? 1.75 :
            nu == 2.5 ? 2.65 :
            nu == 0.5 ? 8.6 : 3.42
        c_factor = periodic ? NaN :
            (gp_type == 0 || !isfinite(nu)) ? 3.2 :
            nu == 2.5 ? 4.1 : 4.5
        L = boundary_scale > 0.0 ? boundary_scale :
            (periodic ? 1.5 : max(1.2, c_factor * ls_q[2] / S))
        b_factor = periodic ? 1.0 : L
        M = basis_prop > 0.0 ? ceil(noise_terms * basis_prop) :
            ceil(m_factor * b_factor * S / ls_q[1])
        out = zeros(3)
        out[1] = max(1.0, M)
        out[2] = L
        out[3] = Float64(noise_terms)
        out
    end
    return settings
end
