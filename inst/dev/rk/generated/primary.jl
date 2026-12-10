# EpiNow2's estimate_infections and estimate_secondary models as two
# ReactiveKernelsPPL programs, derived from EpiNow2 main 5f089a4d (and
# 636d4b43 for estimate_secondary), MIT EpiForecasts. R_to_r's Newton method
# carries upstream Apache-2.0 CDCgov provenance. Domain-specific source; the
# owner is the downstream EpiNow2 RK port.
#
# ReactiveKernelsPPL declares the parameters, with Stan's transforms and
# Jacobians, and scores the priors and the observations. The @kernel functions
# below are EpiNow2's own epidemiology, which the programs call; the @rkppl
# submodels before the programs are the statements both programs share.
using ReactiveKernels
using ReactiveKernelsPPL
import SpecialFunctions
using ReactiveKernelsDistributionKernels.DistributionKernelSources:
    lognormal, gamma, weibull, loggamma

# Upstream get_delay_rev_pmf's composition of one delay type, before its
# truncation and reversal: the type's components convolved in order. Type d
# holds components delay_types_groups[d]:(delay_types_groups[d + 1] - 1).
# component_pmf holds every nonparametric segment (the first n_np_values
# entries, as delay_np_pmf_groups slices them) followed by each parametric
# delay's PMF of delay_max + 1 entries. Component c is nonparametric segment
# delay_types_id[c], or parametric delay delay_types_id[c] when
# delay_types_p[c] is nonzero.
@kernel composed_delay_pmf(component_pmf::AbstractVector{Float64},
    n_np_values::Int64,
    delay_np_pmf_groups::AbstractVector{Int64},
    delay_max::AbstractVector{Int64},
    delay_types_groups::AbstractVector{Int64},
    delay_types_id::AbstractVector{Int64},
    delay_types_p::AbstractVector{Int64}, delay_id::Int64) = begin
    pmf = begin
        first_c = delay_types_groups[delay_id]
        last_c = delay_types_groups[delay_id + 1] - 1
        len = 1
        for c in first_c:last_c
            id = delay_types_id[c]
            m = 0
            if delay_types_p[c] != 0
                m = delay_max[id] + 1
            else
                m = delay_np_pmf_groups[id + 1] - delay_np_pmf_groups[id]
            end
            len += m - 1
        end
        out = zeros(len)
        n = 0
        for c in first_c:last_c
            id = delay_types_id[c]
            start = 0
            m = 0
            if delay_types_p[c] != 0
                start = n_np_values + 1
                for e in 1:(id - 1)
                    start += delay_max[e] + 1
                end
                m = delay_max[id] + 1
            else
                start = delay_np_pmf_groups[id]
                m = delay_np_pmf_groups[id + 1] - start
            end
            if n == 0
                for j in 1:m
                    out[j] = component_pmf[start + j - 1]
                end
            else
                previous = zeros(n)
                for i in 1:n
                    previous[i] = out[i]
                end
                for i in 1:(n + m - 1)
                    out[i] = 0.0
                end
                for i in 1:n
                    for j in 1:m
                        out[i + j - 1] += previous[i] * component_pmf[start + j - 1]
                    end
                end
            end
            n = n == 0 ? m : n + m - 1
        end
        out
    end
    return pmf
end

# Upstream discretised_pmf for every parametric delay, one after another:
# primarycensored_sone_pmf_vectorized with a uniform primary window of one
# day, L = 0 and D = delay_max + 1, shifted by an optional integer per-delay
# shift (delay_shift[d], defaulting to 0 when delay_shift is empty or shorter;
# entry k is P(k - 1 <= U + X + shift < k), renormalised over lags
# 0:delay_max[d], matching BRM's censored_pmf(...; shift) convention).
# A serial interval fitted to "SI + 6 d" carries shift = -6. When shift == 0
# every operation matches the unshifted path bit for bit. The censored log CDF
# comes from the closed-form terms (primarycensored_uniform_lcdf_from_terms).
# delay_dist 1 is the lognormal (meanlog, sdlog), 2 the gamma (shape, rate)
# and 3 the Weibull (shape, scale). Any other code gives an undefined (NaN)
# PMF.
#
# Where the CDF saturates, the log CDF follows primarycensored after 1.6.0
# (epinowcast/primarycensored#396), not the 1.6.0 that EpiNow2 vendors: it is
# capped at 0, and a day over which it does not increase has no mass (-Inf in
# log), where Stan's log_diff_exp gives NaN. Otherwise rounding noise of a
# few ulp around 0 makes a mass NaN for a narrow delay, such as a lognormal
# with sdlog below about 0.15, and the convolution carries it to every report.
@kernel shifted_parametric_delay_pmf(delay_params::AbstractVector{Float64},
    delay_max::AbstractVector{Int64}, delay_dist::AbstractVector{Int64},
    delay_params_groups::AbstractVector{Int64},
    delay_shift::AbstractVector{Int64}) = begin
    pmf = begin
        len = 0
        for d in eachindex(delay_max)
            len += delay_max[d] + 1
        end
        out = zeros(len)
        offset = 0
        for d in eachindex(delay_max)
            n = delay_max[d] + 1
            a = delay_params[delay_params_groups[d]]
            b = delay_params[delay_params_groups[d] + 1]
            shift = d <= length(delay_shift) ? delay_shift[d] : 0
            # Stan's log1m_exp switches formula at LOG_HALF = log(0.5).
            log_half = -0.6931471805599453
            # Evaluate closed-form integral terms at t = -1, 0, 1, ..., n
            # (index idx = t + 2), shifted to x = t - shift; x <= 0 gives -Inf.
            terms1 = zeros(n + 2)
            terms2 = zeros(n + 2)
            for idx in 1:(n + 2)
                x_int = (idx - 2) - shift
                if x_int <= 0
                    terms1[idx] = -Inf
                    terms2[idx] = -Inf
                else
                    x = 1.0 * x_int
                    if delay_dist[d] == 1
                        # lognormal_lcdf_underflows guards both terms.
                        shifted = a + b * b
                        terms1[idx] = (log(x) - a) / b < -38 ? -Inf :
                            log(x) + log(lognormal(a, b).cdf(x))
                        terms2[idx] = (log(x) - shifted) / b < -38 ? -Inf :
                            a + 0.5 * b * b + log(lognormal(shifted, b).cdf(x))
                    elseif delay_dist[d] == 2
                        # log P(a + 1, b x) as upstream: log_diff_exp of
                        # log P(a, b x) and the log of (b x)^a e^(-b x) / Gamma(a + 1).
                        log_f = gamma(a, b).logcdf(x)
                        log_g = a * log(b * x) - b * x - loggamma(a + 1)
                        gap = log_g - log_f
                        terms1[idx] = log(x) + log_f
                        terms2[idx] = log(a) - log(b) + (log_f <= log_g ?
                            (log_f == log_g && log_f < Inf ? -Inf : NaN) :
                            log_f + (gap > log_half ? log(-expm1(gap)) :
                                log1p(-exp(gap))))
                    elseif delay_dist[d] == 3
                        # Upstream's log_weibull_g: log P(1 + 1/a, (x/b)^a) +
                        # lgamma(1 + 1/a), here as the rate-one gamma log CDF.
                        k = 1 + 1 / a
                        terms1[idx] = log(x) + weibull(a, b).logcdf(x)
                        terms2[idx] = log(b) + gamma(k, 1.0).logcdf((x / b)^a) +
                            loggamma(k)
                    else
                        terms1[idx] = NaN
                        terms2[idx] = NaN
                    end
                end
            end
            # lcdf[j] is log F_c(day - shift) for day = j - 1 in 0..n.
            # When shift >= 0, lcdf[1] == -Inf.
            lcdf = zeros(n + 1)
            for j in 1:(n + 1)
                # log_sum_exp(terms_d[1], terms_q[2]) and
                # log_sum_exp(terms_q[1], terms_d[2]), with q = day - 1.
                a1 = terms1[j + 1]
                b1 = terms2[j]
                log_a = a1 == -Inf ? b1 : (b1 == -Inf ? a1 :
                    (a1 > b1 ? a1 + rk_log1pexp(b1 - a1) : b1 + rk_log1pexp(a1 - b1)))
                a2 = terms1[j]
                b2 = terms2[j + 1]
                log_b = a2 == -Inf ? b2 : (b2 == -Inf ? a2 :
                    (a2 > b2 ? a2 + rk_log1pexp(b2 - a2) : b2 + rk_log1pexp(a2 - b2)))
                # Stan's log_diff_exp, as upstream; log(pwindow) is 0. The
                # cap is a comparison, not fmin, so a NaN stays NaN.
                gap = log_b - log_a
                log_cdf = log_a == -Inf && log_b == -Inf ? -Inf :
                    (log_a <= log_b ? (log_a == log_b ? -Inf : NaN) :
                        log_a + (gap > log_half ? log(-expm1(gap)) : log1p(-exp(gap))))
                lcdf[j] = log_cdf > 0 ? 0.0 : log_cdf
            end
            lcdf0 = lcdf[1]
            lcdfn = lcdf[n + 1]
            gap_n = lcdf0 - lcdfn
            normaliser = lcdf0 == -Inf ? lcdfn :
                (lcdfn <= lcdf0 ? -Inf :
                    lcdfn + (gap_n > log_half ? log(-expm1(gap_n)) :
                        log1p(-exp(gap_n))))
            for day in 1:n
                # primarycensored_log_cdf_diff: no mass where the log CDF
                # does not increase; a NaN still propagates.
                prev = lcdf[day]
                curr = lcdf[day + 1]
                gap = prev - curr
                increment = prev == -Inf ? curr :
                    (curr <= prev ? -Inf :
                        curr + (gap > log_half ? log(-expm1(gap)) :
                            log1p(-exp(gap))))
                out[offset + day] = exp(increment - normaliser)
            end
            offset += n
        end
        out
    end
    return pmf
end

# Unshifted wrapper keeping the original 4-argument signature for reuse callers.
@kernel parametric_delay_pmf(delay_params::AbstractVector{Float64},
    delay_max::AbstractVector{Int64}, delay_dist::AbstractVector{Int64},
    delay_params_groups::AbstractVector{Int64}) = begin
    pmf = shifted_parametric_delay_pmf(delay_params, delay_max, delay_dist,
        delay_params_groups, zeros(Int64, 0))
    return pmf
end

# The one vector composed_delay_pmf reads: the first n_np_values entries of
# the nonparametric PMFs (where delay_np_pmf_groups ends them, as upstream
# indexes them, so a shorter vector fails its bounds check instead of reading
# parametric mass), then the parametric PMFs.
@kernel delay_component_vector(np_pmf::AbstractVector{Float64},
    n_np_values::Int64,
    p_pmf::AbstractVector{Float64}) = begin
    values = begin
        out = zeros(n_np_values + length(p_pmf))
        for k in 1:n_np_values
            out[k] = np_pmf[k]
        end
        for k in eachindex(p_pmf)
            out[n_np_values + k] = p_pmf[k]
        end
        out
    end
    return values
end

# Upstream get_delay_rev_pmf for the generation time (left_truncate = 1):
# the mass at lag zero is dropped, the rest renormalised and reversed, so the
# last entry (lag zero) is zero.
@kernel rev_generation_pmf(generation_pmf::AbstractVector{Float64}) = begin
    rev = begin
        mass = 0.0
        for k in 2:length(generation_pmf)
            mass += generation_pmf[k]
        end
        g = zeros(length(generation_pmf))
        for k in 2:length(generation_pmf)
            g[length(generation_pmf) - k + 1] = generation_pmf[k] / mass
        end
        g
    end
    return rev
end

# Upstream get_delay_rev_pmf for the reporting delay (no truncation, no
# cumulation): the composed PMF of delay type delay_id, reversed. Delay id 0,
# as upstream's any nonzero test reads it, selects no delay: an empty PMF.
@kernel reporting_rev_pmf(component_pmf::AbstractVector{Float64},
    n_np_values::Int64,
    delay_np_pmf_groups::AbstractVector{Int64},
    delay_max::AbstractVector{Int64},
    delay_types_groups::AbstractVector{Int64},
    delay_types_id::AbstractVector{Int64},
    delay_types_p::AbstractVector{Int64}, delay_id::Int64) = begin
    pmf = delay_id != 0 ?
        composed_delay_pmf(component_pmf, n_np_values, delay_np_pmf_groups,
            delay_max, delay_types_groups, delay_types_id, delay_types_p,
            delay_id) :
        zeros(0)
    rev = begin
        out = zeros(length(pmf))
        for k in eachindex(pmf)
            out[length(pmf) - k + 1] = pmf[k]
        end
        out
    end
    return rev
end

# Upstream get_delay_rev_pmf for the truncation delay (cumulative = 1): the
# composed PMF's running sum, reversed. Delay id 0 selects no truncation.
@kernel truncation_rev_cmf(component_pmf::AbstractVector{Float64},
    n_np_values::Int64,
    delay_np_pmf_groups::AbstractVector{Int64},
    delay_max::AbstractVector{Int64},
    delay_types_groups::AbstractVector{Int64},
    delay_types_id::AbstractVector{Int64},
    delay_types_p::AbstractVector{Int64}, delay_id::Int64) = begin
    pmf = delay_id != 0 ?
        composed_delay_pmf(component_pmf, n_np_values, delay_np_pmf_groups,
            delay_max, delay_types_groups, delay_types_id, delay_types_p,
            delay_id) :
        zeros(0)
    cmf = begin
        out = zeros(length(pmf))
        running = 0.0
        for k in eachindex(pmf)
            running += pmf[k]
            out[length(pmf) - k + 1] = running
        end
        out
    end
    return cmf
end

# The reversed generation time from given delay parameters: upstream's
# generated quantities rebuild it from delay parameters drawn with
# normal_lb_rng, and estimated nonparametric delays at their current values.
@kernel shifted_sampled_generation_rev_pmf(np_pmf::AbstractVector{Float64},
    n_np_values::Int64,
    delay_params::AbstractVector{Float64}, delay_max::AbstractVector{Int64},
    delay_dist::AbstractVector{Int64},
    delay_params_groups::AbstractVector{Int64},
    delay_shift::AbstractVector{Int64},
    delay_np_pmf_groups::AbstractVector{Int64},
    delay_types_groups::AbstractVector{Int64},
    delay_types_id::AbstractVector{Int64}, delay_types_p::AbstractVector{Int64},
    delay_id::Int64) = begin
    p_pmf = shifted_parametric_delay_pmf(delay_params, delay_max, delay_dist,
        delay_params_groups, delay_shift)
    component_pmf = delay_component_vector(np_pmf, n_np_values, p_pmf)
    generation_pmf = composed_delay_pmf(component_pmf, n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id)
    rev = rev_generation_pmf(generation_pmf)
    return rev
end

@kernel sampled_generation_rev_pmf(np_pmf::AbstractVector{Float64},
    n_np_values::Int64,
    delay_params::AbstractVector{Float64}, delay_max::AbstractVector{Int64},
    delay_dist::AbstractVector{Int64},
    delay_params_groups::AbstractVector{Int64},
    delay_np_pmf_groups::AbstractVector{Int64},
    delay_types_groups::AbstractVector{Int64},
    delay_types_id::AbstractVector{Int64}, delay_types_p::AbstractVector{Int64},
    delay_id::Int64) = begin
    rev = shifted_sampled_generation_rev_pmf(np_pmf, n_np_values,
        delay_params, delay_max, delay_dist, delay_params_groups,
        zeros(Int64, 0), delay_np_pmf_groups, delay_types_groups,
        delay_types_id, delay_types_p, delay_id)
    return rev
end

# Upstream combine_np_pmf: estimated nonparametric delays are Dirichlet draws
# through gamma(alpha, 1) raw values, normalised within each segment
# delay_np_est_groups[i]:(delay_np_est_groups[i + 1] - 1) and written to
# delay_np_pmf at delay_np_est_pos; every other entry stays fixed.
@kernel combined_np_pmf(delay_np_pmf::AbstractVector{Float64},
    delay_np_est_groups::AbstractVector{Int64},
    delay_np_est_pos::AbstractVector{Int64},
    delay_np_est_raw::AbstractVector{Float64}) = begin
    pmf = begin
        out = zeros(length(delay_np_pmf))
        for k in eachindex(delay_np_pmf)
            out[k] = delay_np_pmf[k]
        end
        for i in 1:(length(delay_np_est_groups) - 1)
            segment_sum = 0.0
            for j in delay_np_est_groups[i]:(delay_np_est_groups[i + 1] - 1)
                segment_sum += delay_np_est_raw[j]
            end
            for j in delay_np_est_groups[i]:(delay_np_est_groups[i + 1] - 1)
                out[delay_np_est_pos[j]] = delay_np_est_raw[j] / segment_sum
            end
        end
        out
    end
    return pmf
end

# Upstream calculate_Rt (Cori et al.): each day's infections over 1e-5 plus
# its infectiousness, the lag-zero term included, averaged over the
# 2 smooth + 1 days around it (within the series) when smooth is nonzero.
@kernel cori_rt(infections::AbstractVector{Float64}, seeding_time::Int64,
    gt_rev_pmf::AbstractVector{Float64}, smooth::Int64) = begin
    rt = begin
        n = length(infections) - seeding_time
        raw = zeros(n)
        for day in 1:n
            t = seeding_time + day
            infectiousness = 1e-5
            total = 0.0
            for k in 0:min(length(gt_rev_pmf) - 1, t - 1)
                total += infections[t - k] * gt_rev_pmf[length(gt_rev_pmf) - k]
            end
            infectiousness += total
            raw[day] = infections[t] / infectiousness
        end
        out = zeros(n)
        for s in 1:n
            if smooth != 0
                window = 0.0
                total = 0.0
                for i in max(1, s - smooth):min(n, s + smooth)
                    total += raw[i]
                    window += 1
                end
                out[s] = total / window
            else
                out[s] = raw[s]
            end
        end
        out
    end
    return rt
end

# Upstream setup_noise: the number of GP noise terms. With back-calculation
# the noise covers every day, seeding included; with future_fixed it stops at
# fixed_from days into the forecast.
@kernel gp_noise_terms(gp_on::Bool, estimate_r::Int64, gp_stationary::Bool,
    gp_future_fixed::Bool, n_time::Int64, n_centre::Int64,
    seeding_time::Int64, gp_fixed_from::Int64) = begin
    noise_time = estimate_r != 0 ? (gp_stationary ? n_time : n_time - 1) :
        seeding_time + n_time
    terms = gp_on ? (gp_future_fixed ?
        noise_time - (n_time - n_centre) + gp_fixed_from : noise_time) : 0
    return terms
end

# Upstream setup_gp: the data-only basis PHI, a Matrix with one row per time
# (gp_dimension rows, times rescaled to [-1, 1]) and one column per
# coefficient. The periodic kernel (gp_type 1) has a cosine and a sine column
# per harmonic of w0, the others the Hilbert-space eigenfunctions of [-L, L].
# The model states the noise as the product PHI * coefficients, which runs as
# BLAS gemv natively and under Enzyme, and which cpp_source translates
# (rkppl-use §11).
@kernel gp_basis_table(gp_on::Bool, gp_type::Int64, gp_M::Int64,
    gp_L::Float64, w0::Float64, gp_dimension::Int64) = begin
    table = begin
        count = gp_type == 1 ? 2 * gp_M : gp_M
        out = zeros(gp_on ? gp_dimension : 0, gp_on ? count : 0)
        if gp_on
            x = zeros(gp_dimension)
            centre = 0.0
            for t in 1:gp_dimension
                x[t] = t
                centre += x[t]
            end
            centre /= gp_dimension
            for t in 1:gp_dimension
                x[t] = 2 * (x[t] - centre) / (gp_dimension - 1)
            end
            for j in 1:gp_M
                for t in 1:gp_dimension
                    if gp_type == 1
                        angle = (w0 * x[t]) * j
                        out[t, j] = cos(angle)
                        out[t, gp_M + j] = sin(angle)
                    else
                        out[t, j] =
                            sin(pi / (2 * gp_L) * (x[t] + gp_L) * j) /
                            sqrt(gp_L)
                    end
                end
            end
        end
        out
    end
    return table
end

# Upstream update_gp's spectral weights for the length scale rescaled to the
# basis times: 0 squared exponential, 1 periodic, 2 the Matérn of order nu
# (0.5, 1.5 or 2.5). Upstream rejects any other combination; the weights,
# and so the density, are then undefined (NaN).
@kernel gp_spectral_weights(gp_on::Bool, gp_type::Int64, nu::Float64,
    gp_M::Int64, gp_L::Float64, gp_alpha::Float64, gp_rho::Float64,
    gp_dimension::Int64) = begin
    weights = begin
        out = zeros(gp_on ? (gp_type == 1 ? 2 * gp_M : gp_M) : 0)
        if gp_on
            rho = 2 * gp_rho / max(gp_dimension - 1, 1)
            if gp_type == 0
                # EpiNow2 diagSPD_EQ: square root of the SE spectrum.
                factor = gp_alpha * sqrt(sqrt(2 * pi) * rho)
                exponent = -0.25 * (rho * pi / 2 / gp_L)^2
                for j in 1:gp_M
                    out[j] = factor * exp(exponent * j * j)
                end
            elseif gp_type == 1
                a = 1 / (rho * rho)
                for j in 1:gp_M
                    scaled = SpecialFunctions.besselix(j, a)
                    # A harmonic that underflows has no contribution. The
                    # lazy arm avoids differentiating sqrt at exactly zero.
                    weight = scaled == 0.0 ? 0.0 : gp_alpha * sqrt(2 * scaled)
                    out[j] = weight
                    out[gp_M + j] = weight
                end
            elseif gp_type == 2 && nu == 1.5
                # diagSPD_Matern32.
                factor = 2 * gp_alpha * (sqrt(3.0) / rho)^1.5
                for j in 1:gp_M
                    index = pi / (2 * gp_L) * j
                    out[j] = factor / (3 / (rho * rho) + index * index)
                end
            elseif gp_type == 2 && nu == 0.5
                # diagSPD_Matern12: alpha sqrt(2 / (1 / rho + rho index^2)).
                for j in 1:gp_M
                    index = pi / (2 * gp_L) * j
                    out[j] = gp_alpha *
                        sqrt(2 / (1 / rho + rho * (index * index)))
                end
            elseif gp_type == 2 && nu == 2.5
                # diagSPD_Matern52: alpha sqrt(16 (sqrt(5) / rho)^5 /
                # (3 (5 / rho^2 + index^2)^3)).
                factor = 16 * (sqrt(5.0) / rho)^5
                for j in 1:gp_M
                    index = pi / (2 * gp_L) * j
                    out[j] = gp_alpha *
                        sqrt(factor / (3 * (5 / (rho * rho) + index * index)^3))
                end
            else
                for j in 1:gp_M
                    out[j] = NaN
                end
            end
        end
        out
    end
    return weights
end

# Upstream update_Rt: log R is log R_mean, centred over the first n_centre
# days, plus the breakpoint effects and the GP. A stationary GP adds its noise
# (holding its last value); a nonstationary one its cumulated increments from
# 0, holding the level after the last increment. Rt exists only when R_mean
# does (estimate_r).
@kernel log_rt_path(R_mean::AbstractVector{Float64},
    bp_effects::AbstractVector{Float64},
    breakpoints::AbstractVector{Int64}, n_centre::Int64,
    gp_noise::AbstractVector{Float64},
    gp_on::Bool, gp_stationary::Bool, n_time::Int64) = begin
    gp_path = begin
        path = zeros(n_time)
        if gp_on
            if gp_stationary
                for t in 1:n_time
                    path[t] = gp_noise[min(t, length(gp_noise))]
                end
            else
                level = 0.0
                for t in 2:n_time
                    if t - 1 <= length(gp_noise)
                        level += gp_noise[t - 1]
                    end
                    path[t] = level
                end
            end
        end
        path
    end
    breakpoint_levels = begin
        levels = zeros(length(bp_effects) + 1)
        for j in eachindex(bp_effects)
            levels[j + 1] = levels[j] + bp_effects[j]
        end
        levels
    end
    log_R = begin
        bp_n = length(bp_effects)
        centre = 0.0
        if bp_n > 0
            for t in 1:n_centre
                centre += breakpoint_levels[breakpoints[t]]
            end
            centre /= n_centre
        end
        if !gp_stationary
            gp_total = 0.0
            for t in 1:n_centre
                gp_total += gp_path[t]
            end
            centre += gp_total / n_centre
        end
        path = zeros(length(R_mean) > 0 ? n_time : 0)
        log_mean = length(R_mean) > 0 ? log(R_mean[1]) : 0.0
        for t in eachindex(path)
            # The builders retain labels even when breakpoints are disabled.
            effect = bp_n > 0 ? breakpoint_levels[breakpoints[t]] : 0.0
            path[t] = log_mean - centre + effect + gp_path[t]
        end
        path
    end
    return log_R
end

# Upstream R_to_r: the growth rate r with R * sum_k g_k exp(-r k) = 1, by
# Newton's method from the first-order guess (R - 1) / (R mean_gt), at most
# growth_max_steps steps, until a step is within growth_tolerance.
@kernel growth_rate(reproduction_number::Float64,
    gt_rev_pmf::AbstractVector{Float64},
    growth_tolerance::Float64, growth_max_steps::Int64) = begin
    r = begin
        mean_gt = 0.0
        for k in 0:(length(gt_rev_pmf) - 1)
            mean_gt += gt_rev_pmf[length(gt_rev_pmf) - k] * k
        end
        r = max((reproduction_number - 1) / (reproduction_number * mean_gt), -1.0)
        step = growth_tolerance + 1.0
        iteration = 0
        while iteration < growth_max_steps && abs(step) > growth_tolerance
            s0 = 0.0
            s1 = 0.0
            for k in 0:(length(gt_rev_pmf) - 1)
                term = gt_rev_pmf[length(gt_rev_pmf) - k] * exp(-r * k)
                s0 += term
                s1 += term * k
            end
            step = (reproduction_number * s0 - 1) / (-reproduction_number * s1)
            r -= step
            iteration += 1
        end
        r
    end
    return r
end

# Upstream's initial_infections_guess: the log of the mean of the first
# (at most initial_window) cases, at least 0; 0 with no cases.
@kernel initial_infections_guess(cases::AbstractVector{Int64},
    initial_window::Int64) = begin
    guess = begin
        initial_count = min(length(cases), initial_window)
        initial_total = 0.0
        for i in 1:initial_count
            initial_total += cases[i]
        end
        if initial_count == 0
            0.0
        else
            max(0.0, log(initial_total / initial_count))
        end
    end
    return guess
end

# Upstream generate_infections and deconvolve_infections. With estimate_r the
# seed exp(initial_infections - growth seeding_time) (divided by the fraction
# observed with obs_scale), or with initial_as_scale off exp(initial_infections)
# as given, grows by exp(growth) per seeding day, then each day
# is R times its infectiousness. The carry is the cumulative count of
# infections before day t, seeds included; it is read only where depletion
# applies: every day with use_pop 2, and with use_pop 1 the last future_time
# days. There the susceptibles are fmax(pop_floor, population - cumulative)
# and the new infections susceptible * fmax(0, 1 - exp(-R * infectiousness /
# susceptible)). Each fmax takes its second argument, with its gradient,
# when that is at least the first, as upstream's adjoint does.
# With back-calculation, 1e-5 plus shifted_cases without the GP (upstream's
# fixed); with it, shifted_cases times exp(noise) for backcalc_prior 1, a
# random walk (the previous day times exp(noise)) for 2 after the first day
# (which is backcalc_prior 1's), exp(noise) alone for 0; any other prior
# leaves 1e-5.
@kernel latent_infections(estimate_r::Int64, gp_on::Bool,
    backcalc_prior::Int64, shifted_cases::AbstractVector{Float64},
    gp_noise::AbstractVector{Float64},
    initial_infections::AbstractVector{Float64},
    growth::Float64, seeding_time::Int64, n_time::Int64, obs_scale::Bool,
    fraction::Float64, R::AbstractVector{Float64},
    gt_rev_pmf::AbstractVector{Float64},
    use_pop::Int64, future_time::Int64, population::Float64,
    pop_floor::Float64, initial_as_scale::Bool) = begin
    first_seed = if estimate_r == 0
        if !gp_on
            1e-5 + shifted_cases[1]
        elseif backcalc_prior == 1 || backcalc_prior == 2
            1e-5 + shifted_cases[1] * exp(gp_noise[1])
        elseif backcalc_prior == 0
            1e-5 + exp(gp_noise[1])
        else
            1e-5
        end
    elseif initial_as_scale
        seed = exp(initial_infections[1] - growth * seeding_time)
        obs_scale ? seed / fraction : seed
    else
        exp(initial_infections[1])
    end
    infections = scan(2:(seeding_time + n_time); init = first_seed,
        history = [first_seed]) do cumulative, t, earlier
        next = if estimate_r == 0
            if !gp_on
                1e-5 + shifted_cases[t]
            elseif backcalc_prior == 2
                earlier[t - 1] * exp(gp_noise[t])
            elseif backcalc_prior == 1
                1e-5 + shifted_cases[t] * exp(gp_noise[t])
            elseif backcalc_prior == 0
                1e-5 + exp(gp_noise[t])
            else
                1e-5
            end
        elseif t <= seeding_time
            earlier[t - 1] * exp(growth)
        else
            day = t - seeding_time
            # The left-truncated generation time has zero mass at lag zero.
            # The zero current-day summand therefore need not read an
            # unwritten current scan cell.
            infectiousness = sum(
                earlier[t - k] * gt_rev_pmf[length(gt_rev_pmf) - k]
                for k in 1:min(length(gt_rev_pmf) - 1, t - 1); init = 0.0)
            if use_pop == 2 || (use_pop == 1 && day > n_time - future_time)
                remaining = population - cumulative
                susceptible = remaining >= pop_floor ? remaining : pop_floor
                infected = -expm1(-(R[day] * infectiousness / susceptible))
                susceptible * (infected >= 0.0 ? infected : 0.0)
            else
                R[day] * infectiousness
            end
        end
        (cumulative + next, next)
    end
    return infections
end

# Upstream calculate_growth, on the generation time of the Rt path or of
# back-calculation. growth_method 0: the log differences of the infections
# after seeding. 1 (Parag et al.): those of 1e-5 plus the log
# infectiousness, shifted back by the mean generation time rounded half
# away from zero, with NaN for the last ones. Upstream rejects any other
# method; it gives NaN here.
@kernel growth_rates(infections::AbstractVector{Float64}, seeding_time::Int64,
    gt_rev_pmf::AbstractVector{Float64}, growth_method::Int64) = begin
    r = begin
        n = length(infections) - seeding_time
        out = zeros(n - 1)
        if growth_method == 0
            for i in 1:(n - 1)
                out[i] = log(infections[seeding_time + i + 1]) -
                    log(infections[seeding_time + i])
            end
        elseif growth_method == 1
            g = length(gt_rev_pmf)
            mean_generation = 0.0
            for j in 1:g
                mean_generation += (g - j + 1) * gt_rev_pmf[j]
            end
            shift = floor(Int, mean_generation + 0.5)
            log_infectiousness = zeros(n)
            for s in 1:n
                t = seeding_time + s
                total = 0.0
                for k in 0:min(g - 1, t - 1)
                    total += infections[t - k] * gt_rev_pmf[g - k]
                end
                log_infectiousness[s] = 1e-5 + log(total)
            end
            for i in 1:(n - 1 - shift)
                out[i] = log_infectiousness[i + shift + 1] - log_infectiousness[i + shift]
            end
            for i in (n - shift):(n - 1)
                out[i] = NaN
            end
        else
            for i in 1:(n - 1)
                out[i] = NaN
            end
        end
        out
    end
    return r
end

# Upstream convolve_to_report: day d of n is the values at t = offset + d
# convolved with the reversed delay PMF, or the value at t itself without a
# delay.
@kernel convolved_reports(values::AbstractVector{Float64},
    rev_pmf::AbstractVector{Float64}, offset::Int64, n::Int64) = begin
    reports = begin
        out = zeros(n)
        for day in 1:n
            t = offset + day
            if length(rev_pmf) == 0
                out[day] = values[t]
            else
                total = 0.0
                for lag in 0:min(length(rev_pmf) - 1, t - 1)
                    total += values[t - lag] * rev_pmf[length(rev_pmf) - lag]
                end
                out[day] = total
            end
        end
        out
    end
    return reports
end

# Upstream day_of_week_effect: with week_effect > 1, each day times
# week_effect times the simplex entry of its day of the week.
@kernel day_of_week_effect(reports::AbstractVector{Float64},
    week_effect::Int64, week_simplex::AbstractVector{Float64},
    day_of_week::AbstractVector{Int64}) = begin
    weekly = begin
        out = zeros(length(reports))
        for day in eachindex(out)
            out[day] = reports[day]
            if week_effect > 1
                out[day] = out[day] * (week_effect * week_simplex[day_of_week[day]])
            end
        end
        out
    end
    return weekly
end

# Upstream scale_obs: with obs_scale, each day times the fraction observed.
@kernel scaled_reports(reports::AbstractVector{Float64}, obs_scale::Bool,
    fraction::Float64) = begin
    scaled = begin
        out = zeros(length(reports))
        for day in eachindex(out)
            out[day] = reports[day]
            if obs_scale
                out[day] = out[day] * fraction
            end
        end
        out
    end
    return scaled
end

# Upstream calculate_secondary. With cumulative, day i > 1 starts from the
# previous observation, or from the previous day's value after `predict`;
# historic adds the convolved primary, or subtracts it and keeps the
# remainder if positive, else 0 (upstream's fmax(0, .)); current adds or
# subtracts the scaled primary; every day adds 1e-6.
@kernel secondary_reports(scaled::AbstractVector{Float64},
    convolved::AbstractVector{Float64}, obs::AbstractVector{Int64},
    cumulative::Bool, historic::Bool, primary_hist_additive::Bool,
    current::Bool, primary_current_additive::Bool, predict::Int64) = begin
    secondary = begin
        out = zeros(length(scaled))
        for i in eachindex(out)
            if cumulative && i > 1
                if i > predict
                    out[i] = out[i - 1]
                else
                    out[i] = obs[i - 1]
                end
            end
            if historic
                if primary_hist_additive
                    out[i] = out[i] + convolved[i]
                else
                    remaining = out[i] - convolved[i]
                    out[i] = remaining > 0 ? remaining : 0.0
                end
            end
            if current
                if primary_current_additive
                    out[i] = out[i] + scaled[i]
                else
                    out[i] = out[i] - scaled[i]
                end
            end
            out[i] = 1e-6 + out[i]
        end
        out
    end
    return secondary
end

# Upstream truncate_obs and accumulate_reports: the observed window is the
# first n_centre days; with a truncation delay its last days are multiplied by
# the reversed cumulative truncation PMF. A nonzero accumulate[i] then adds
# day i's (already accumulated) reports to day i + 1, within the window.
@kernel observed_reports(reports::AbstractVector{Float64}, n_centre::Int64,
    truncation_rev_cmf::AbstractVector{Float64}, any_accumulate::Bool,
    accumulate::AbstractVector{Int64}) = begin
    observed = begin
        out = zeros(n_centre)
        for day in 1:n_centre
            out[day] = reports[day]
        end
        joint = min(n_centre, length(truncation_rev_cmf))
        for j in 1:joint
            out[n_centre - joint + j] = out[n_centre - joint + j] *
                truncation_rev_cmf[length(truncation_rev_cmf) - joint + j]
        end
        if any_accumulate
            for i in 1:(n_centre - 1)
                if accumulate[i] != 0
                    out[i + 1] = out[i + 1] + out[i]
                end
            end
        end
        out
    end
    return observed
end

# The positions, within a vector of per-parameter codes, of one code: the
# parameters whose prior is that family.
@kernel family_rows(codes::AbstractVector{Int64}, code::Int64) = begin
    rows = begin
        n = 0
        for k in eachindex(codes)
            if codes[k] == code
                n += 1
            end
        end
        out = zeros(Int64, n)
        n = 0
        for k in eachindex(codes)
            if codes[k] == code
                n += 1
                out[n] = k
            end
        end
        out
    end
    return rows
end

# A copy of an integer data column when its observation family is the one
# in use, else no entries: the rows each family scores.
@kernel family_observations(values::AbstractVector{Int64}, in_use::Bool) = begin
    rows = begin
        out = zeros(Int64, in_use ? length(values) : 0)
        for k in eachindex(out)
            out[k] = values[k]
        end
        out
    end
    return rows
end

# Upstream delays_lp scores the Form-1 delay parameters (delay_prior_log[d] == 0,
# or delay_prior_log empty) with a positive prior sd; Form-2 delays
# (delay_prior_log[d] != 0) are excluded here and scored by delay_bvn_log_lp.
@kernel delay_prior_rows(delay_params_sd::AbstractVector{Float64}) = begin
    rows = begin
        n = 0
        for k in eachindex(delay_params_sd)
            if delay_params_sd[k] > 0
                n += 1
            end
        end
        out = zeros(Int64, n)
        n = 0
        for k in eachindex(delay_params_sd)
            if delay_params_sd[k] > 0
                n += 1
                out[n] = k
            end
        end
        out
    end
    return rows
end

@kernel delay_prior_normal_rows(delay_params_sd::AbstractVector{Float64},
    delay_params_groups::AbstractVector{Int64},
    delay_prior_log::AbstractVector{Int64}) = begin
    rows = begin
        n_delays = length(delay_params_groups) - 1
        n = 0
        for d in 1:n_delays
            if !(d <= length(delay_prior_log) && delay_prior_log[d] != 0)
                for k in delay_params_groups[d]:(delay_params_groups[d + 1] - 1)
                    if delay_params_sd[k] > 0
                        n += 1
                    end
                end
            end
        end
        out = zeros(Int64, n)
        n = 0
        for d in 1:n_delays
            if !(d <= length(delay_prior_log) && delay_prior_log[d] != 0)
                for k in delay_params_groups[d]:(delay_params_groups[d + 1] - 1)
                    if delay_params_sd[k] > 0
                        n += 1
                        out[n] = k
                    end
                end
            end
        end
        out
    end
    return rows
end

# Form-2 correlated bivariate normal prior on (log a, log b) for 2-parameter
# positive delays flagged by delay_prior_log[d] != 0. delay_params_mean and
# delay_params_sd carry log_mean and log_sd; delay_prior_corr[d] carries
# log_correlation in (-1, 1). delay_weight[d] scales the log-scale SDs by
# 1 / sqrt(w) (matching Form 1's sd / sqrt(w)), while the change-of-variables
# Jacobian -log(a) - log(b) stays unscaled (weight 1) so the measure on
# (log a, log b) is preserved for any w >= 1. Emits an empty vector when
# delay_prior_log is empty or all 0, preserving bit-identity with Stan.
@kernel delay_bvn_log_lp(delay_params::AbstractVector{Float64},
    delay_params_groups::AbstractVector{Int64},
    delay_params_mean::AbstractVector{Float64},
    delay_params_sd::AbstractVector{Float64},
    delay_weight::AbstractVector{Int64},
    delay_prior_log::AbstractVector{Int64},
    delay_prior_corr::AbstractVector{Float64}) = begin
    lp = begin
        n_delays = length(delay_params_groups) - 1
        n_log = 0
        for d in 1:n_delays
            if d <= length(delay_prior_log) && delay_prior_log[d] != 0
                n_log += 1
            end
        end
        out = zeros(n_log)
        k = 0
        log_2pi = 1.8378770664093453
        for d in 1:n_delays
            if d <= length(delay_prior_log) && delay_prior_log[d] != 0
                k += 1
                g = delay_params_groups[d]
                n_p = delay_params_groups[d + 1] - g
                w = delay_weight[d]
                rho = d <= length(delay_prior_corr) ? delay_prior_corr[d] : 0.0
                one_m_r2 = 1.0 - rho * rho
                if n_p != 2 || w <= 0 || one_m_r2 <= 0.0
                    out[k] = NaN
                else
                    a = delay_params[g]
                    b = delay_params[g + 1]
                    inv_sqrt_w = 1.0 / sqrt(1.0 * w)
                    s1 = delay_params_sd[g] * inv_sqrt_w
                    s2 = delay_params_sd[g + 1] * inv_sqrt_w
                    if s1 <= 0.0 || s2 <= 0.0 || a <= 0.0 || b <= 0.0
                        out[k] = NaN
                    else
                        log_a = log(a)
                        log_b = log(b)
                        z1 = (log_a - delay_params_mean[g]) / s1
                        z2 = (log_b - delay_params_mean[g + 1]) / s2
                        quad = (z1 * z1 - 2.0 * rho * z1 * z2 + z2 * z2) /
                            one_m_r2
                        out[k] = -log_2pi - log(s1) - log(s2) -
                            0.5 * log(one_m_r2) - 0.5 * quad - log_a - log_b
                    end
                end
            end
        end
        out
    end
    return lp
end

@kernel delay_prior_weights(rows::AbstractVector{Int64},
    delay_params_groups::AbstractVector{Int64},
    delay_weight::AbstractVector{Int64}) = begin
    weights = begin
        out = zeros(length(rows))
        for r in eachindex(rows)
            for d in 1:(length(delay_params_groups) - 1)
                if delay_params_groups[d] <= rows[r] &&
                        rows[r] < delay_params_groups[d + 1]
                    out[r] = delay_weight[d]
                end
            end
        end
        out
    end
    return weights
end

# Stan's init_priors_lp adds log(R[1]) - log(R_mean[1]): the prior is stated
# on the derived initial Rt while the sampler moves R_mean, whose own
# lower-bound Jacobian is log(R_mean[1]). This density reads that term as
# its value.
@kernel log_jacobian_term(value::Float64) = begin
    return value
end

# Upstream's estimated parameters, declared with Stan's bounds; params_lp
# scores each with the family prior_dist names (0 lognormal, 1 gamma with
# shape and rate, 2 normal).
@rkppl bounded_parameters(lower, upper, prior_dist, prior_dist_params) = begin
    params[1:length(lower)] .~ restricted.(Flat.(), lower, upper)
    lognormal_rows = family_rows(prior_dist, 0)
    gamma_rows = family_rows(prior_dist, 1)
    normal_rows = family_rows(prior_dist, 2)
    params_lognormal = params[lognormal_rows]
    params_lognormal .~ LogNormal.(prior_dist_params[2 .* lognormal_rows .- 1],
        prior_dist_params[2 .* lognormal_rows])
    params_gamma = params[gamma_rows]
    params_gamma .~ Gamma.(prior_dist_params[2 .* gamma_rows .- 1],
        1 ./ prior_dist_params[2 .* gamma_rows])
    params_normal = params[normal_rows]
    params_normal .~ Normal.(prior_dist_params[2 .* normal_rows .- 1],
        prior_dist_params[2 .* normal_rows])
    return params
end

# Upstream's delays, from the program's delay data under upstream's names,
# plus three optional runtime vectors (empty = upstream Stan defaults):
# delay_shift (integer per-delay shift in shifted_parametric_delay_pmf),
# delay_prior_log (0 = Form 1 independent normals as upstream delays_lp;
# nonzero = Form 2 bivariate normal on (log a, log b) via delay_bvn_log_lp),
# and delay_prior_corr (log_correlation for Form-2 delays).
# The parametric delay parameters with Stan's lower bounds are scored by
# Form 1 where delay_prior_log == 0 and sd > 0, or Form 2 where
# delay_prior_log != 0, weighted by delay_weight (1 or observed days).
# Estimated nonparametric delays are gamma(alpha, 1) raw values. The return is
# every component's PMF, as composed_delay_pmf reads them.
@rkppl delay_distributions() = begin
    delay_params[1:length(delay_params_lower)] .~
        restricted.(Flat.(), delay_params_lower, Inf)
    delay_rows = delay_prior_normal_rows(delay_params_sd, delay_params_groups,
        delay_prior_log)
    delay_weights = delay_prior_weights(delay_rows, delay_params_groups,
        delay_weight)
    delay_params_scored = delay_params[delay_rows]
    delay_params_scored .~ Normal.(delay_params_mean[delay_rows],
        delay_params_sd[delay_rows] ./ sqrt.(delay_weights))
    delay_bvn_lp = delay_bvn_log_lp(delay_params, delay_params_groups,
        delay_params_mean, delay_params_sd, delay_weight, delay_prior_log,
        delay_prior_corr)
    delay_bvn_lp .~ LogDensity.(log_jacobian_term)
    delay_np_est_raw[1:length(delay_np_est_alpha)] .~
        Gamma.(delay_np_est_alpha, 1.0)
    delay_np_pmf_use = combined_np_pmf(delay_np_pmf, delay_np_est_groups,
        delay_np_est_pos, delay_np_est_raw)
    delay_p_pmf = shifted_parametric_delay_pmf(delay_params, delay_max,
        delay_dist, delay_params_groups, delay_shift)
    n_np_values = delay_np_pmf_groups[length(delay_np_pmf_groups)] - 1
    delay_component_pmf = delay_component_vector(delay_np_pmf_use, n_np_values,
        delay_p_pmf)
    return delay_component_pmf
end

# Upstream report_lp: negative binomial (family 1, phi = 1 / dispersion^2)
# or Poisson counts at case_times of the expected reports, each
# observation's log density times weight.
@rkppl reported_counts(cases, case_times, expected, family, dispersion,
    weight) = begin
    negbin = family == 1
    negbin_cases = family_observations(cases, negbin)
    negbin_times = family_observations(case_times, negbin)
    poisson_cases = family_observations(cases, !negbin)
    poisson_times = family_observations(case_times, !negbin)
    phi = 1 / (dispersion * dispersion)
    negbin_weights = fill(weight, length(negbin_cases))
    poisson_weights = fill(weight, length(poisson_cases))
    negbin_cases .~ weighted.(
        NegativeBinomial2.(expected[negbin_times], phi), negbin_weights)
    poisson_cases .~ weighted.(Poisson.(expected[poisson_times]),
        poisson_weights)
    return phi
end

"""
EpiNow2's `estimate_infections` model. Data are upstream's Stan data under
the names below; `params`, `params_lower`, `params_upper`, `prior_dist` and
`prior_dist_params` are upstream's estimated parameters, and each
`param_id_*` is the position of that parameter in `params`, or 0 when it is
the fixed value beside it.
"""
epinow2 = @rkppl begin
    # Upstream's estimated parameters: GP magnitude and length scale,
    # reporting overdispersion, fraction observed, population.
    params ~ bounded_parameters(params_lower, params_upper, prior_dist,
        prior_dist_params)
    # get_param: the estimated value, or the fixed one.
    gp_alpha = param_id_alpha > 0 ? params[param_id_alpha] : alpha_value
    gp_rho = param_id_rho > 0 ? params[param_id_rho] : rho_value
    dispersion = param_id_dispersion > 0 ? params[param_id_dispersion] :
        reporting_overdispersion
    fraction = param_id_fraction > 0 ? params[param_id_fraction] :
        fraction_observed
    population = param_id_pop > 0 ? params[param_id_pop] : pop

    # Gaussian process: standard normal coefficients eta, scaled by the
    # kernel's spectral weights, on the data-only basis.
    gp_dimension = gp_noise_terms(gp_on, estimate_r, gp_stationary,
        gp_future_fixed, n_time, n_centre, seeding_time, gp_fixed_from)
    n_eta = gp_on ? (gp_type == 1 ? 2 * gp_M : gp_M) : 0
    eta[1:n_eta] .~ Normal.(0, 1)
    gp_basis = gp_basis_table(gp_on, gp_type, gp_M, gp_L, w0, gp_dimension)
    gp_weights = gp_spectral_weights(gp_on, gp_type, nu, gp_M, gp_L, gp_alpha,
        gp_rho, gp_dimension)
    gp_coefficients = gp_weights .* eta
    # Upstream update_gp: noise = PHI * coefficients.
    gp_noise = gp_basis * gp_coefficients

    # Rt: R_mean and the initial infections exist with estimate_r. The
    # breakpoint scale and effects exist with bp_n > 0; rt_lp scores them
    # only with estimate_r.
    R_mean[1:estimate_r] .~ restricted.(Flat.(), 0, Inf)
    initial_guess = initial_infections_guess(cases, initial_window)
    initial_infections[1:estimate_r] .~ Normal.(initial_guess, initial_sd)
    n_bp_sd = bp_n > 0 ? 1 : 0
    bp_sd[1:n_bp_sd] .~ restricted.(Flat.(), 0, Inf)
    bp_effects[1:bp_n] .~ Flat.()
    bp_sd_scored = bp_sd[1:(estimate_r != 0 ? n_bp_sd : 0)]
    bp_sd_scored .~ Normal.(0, bp_prior_sd)
    bp_effects_scored = bp_effects[1:(estimate_r != 0 ? bp_n : 0)]
    bp_effects_scored .~ Normal.(0, bp_sd)
    log_R = log_rt_path(R_mean, bp_effects, breakpoints, n_centre, gp_noise,
        gp_on, gp_stationary, n_time)
    R = exp.(log_R)

    # Delays: their parameters, priors and every component's PMF.
    delays ~ delay_distributions()
    delay_np_pmf_use = delays.delay_np_pmf_use
    n_np_values = delays.n_np_values
    delay_component_pmf = delays
    generation_pmf = composed_delay_pmf(delay_component_pmf, n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id_generation_time)
    gt_rev_pmf = rev_generation_pmf(generation_pmf)
    reporting_pmf = reporting_rev_pmf(delay_component_pmf, n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id_reporting)
    truncation_cmf = truncation_rev_cmf(delay_component_pmf, n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id_truncation)

    # The initial Rt prior (init_priors_lp): the family rt_prior_dist on R[1],
    # restricted to [rt_prior_lower, rt_prior_upper], with the Jacobian
    # relative to R_mean. Without estimate_r there is no R and no prior.
    initial_R = R[1:estimate_r]
    initial_R_lognormal = rt_prior_dist == 0 ? initial_R : zeros(0)
    initial_R_lognormal .~ restricted.(LogNormal.(rt_meanlog, rt_sdlog),
        rt_prior_lower, rt_prior_upper)
    initial_R_gamma = rt_prior_dist == 1 ? initial_R : zeros(0)
    initial_R_gamma .~ restricted.(Gamma.(rt_meanlog, 1 / rt_sdlog),
        rt_prior_lower, rt_prior_upper)
    initial_R_normal = rt_prior_dist == 2 ? initial_R : zeros(0)
    initial_R_normal .~ restricted.(Normal.(rt_meanlog, rt_sdlog),
        rt_prior_lower, rt_prior_upper)
    initial_R_log_jacobian = log_R[1:estimate_r] .- log.(R_mean)
    initial_R_log_jacobian .~ LogDensity.(log_jacobian_term)

    # Infections, reports and the observations.
    reproduction_number = estimate_r != 0 ? R[1] : 1.0
    growth = growth_rate(reproduction_number, gt_rev_pmf, growth_tolerance,
        growth_max_steps)
    infections = latent_infections(estimate_r, gp_on, backcalc_prior,
        shifted_cases, gp_noise, initial_infections, growth, seeding_time,
        n_time, obs_scale, fraction, R, gt_rev_pmf, use_pop, future_time,
        population, pop_floor, initial_as_scale)
    day_of_week_simplex ~ Dirichlet(ones(week_effect))
    convolved = convolved_reports(infections, reporting_pmf, seeding_time,
        n_time)
    weekly = day_of_week_effect(convolved, week_effect, day_of_week_simplex,
        day_of_week)
    reports = scaled_reports(weekly, obs_scale, fraction)
    obs_reports = observed_reports(reports, n_centre, truncation_cmf,
        any_accumulate, accumulate)
    observations ~ reported_counts(cases, case_times, obs_reports,
        observation_family, dispersion, obs_weight)

    # Generated quantities: R_adj with population depletion; with
    # back-calculation gen_R from a generation time rebuilt from the
    # delay parameters upstream draws with normal_lb_rng (here the data
    # delay_params_sample), smoothed over rt_half_window; the growth rate r.
    R_adj = cori_rt(infections, seeding_time, gt_rev_pmf, 0)
    sampled_gt_rev_pmf = estimate_r == 0 ?
        shifted_sampled_generation_rev_pmf(delay_np_pmf_use, n_np_values,
            delay_params_sample, delay_max, delay_dist, delay_params_groups,
            delay_shift, delay_np_pmf_groups, delay_types_groups,
            delay_types_id, delay_types_p, delay_id_generation_time) :
        zeros(0)
    gen_R = estimate_r == 0 ?
        cori_rt(infections, seeding_time, sampled_gt_rev_pmf, rt_half_window) :
        zeros(0)
    growth_gt_rev_pmf = estimate_r != 0 ? gt_rev_pmf : sampled_gt_rev_pmf
    r = growth_rates(infections, seeding_time, growth_gt_rev_pmf, growth_method)
end

"""
EpiNow2's `estimate_secondary` model: the secondary series from the primary
one, sharing the infections model's estimated parameters, delays, day of the
week effect, truncation, accumulation and observation model. Data are
upstream's Stan data under the infections model's names, with `primary`,
the observed secondary series `obs` (its missing days filled as upstream
fills them), the `secondary_opts` flags and `predict`, the last day whose
previous observation a cumulative series starts from. `cases` are the
observations at `case_times`, after the burn-in.
"""
epinow2_secondary = @rkppl begin
    delays ~ delay_distributions()
    params ~ bounded_parameters(params_lower, params_upper, prior_dist,
        prior_dist_params)
    # get_param: the estimated value, or the fixed one.
    dispersion = param_id_dispersion > 0 ? params[param_id_dispersion] :
        reporting_overdispersion
    fraction = param_id_fraction > 0 ? params[param_id_fraction] :
        fraction_observed
    reporting_pmf = reporting_rev_pmf(delays, delays.n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id_reporting)
    truncation_cmf = truncation_rev_cmf(delays, delays.n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id_truncation)

    # The scaled primary, convolved with the reporting delay plus upstream's
    # 1e-5, gives the secondary series' mean; then the day of the week
    # effect, truncation and accumulation give upstream's `secondary`.
    scaled = scaled_reports(primary, obs_scale, fraction)
    convolved = convolved_reports(scaled, reporting_pmf, 0, n_time) .+ 1e-5
    secondary_mean = secondary_reports(scaled, convolved, obs, cumulative,
        historic, primary_hist_additive, current, primary_current_additive,
        predict)
    day_of_week_simplex ~ Dirichlet(ones(week_effect))
    weekly = day_of_week_effect(secondary_mean, week_effect,
        day_of_week_simplex, day_of_week)
    secondary = observed_reports(weekly, n_time, truncation_cmf,
        any_accumulate, accumulate)
    observations ~ reported_counts(cases, case_times, secondary,
        observation_family, dispersion, obs_weight)
end

"""
Upstream's `simulate_infections.stan`, which `simulate_infections()` and
`forecast_infections()` run, as a cut of `epinow2`. It takes, per draw, the
Rt trajectory `R`, the initial infections, the estimated parameters `params`,
the delay parameters, the nonparametric delay PMFs and the day of the week
simplex as given values. Its data are the infections model's with
`estimate_r` 1, the whole series observed (`n_centre` equal to `n_time`), no
accumulation, and `initial_as_scale` as the simulation sets it. It returns
what upstream's outputs and `report_rng` read: the infections, upstream's
simulated `reports` (convolved, weekly, truncated and scaled: the program's
`obs_reports`), the growth rate `r` and the overdispersion.
"""
const SIMULATE_INFECTIONS = (program = :epinow2,
    have = (:R, :initial_infections, Symbol("params.params"),
        Symbol("delays.delay_params"), Symbol("delays.delay_np_pmf_use"),
        :day_of_week_simplex),
    want = (infections = :infections, reports = :obs_reports, r = :r,
        dispersion = :dispersion))

"""
Upstream's `simulate_secondary.stan`, which `forecast_secondary()` runs, as a
cut of `epinow2_secondary`. It takes, per draw, the primary series, the
estimated parameters, the delay parameters, the nonparametric delay PMFs and
the day of the week simplex as given values. Its data are the secondary
model's with `predict` the first forecast day, `t - horizon + 1`, and no
accumulation. It returns upstream's `secondary` series and the
overdispersion `report_rng` reads.
"""
const SIMULATE_SECONDARY = (program = :epinow2_secondary,
    have = (:primary, Symbol("params.params"), Symbol("delays.delay_params"),
        Symbol("delays.delay_np_pmf_use"), :day_of_week_simplex),
    want = (secondary = :secondary, dispersion = :dispersion))
