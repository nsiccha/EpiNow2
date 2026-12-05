# Numerical smoke model derived from EpiNow2 main 5f089a4d, MIT EpiForecasts.
# R_to_r's Newton method carries upstream Apache-2.0 CDCgov provenance.
# Domain-specific source; intended owner is the downstream EpiNow2 RK port.
using ReactiveKernels
import SpecialFunctions
using ReactiveKernelsDistributionKernels.DistributionKernelSources:
    normal, lognormal, gamma, weibull, poisson, negative_binomial2, loggamma

# Upstream get_delay_rev_pmf's composition of one delay type, before its
# truncation and reversal: the type's components convolved in order. Type d
# holds components delay_types_groups[d]:(delay_types_groups[d + 1] - 1).
# component_pmf holds every nonparametric segment (the first n_np_values
# entries, as delay_np_pmf_groups slices them) followed by each parametric
# delay's PMF of delay_max + 1 entries. Component c is nonparametric segment
# delay_types_id[c], or parametric delay delay_types_id[c] when
# delay_types_p[c] is nonzero.
@kernel composed_delay_pmf(component_pmf::Vector{Float64}, n_np_values::Int64,
    delay_np_pmf_groups::Vector{Int64}, delay_max::Vector{Int64},
    delay_types_groups::Vector{Int64}, delay_types_id::Vector{Int64},
    delay_types_p::Vector{Int64}, delay_id::Int64) = begin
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
# day, L = 0 and D = delay_max + 1. The censored log CDF at day d comes from
# the closed-form terms at d and d - 1 (primarycensored_uniform_lcdf_from_terms);
# the PMF is its increments divided by the CDF at delay_max + 1. delay_dist 1
# is the lognormal (meanlog, sdlog), 2 the gamma (shape, rate) and 3 the
# Weibull (shape, scale). Any other code gives an undefined (NaN) PMF.
@kernel parametric_delay_pmf(delay_params::Vector{Float64},
    delay_max::Vector{Int64}, delay_dist::Vector{Int64},
    delay_params_groups::Vector{Int64}) = begin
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
            # Stan's log1m_exp switches formula at LOG_HALF = log(0.5).
            log_half = -0.6931471805599453
            terms1 = zeros(n + 1)
            terms2 = zeros(n + 1)
            terms1[1] = -Inf
            terms2[1] = -Inf
            for t in 1:n
                x = 1.0 * t
                if delay_dist[d] == 1
                    # lognormal_lcdf_underflows guards both terms.
                    shifted = a + b * b
                    terms1[t + 1] = (log(x) - a) / b < -38 ? -Inf :
                        log(x) + log(lognormal(a, b).cdf(x))
                    terms2[t + 1] = (log(x) - shifted) / b < -38 ? -Inf :
                        a + 0.5 * b * b + log(lognormal(shifted, b).cdf(x))
                elseif delay_dist[d] == 2
                    # log P(a + 1, b x) as upstream: log_diff_exp of
                    # log P(a, b x) and the log of (b x)^a e^(-b x) / Gamma(a + 1).
                    log_f = gamma(a, b).logcdf(x)
                    log_g = a * log(b * x) - b * x - loggamma(a + 1)
                    gap = log_g - log_f
                    terms1[t + 1] = log(x) + log_f
                    terms2[t + 1] = log(a) - log(b) + (log_f <= log_g ?
                        (log_f == log_g && log_f < Inf ? -Inf : NaN) :
                        log_f + (gap > log_half ? log(-expm1(gap)) :
                            log1p(-exp(gap))))
                elseif delay_dist[d] == 3
                    # Upstream's log_weibull_g: log P(1 + 1/a, (x/b)^a) +
                    # lgamma(1 + 1/a), here as the rate-one gamma log CDF.
                    k = 1 + 1 / a
                    terms1[t + 1] = log(x) + weibull(a, b).logcdf(x)
                    terms2[t + 1] = log(b) + gamma(k, 1.0).logcdf((x / b)^a) +
                        loggamma(k)
                else
                    terms1[t + 1] = NaN
                    terms2[t + 1] = NaN
                end
            end
            lcdf = zeros(n)
            for day in 1:n
                # log_sum_exp(terms_d[1], terms_q[2]) and
                # log_sum_exp(terms_q[1], terms_d[2]), with q = day - 1.
                a1 = terms1[day + 1]
                b1 = terms2[day]
                log_a = a1 == -Inf ? b1 : (b1 == -Inf ? a1 :
                    (a1 > b1 ? a1 + rk_log1pexp(b1 - a1) : b1 + rk_log1pexp(a1 - b1)))
                a2 = terms1[day]
                b2 = terms2[day + 1]
                log_b = a2 == -Inf ? b2 : (b2 == -Inf ? a2 :
                    (a2 > b2 ? a2 + rk_log1pexp(b2 - a2) : b2 + rk_log1pexp(a2 - b2)))
                # Stan's log_diff_exp, as upstream; log(pwindow) is 0.
                gap = log_b - log_a
                lcdf[day] = log_a == -Inf && log_b == -Inf ? -Inf :
                    (log_a <= log_b ? (log_a == log_b ? -Inf : NaN) :
                        log_a + (gap > log_half ? log(-expm1(gap)) : log1p(-exp(gap))))
            end
            normaliser = lcdf[n]
            out[offset + 1] = exp(lcdf[1] - normaliser)
            for day in 2:n
                gap = lcdf[day - 1] - lcdf[day]
                increment = lcdf[day] == -Inf && lcdf[day - 1] == -Inf ? -Inf :
                    (lcdf[day] <= lcdf[day - 1] ? (lcdf[day] == lcdf[day - 1] ? -Inf : NaN) :
                        lcdf[day] + (gap > log_half ? log(-expm1(gap)) : log1p(-exp(gap))))
                out[offset + day] = exp(increment - normaliser)
            end
            offset += n
        end
        out
    end
    return pmf
end

# The one vector composed_delay_pmf reads: the first n_np_values entries of
# the nonparametric PMFs (where delay_np_pmf_groups ends them, as upstream
# indexes them, so a shorter vector fails its bounds check instead of reading
# parametric mass), then the parametric PMFs.
@kernel delay_component_vector(np_pmf::Vector{Float64}, n_np_values::Int64,
    p_pmf::Vector{Float64}) = begin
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
@kernel rev_generation_pmf(generation_pmf::Vector{Float64}) = begin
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

# The reversed generation time from given delay parameters: upstream's
# generated quantities rebuild it from delay parameters drawn with
# normal_lb_rng, and estimated nonparametric delays at their current values.
@kernel sampled_generation_rev_pmf(np_pmf::Vector{Float64}, n_np_values::Int64,
    delay_params::Vector{Float64}, delay_max::Vector{Int64},
    delay_dist::Vector{Int64}, delay_params_groups::Vector{Int64},
    delay_np_pmf_groups::Vector{Int64}, delay_types_groups::Vector{Int64},
    delay_types_id::Vector{Int64}, delay_types_p::Vector{Int64},
    delay_id::Int64) = begin
    p_pmf = parametric_delay_pmf(delay_params, delay_max, delay_dist,
        delay_params_groups)
    component_pmf = delay_component_vector(np_pmf, n_np_values, p_pmf)
    generation_pmf = composed_delay_pmf(component_pmf, n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id)
    rev = rev_generation_pmf(generation_pmf)
    return rev
end

# Upstream calculate_Rt (Cori et al.): each day's infections over 1e-5 plus
# its infectiousness, the lag-zero term included, averaged over the
# 2 smooth + 1 days around it (within the series) when smooth is nonzero.
@kernel cori_rt(infections::Vector{Float64}, seeding_time::Int64,
    gt_rev_pmf::Vector{Float64}, smooth::Int64) = begin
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

# Stan's transform of an unconstrained coordinate to a value with the given
# bounds, chosen by which bounds are finite (vector<lower = L, upper = U>).
@kernel bounded_parameter(u::Float64, lower::Float64, upper::Float64) = begin
    value = if isfinite(lower)
        isfinite(upper) ? rk_affine_logistic(lower, upper, u) : lower + exp(u)
    elseif isfinite(upper)
        upper - exp(u)
    else
        u
    end
    return value
end

# The log Jacobian of that transform.
@kernel bounded_log_jacobian(u::Float64, lower::Float64, upper::Float64) = begin
    value = if isfinite(lower)
        isfinite(upper) ? log(upper - lower) - abs(u) - 2 * rk_log1pexp(-abs(u)) : u
    else
        isfinite(upper) ? u : 0.0
    end
    return value
end

# Upstream's prior families (params_lp, apply_prior_lp): 0 lognormal, 1 gamma
# (shape, rate), 2 normal. Upstream rejects any other code; the density is
# then undefined (NaN).
@kernel prior_log_density(x::Float64, dist::Int64, a::Float64, b::Float64) = begin
    value = if dist == 0
        lognormal(a, b).logpdf(x)
    elseif dist == 1
        gamma(a, b).logpdf(x)
    elseif dist == 2
        normal(a, b).logpdf(x)
    else
        NaN
    end
    return value
end

@kernel primary_rt_delay(q::Vector{Float64}, cases::Vector{Int64},
    case_times::Vector{Int64}, delay_np_pmf::Vector{Float64},
    delay_np_pmf_groups::Vector{Int64}, delay_types_groups::Vector{Int64},
    delay_types_id::Vector{Int64}, delay_id_generation_time::Int64,
    n_time::Int64, seeding_time::Int64, rt_meanlog::Float64,
    rt_sdlog::Float64, initial_sd::Float64, initial_window::Int64,
    growth_tolerance::Float64, growth_max_steps::Int64,
    obs_weight::Float64, bp_n::Int64, breakpoints::Vector{Int64},
    n_centre::Int64, delay_id_reporting::Int64, bp_prior_sd::Float64,
    gp_on::Bool, gp_M::Int64, gp_L::Float64, gp_future_fixed::Bool,
    gp_fixed_from::Int64, alpha_prior_mean::Float64, alpha_prior_sd::Float64,
    rho_prior_meanlog::Float64, rho_prior_sdlog::Float64,
    gp_stationary::Bool, rho_lower::Float64, rho_upper::Float64,
    observation_family::Int64, reporting_overdispersion::Float64,
    params_lower::Vector{Float64},
    params_upper::Vector{Float64}, prior_dist::Vector{Int64},
    prior_dist_params::Vector{Float64}, overdispersion_index::Int64,
    week_effect::Int64, day_of_week::Vector{Int64}, obs_scale::Bool,
    fraction_observed::Float64, fraction_index::Int64,
    delay_np_est_groups::Vector{Int64}, delay_np_est_alpha::Vector{Float64},
    delay_np_est_pos::Vector{Int64}, delay_id_truncation::Int64,
    any_accumulate::Bool, accumulate::Vector{Int64},
    delay_types_p::Vector{Int64}, delay_max::Vector{Int64},
    delay_dist::Vector{Int64}, delay_params_lower::Vector{Float64},
    delay_params_mean::Vector{Float64}, delay_params_sd::Vector{Float64},
    delay_params_groups::Vector{Int64}, delay_weight::Vector{Int64},
    use_pop::Int64, pop::Float64, pop_index::Int64, pop_floor::Float64,
    future_time::Int64, estimate_r::Int64, backcalc_prior::Int64,
    shifted_cases::Vector{Float64}, rt_half_window::Int64,
    growth_method::Int64, delay_params_sample::Vector{Float64},
    alpha_estimated::Bool, alpha_value::Float64, alpha_lower::Float64,
    alpha_upper::Float64, alpha_prior_dist::Int64, rho_estimated::Bool,
    rho_value::Float64, rho_prior_dist::Int64, rt_prior_dist::Int64,
    rt_prior_lower::Float64, rt_prior_upper::Float64, gp_type::Int64,
    nu::Float64, w0::Float64) = begin

    # q = [log(R_mean), initial_infections, log(bp_sd), bp_effects...,
    #      log(alpha), rho, eta..., params..., week..., log(delay_np_est_raw)...,
    #      log(delay_params - delay_params_lower)...]
    # R_mean and initial_infections exist only with estimate_r != 0: with
    # estimate_r == 0 (back-calculation) the infections come from
    # shifted_cases and the GP noise, as upstream deconvolve_infections.
    # The week_effect - 1 week coordinates exist only when week_effect > 1.
    # One delay coordinate per entry of delay_np_est_alpha, then one per
    # parametric-delay parameter.
    # The bp_sd/effect coordinates are absent when bp_n == 0.
    # One model, runtime GP on/off; all deterministic/simulation queries are
    # WANT cuts of this same graph. Alpha/rho/eta coordinates exist only on,
    # and alpha's and rho's only when estimated: like upstream's get_param,
    # each is estimated with its bounds and prior family, or fixed at
    # alpha_value/rho_value with no prior. The prior's two parameters are
    # alpha_prior_mean/sd and rho_prior_meanlog/sdlog in upstream's order
    # (lognormal meanlog, sdlog; gamma shape, rate; normal mean, sd).
    # params are upstream's estimated observation parameters, one coordinate
    # each; an index of 0 selects the fixed data value (overdispersion,
    # fraction observed) instead.
    rt_offset = estimate_r != 0 ? 2 : 0
    gp_offset = rt_offset + (bp_n > 0 ? bp_n + 1 : 0)
    gp_hyper_coordinates = (alpha_estimated ? 1 : 0) + (rho_estimated ? 1 : 0)
    gp_basis_count = gp_type == 1 ? 2 * gp_M : gp_M
    eta_offset = gp_offset + gp_hyper_coordinates
    rho_coordinate = gp_offset + (alpha_estimated ? 1 : 0) + 1
    params_offset = gp_offset +
        (gp_on ? gp_basis_count + gp_hyper_coordinates : 0)
    week_offset = params_offset + length(params_lower)
    delay_np_offset = week_offset + (week_effect > 1 ? week_effect - 1 : 0)
    delay_params_offset = delay_np_offset + length(delay_np_est_alpha)
    # Upstream setup_noise: with back-calculation the noise covers every day,
    # seeding included.
    gp_noise_time = estimate_r != 0 ? (gp_stationary ? n_time : n_time - 1) :
        seeding_time + n_time
    gp_dimension = gp_on ? (gp_future_fixed ? gp_noise_time - (n_time - n_centre) + gp_fixed_from : gp_noise_time) : 0
    gp_alpha = gp_on ? (alpha_estimated ?
        bounded_parameter(q[gp_offset + 1], alpha_lower, alpha_upper) : alpha_value) : 0.0
    gp_rho = gp_on ? (rho_estimated ?
        bounded_parameter(q[rho_coordinate], rho_lower, rho_upper) : rho_value) : 1.0
    gp_alpha_log_jacobian = gp_on && alpha_estimated ?
        bounded_log_jacobian(q[gp_offset + 1], alpha_lower, alpha_upper) : 0.0
    gp_rho_log_jacobian = gp_on && rho_estimated ?
        bounded_log_jacobian(q[rho_coordinate], rho_lower, rho_upper) : 0.0
    gp_x = begin
        x = zeros(gp_dimension)
        if gp_on
            centre = 0.0
            for t in 1:gp_dimension
                x[t] = t
                centre += x[t]
            end
            centre /= gp_dimension
            for t in 1:gp_dimension
                x[t] = 2 * (x[t] - centre) / (gp_dimension - 1)
            end
        end
        x
    end
    gp_spectral = begin
        weights = zeros(gp_on ? gp_basis_count : 0)
        if gp_on
            rho = 2 * gp_rho / max(gp_dimension - 1, 1)
            # Upstream update_gp's kernel: 0 squared exponential, 1 periodic,
            # 2 the Matérn of order nu (0.5, 1.5 or 2.5). Upstream rejects any
            # other combination; the weights, and so the density, are then
            # undefined (NaN).
            if gp_type == 0
                # EpiNow2 diagSPD_EQ: square root of the SE spectrum.
                factor = gp_alpha * sqrt(sqrt(2 * pi) * rho)
                exponent = -0.25 * (rho * pi / 2 / gp_L)^2
                for j in 1:gp_M
                    weights[j] = factor * exp(exponent * j * j)
                end
            elseif gp_type == 1
                a = 1 / (rho * rho)
                for j in 1:gp_M
                    scaled = SpecialFunctions.besselix(j, a)
                    # A harmonic that underflows has no contribution. The
                    # lazy arm avoids differentiating sqrt at exactly zero.
                    weight = scaled == 0.0 ? 0.0 :
                        gp_alpha * sqrt(2 * scaled)
                    weights[j] = weight
                    weights[gp_M + j] = weight
                end
            elseif gp_type == 2 && nu == 1.5
                # diagSPD_Matern32.
                factor = 2 * gp_alpha * (sqrt(3.0) / rho)^1.5
                for j in 1:gp_M
                    index = pi / (2 * gp_L) * j
                    weights[j] = factor / (3 / (rho * rho) + index * index)
                end
            elseif gp_type == 2 && nu == 0.5
                # diagSPD_Matern12: alpha sqrt(2 / (1 / rho + rho index^2)).
                for j in 1:gp_M
                    index = pi / (2 * gp_L) * j
                    weights[j] = gp_alpha * sqrt(2 / (1 / rho + rho * (index * index)))
                end
            elseif gp_type == 2 && nu == 2.5
                # diagSPD_Matern52: alpha sqrt(16 (sqrt(5) / rho)^5 /
                # (3 (5 / rho^2 + index^2)^3)).
                factor = 16 * (sqrt(5.0) / rho)^5
                for j in 1:gp_M
                    index = pi / (2 * gp_L) * j
                    weights[j] = gp_alpha *
                        sqrt(factor / (3 * (5 / (rho * rho) + index * index)^3))
                end
            else
                for j in 1:gp_M
                    weights[j] = NaN
                end
            end
        end
        weights
    end
    # Data-only, time-major basis. A WANT query can prepare this once; a
    # later density query can supply it through HAVE without changing the model.
    gp_basis::Vector{Float64} = begin
        table = zeros(gp_on ? gp_dimension * gp_basis_count : 0)
        if gp_on
            for t in 1:gp_dimension
                for j in 1:gp_M
                    if gp_type == 1
                        angle = (w0 * gp_x[t]) * j
                        table[(t - 1) * gp_basis_count + j] = cos(angle)
                        table[(t - 1) * gp_basis_count + gp_M + j] = sin(angle)
                    else
                        table[(t - 1) * gp_basis_count + j] =
                            sin(pi / (2 * gp_L) * (gp_x[t] + gp_L) * j) /
                            sqrt(gp_L)
                    end
                end
            end
        end
        table
    end
    # Upstream update_gp: noise = PHI * (diagSPD .* eta). Each coefficient is
    # formed once, so the reverse pass accumulates one adjoint per basis term.
    gp_coefficients = begin
        coefficients = zeros(gp_on ? gp_basis_count : 0)
        for j in eachindex(coefficients)
            coefficients[j] = gp_spectral[j] * q[eta_offset + j]
        end
        coefficients
    end
    gp_noise = begin
        noise = zeros(gp_dimension)
        if gp_on
            for t in 1:gp_dimension
                value = 0.0
                for j in 1:gp_basis_count
                    value += gp_basis[(t - 1) * gp_basis_count + j] *
                        gp_coefficients[j]
                end
                noise[t] = value
            end
        end
        noise
    end
    gp_path = begin
        path = zeros(n_time)
        if gp_on
            if gp_stationary
                for t in 1:n_time
                    path[t] = gp_noise[min(t, gp_dimension)]
                end
            else
                # Nonstationary increments start from0; after the final
                # increment the level holds forward through the forecast.
                level = 0.0
                for t in 2:n_time
                    if t - 1 <= gp_dimension
                        level += gp_noise[t - 1]
                    end
                    path[t] = level
                end
            end
        end
        path
    end
    breakpoint_levels = begin
        levels = zeros(bp_n + 1)
        for j in 1:bp_n
            levels[j + 1] = levels[j] + q[rt_offset + 1 + j]
        end
        levels
    end
    log_R = begin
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
        # Rt exists only with estimate_r != 0.
        path = zeros(estimate_r != 0 ? n_time : 0)
        for t in eachindex(path)
            # The builders retain labels even when breakpoints are disabled.
            effect = bp_n > 0 ? breakpoint_levels[breakpoints[t]] : 0.0
            path[t] = q[1] - centre + effect + gp_path[t]
        end
        path
    end
    R = begin
        path = zeros(length(log_R))
        for t in eachindex(path)
            path[t] = exp(log_R[t])
        end
        path
    end
    reproduction_number = estimate_r != 0 ? R[1] : 1.0
    # Upstream combine_np_pmf: estimated nonparametric delays are Dirichlet
    # draws through gamma(alpha, 1) raw values, normalised within each segment
    # delay_np_est_groups[i]:(delay_np_est_groups[i + 1] - 1) and written to
    # delay_np_pmf at delay_np_est_pos; every other entry stays fixed.
    delay_np_est_raw = begin
        raw = zeros(length(delay_np_est_alpha))
        for j in eachindex(delay_np_est_alpha)
            raw[j] = exp(q[delay_np_offset + j])
        end
        raw
    end
    delay_np_pmf_use = begin
        pmf = zeros(length(delay_np_pmf))
        for k in eachindex(delay_np_pmf)
            pmf[k] = delay_np_pmf[k]
        end
        for i in 1:(length(delay_np_est_groups) - 1)
            segment_sum = 0.0
            for j in delay_np_est_groups[i]:(delay_np_est_groups[i + 1] - 1)
                segment_sum += delay_np_est_raw[j]
            end
            for j in delay_np_est_groups[i]:(delay_np_est_groups[i + 1] - 1)
                pmf[delay_np_est_pos[j]] = delay_np_est_raw[j] / segment_sum
            end
        end
        pmf
    end
    # delays_np_lp: gamma(alpha, 1) on each raw value, with the Jacobian of
    # Stan's log transform for vector<lower = 0>.
    delay_np_log_prior = begin
        total = 0.0
        for j in eachindex(delay_np_est_alpha)
            total += gamma(delay_np_est_alpha[j], 1.0).logpdf(delay_np_est_raw[j]) +
                q[delay_np_offset + j]
        end
        total
    end
    # Upstream delay_params: vector<lower = delay_params_lower>, one coordinate
    # per parameter; parametric delay d owns delay_params_groups[d]:(... - 1).
    # As Stan's lower-bound transform, an infinite lower bound leaves the
    # parameter unconstrained, with no Jacobian.
    delay_params = begin
        values = zeros(length(delay_params_lower))
        for k in eachindex(delay_params_lower)
            values[k] = isfinite(delay_params_lower[k]) ?
                delay_params_lower[k] + exp(q[delay_params_offset + k]) :
                q[delay_params_offset + k]
        end
        values
    end
    # delays_lp: weight[d] * normal(mean, sd) for each parameter with sd > 0,
    # with the Jacobian of the lower-bound transform.
    delay_params_log_prior = begin
        total = 0.0
        for d in 1:(length(delay_params_groups) - 1)
            for k in delay_params_groups[d]:(delay_params_groups[d + 1] - 1)
                if delay_params_sd[k] > 0
                    total += delay_weight[d] * normal(delay_params_mean[k],
                        delay_params_sd[k]).logpdf(delay_params[k])
                end
            end
        end
        for k in eachindex(delay_params_lower)
            total += isfinite(delay_params_lower[k]) ? q[delay_params_offset + k] : 0.0
        end
        total
    end
    delay_p_pmf = parametric_delay_pmf(delay_params, delay_max, delay_dist,
        delay_params_groups)
    n_np_values = delay_np_pmf_groups[length(delay_np_pmf_groups)] - 1
    delay_component_pmf = delay_component_vector(delay_np_pmf_use, n_np_values,
        delay_p_pmf)
    generation_pmf = composed_delay_pmf(delay_component_pmf, n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id_generation_time)
    # As upstream, any nonzero delay_id_reporting selects a reporting delay.
    reporting_pmf = delay_id_reporting != 0 ?
        composed_delay_pmf(delay_component_pmf, n_np_values,
            delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
            delay_types_p, delay_id_reporting) :
        zeros(0)
    gt_rev_pmf = rev_generation_pmf(generation_pmf)
    growth = begin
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
    initial_guess = begin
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

    # Stan's transform for vector<lower = params_lower, upper = params_upper>,
    # chosen per element by which bounds are finite.
    params = begin
        values = zeros(length(params_lower))
        for k in eachindex(params_lower)
            values[k] = bounded_parameter(q[params_offset + k], params_lower[k],
                params_upper[k])
        end
        values
    end
    params_log_jacobian = begin
        total = 0.0
        for k in eachindex(params_lower)
            total += bounded_log_jacobian(q[params_offset + k], params_lower[k],
                params_upper[k])
        end
        total
    end
    # params_lp, each family as prior_log_density.
    params_log_prior = begin
        total = 0.0
        for k in eachindex(params_lower)
            total += prior_log_density(params[k], prior_dist[k],
                prior_dist_params[2 * k - 1], prior_dist_params[2 * k])
        end
        total
    end
    dispersion = overdispersion_index > 0 ? params[overdispersion_index] :
        reporting_overdispersion
    # get_param for fraction_observed; used only with obs_scale.
    fraction = fraction_index > 0 ? params[fraction_index] : fraction_observed
    # get_param for pop; read only on days with susceptible depletion.
    population = pop_index > 0 ? params[pop_index] : pop
    # With obs_scale, generate_infections divides the seed by the fraction.
    # With back-calculation the first day follows deconvolve_infections: 1e-5
    # plus shifted_cases[1] without the GP (upstream's fixed), and otherwise
    # times exp(noise[1]) for backcalc_prior 1 and 2, or exp(noise[1]) alone
    # for backcalc_prior 0; any other prior leaves 1e-5.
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
    else
        obs_scale ? exp(q[2] - growth * seeding_time) / fraction :
            exp(q[2] - growth * seeding_time)
    end
    # Upstream renewal_infections. The carry is the cumulative count of
    # infections before day t, seeds included; it is read only where
    # depletion applies: every day with use_pop 2, and with use_pop 1 the
    # last future_time days. There the susceptibles are
    # fmax(pop_floor, population - cumulative) and the new infections
    # susceptible * fmax(0, 1 - exp(-R * infectiousness / susceptible)).
    # Each fmax takes its second argument, with its gradient, when that is at
    # least the first, as upstream's adjoint does.
    # With back-calculation each later day is deconvolve_infections' too:
    # backcalc_prior 2 is a random walk, the previous day times exp(noise).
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
    # Upstream R_adj (generated quantities with use_pop > 0):
    # calculate_Rt(infections, seeding_time, gt_rev_pmf, 0).
    R_adj = cori_rt(infections, seeding_time, gt_rev_pmf, 0)
    # Back-calculation's generated quantities use a generation time rebuilt
    # from delay parameters upstream draws with normal_lb_rng; here they are
    # the input delay_params_sample. gen_R is calculate_Rt over it with the
    # rt_half_window smoothing; it exists only with estimate_r == 0.
    sampled_gt_rev_pmf::Vector{Float64} = estimate_r == 0 ?
        sampled_generation_rev_pmf(delay_np_pmf_use, n_np_values,
            delay_params_sample, delay_max, delay_dist, delay_params_groups,
            delay_np_pmf_groups, delay_types_groups, delay_types_id,
            delay_types_p, delay_id_generation_time) : zeros(0)
    gen_R::Vector{Float64} = estimate_r == 0 ?
        cori_rt(infections, seeding_time, sampled_gt_rev_pmf, rt_half_window) :
        zeros(0)
    # Upstream calculate_growth, on the generation time of the Rt path or of
    # back-calculation. growth_method 0: the log differences of the infections
    # after seeding. 1 (Parag et al.): those of 1e-5 plus the log
    # infectiousness, shifted back by the mean generation time rounded half
    # away from zero, with NaN for the last ones. Upstream rejects any other
    # method; it gives NaN here.
    growth_gt_rev_pmf = estimate_r != 0 ? gt_rev_pmf : sampled_gt_rev_pmf
    r = begin
        n = length(infections) - seeding_time
        out = zeros(n - 1)
        if growth_method == 0
            for i in 1:(n - 1)
                out[i] = log(infections[seeding_time + i + 1]) -
                    log(infections[seeding_time + i])
            end
        elseif growth_method == 1
            g = length(growth_gt_rev_pmf)
            mean_generation = 0.0
            for j in 1:g
                mean_generation += (g - j + 1) * growth_gt_rev_pmf[j]
            end
            shift = floor(Int, mean_generation + 0.5)
            log_infectiousness = zeros(n)
            for s in 1:n
                t = seeding_time + s
                total = 0.0
                for k in 0:min(g - 1, t - 1)
                    total += infections[t - k] * growth_gt_rev_pmf[g - k]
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
    reporting_rev_pmf = begin
        pmf = zeros(length(reporting_pmf))
        for k in eachindex(reporting_pmf)
            pmf[length(reporting_pmf) - k + 1] = reporting_pmf[k]
        end
        pmf
    end
    # Stan's simplex[week_effect] (Stan >= 2.37): softmax of the isometric
    # sum-to-zero transform of the week coordinates, with Stan's linear
    # recurrence over i = week_effect - 1, ..., 1.
    week_centred = begin
        z = zeros(week_effect)
        running = 0.0
        for r in 1:(week_effect - 1)
            i = week_effect - r
            w = q[week_offset + i] / sqrt(1.0 * i * (i + 1))
            running += w
            z[i] = z[i] + running
            z[i + 1] = z[i + 1] - w * i
        end
        z
    end
    week_log_normaliser = begin
        top = week_effect > 0 ? week_centred[1] : 0.0
        for j in 2:week_effect
            top = max(top, week_centred[j])
        end
        total = 0.0
        for j in 1:week_effect
            total += exp(week_centred[j] - top)
        end
        top + log(total)
    end
    week_simplex = begin
        x = zeros(week_effect)
        for j in 1:week_effect
            x[j] = exp(week_centred[j] - week_log_normaliser)
        end
        x
    end
    # The simplex has no prior beyond upstream's implicit uniform one, so only
    # the transform's Jacobian enters: sum(log x) + log(week_effect) / 2.
    week_log_jacobian = begin
        total = 0.0
        if week_effect > 1
            for j in 1:week_effect
                total += week_centred[j] - week_log_normaliser
            end
            total += 0.5 * log(1.0 * week_effect)
        end
        total
    end
    reports = begin
        out = zeros(n_time)
        for day in 1:n_time
            t = seeding_time + day
            if length(reporting_rev_pmf) == 0
                out[day] = infections[t]
            else
                total = 0.0
                for lag in 0:min(length(reporting_rev_pmf) - 1, t - 1)
                    total += infections[t - lag] *
                        reporting_rev_pmf[length(reporting_rev_pmf) - lag]
                end
                out[day] = total
            end
            # Upstream day_of_week_effect: reports .* (week_effect * simplex)[day].
            if week_effect > 1
                out[day] = out[day] * (week_effect * week_simplex[day_of_week[day]])
            end
            # Upstream scale_obs, after the week effect.
            if obs_scale
                out[day] = out[day] * fraction
            end
        end
        out
    end
    # Explicit corrected main change of variables. The lognormal law on
    # R[1] is Normal(log(R[1])) - log(R[1]); Stan's exp(R_mean) coordinate
    # contributes q[1] and init_priors_lp contributes log(R[1])-q[1].
    # With back-calculation there is no initial-Rt prior, R_mean or rt_lp
    # (breakpoint and initial-infection priors); bp_sd keeps its Jacobian.
    # Upstream's init_priors_lp applies the R0 prior to R[1] as apply_prior_lp
    # does: the family rt_prior_dist with parameters rt_meanlog and rt_sdlog
    # (upstream's order), truncated to [rt_prior_lower, rt_prior_upper], so a
    # value outside gives -Inf. The truncation's normalising constant depends
    # on data only and is left out.
    initial_rt_log_prior = estimate_r != 0 ?
        (R[1] < rt_prior_lower || R[1] > rt_prior_upper ? -Inf :
            prior_log_density(R[1], rt_prior_dist, rt_meanlog, rt_sdlog)) : 0.0
    initial_rt_relative_log_jacobian = estimate_r != 0 ? log_R[1] - q[1] : 0.0
    positive_log_jacobian = (estimate_r != 0 ? q[1] : 0.0) +
        (bp_n > 0 ? q[rt_offset + 1] : 0.0)
    breakpoint_log_prior = begin
        total = 0.0
        if bp_n > 0 && estimate_r != 0
            sd = exp(q[rt_offset + 1])
            total += normal(0.0, bp_prior_sd).logpdf(sd)
            for j in 1:bp_n
                total += normal(0.0, sd).logpdf(q[rt_offset + 1 + j])
            end
        end
        total
    end
    initial_infections_log_prior = estimate_r != 0 ?
        normal(initial_guess, initial_sd).logpdf(q[2]) : 0.0
    gp_log_jacobian = gp_on ? gp_alpha_log_jacobian + gp_rho_log_jacobian : 0.0
    gp_log_prior = begin
        total = 0.0
        if gp_on
            if alpha_estimated
                total += prior_log_density(gp_alpha, alpha_prior_dist, alpha_prior_mean,
                    alpha_prior_sd)
            end
            if rho_estimated
                total += prior_log_density(gp_rho, rho_prior_dist, rho_prior_meanlog,
                    rho_prior_sdlog)
            end
            for j in 1:gp_basis_count
                total += normal(0.0, 1.0).logpdf(q[eta_offset + j])
            end
        end
        total + gp_log_jacobian
    end
    log_prior = gp_log_prior + initial_rt_log_prior + initial_rt_relative_log_jacobian +
        positive_log_jacobian + breakpoint_log_prior +
        initial_infections_log_prior + params_log_prior +
        params_log_jacobian + week_log_jacobian + delay_np_log_prior +
        delay_params_log_prior
    # Upstream truncate_obs: the observed window is the first n_centre days.
    # With a truncation delay (any nonzero delay_id_truncation, as upstream),
    # its last days are multiplied by the reversed cumulative truncation PMF.
    truncation_pmf = delay_id_truncation != 0 ?
        composed_delay_pmf(delay_component_pmf, n_np_values,
            delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
            delay_types_p, delay_id_truncation) :
        zeros(0)
    truncation_rev_cmf = begin
        cmf = zeros(length(truncation_pmf))
        running = 0.0
        for k in eachindex(truncation_pmf)
            running += truncation_pmf[k]
            cmf[length(truncation_pmf) - k + 1] = running
        end
        cmf
    end
    obs_reports = begin
        out = zeros(n_centre)
        for day in 1:n_centre
            out[day] = reports[day]
        end
        joint = min(n_centre, length(truncation_rev_cmf))
        for j in 1:joint
            out[n_centre - joint + j] = out[n_centre - joint + j] *
                truncation_rev_cmf[length(truncation_rev_cmf) - joint + j]
        end
        # Upstream accumulate_reports: a nonzero accumulate[i] adds day i's
        # (already accumulated) reports to day i + 1, within the window.
        if any_accumulate
            for i in 1:(n_centre - 1)
                if accumulate[i] != 0
                    out[i + 1] = out[i + 1] + out[i]
                end
            end
        end
        out
    end
    # Each observation's log-density without its count normaliser -log(y!).
    log_lik = begin
        terms = zeros(length(cases))
        for i in eachindex(cases)
            rate = obs_reports[case_times[i]]
            terms[i] = obs_weight * if observation_family == 1
                # Upstream reporting_phi has no density clamp or RNG fallback.
                phi = 1.0 / (dispersion * dispersion)
                negative_binomial2(rate, phi).logkernel(cases[i])
            else
                poisson(rate).logkernel(cases[i])
            end
        end
        terms
    end
    # The weighted normalisers read only data. As their own recipe a caller can
    # prepare them once per data set, as it does gp_basis.
    count_log_normaliser::Float64 = begin
        total = 0.0
        for i in eachindex(cases)
            total += obs_weight * (observation_family == 1 ?
                negative_binomial2(;).lognormalizer(cases[i]) :
                poisson(;).lognormalizer(cases[i]))
        end
        total
    end
    log_density = log_prior + sum(log_lik) + count_log_normaliser
    return log_density
end

function primary_rt_delay_fixture()
    (; q = [log(1.15), log(10.0), log(0.15), 0.12, -0.2,
            log(0.15), log(5.0), -0.4, 0.2, 0.6, -0.3],
       cases = Int64[9, 12, 12, 13, 13, 15, 16, 16, 18, 19, 20, 22],
       case_times = Int64.(1:12), delay_np_pmf = [0.0, 0.2, 0.5, 0.3, 0.2, 0.5, 0.3],
       delay_np_pmf_groups = Int64[1, 5, 8], delay_types_groups = Int64[1, 2, 3],
       delay_types_id = Int64[1, 2], delay_id_generation_time = Int64(1),
       n_time = Int64(15), seeding_time = Int64(3), rt_meanlog = log(1.1),
       rt_sdlog = 0.4, initial_sd = 2.0, initial_window = Int64(7),
       growth_tolerance = 1e-3, growth_max_steps = Int64(100), obs_weight = 1.0,
       bp_n = Int64(2), breakpoints = Int64[fill(1,4); fill(2,4); fill(3,7)],
       n_centre = Int64(12), delay_id_reporting = Int64(2), bp_prior_sd = 0.1,
       gp_on = true, gp_M = Int64(4), gp_L = 1.5, gp_future_fixed = false,
       gp_fixed_from = Int64(0), alpha_prior_mean = 0.0, alpha_prior_sd = 0.2,
       rho_prior_meanlog = log(7.0), rho_prior_sdlog = 0.5,
       gp_stationary = true, rho_lower = 0.0, rho_upper = Inf,
       observation_family = Int64(0), reporting_overdispersion = 0.25,
       params_lower = Float64[],
       params_upper = Float64[], prior_dist = Int64[],
       prior_dist_params = Float64[], overdispersion_index = Int64(0),
       week_effect = Int64(1), day_of_week = ones(Int64, 15),
       obs_scale = false, fraction_observed = 1.0, fraction_index = Int64(0),
       delay_np_est_groups = Int64[1], delay_np_est_alpha = Float64[],
       delay_np_est_pos = Int64[], delay_id_truncation = Int64(0),
       any_accumulate = false, accumulate = Int64[], delay_types_p = Int64[0, 0],
       delay_max = Int64[], delay_dist = Int64[], delay_params_lower = Float64[],
       delay_params_mean = Float64[], delay_params_sd = Float64[],
       delay_params_groups = Int64[1], delay_weight = Int64[],
       use_pop = Int64(0), pop = 0.0, pop_index = Int64(0), pop_floor = 1.0,
       future_time = Int64(0), estimate_r = Int64(1), backcalc_prior = Int64(0),
       shifted_cases = Float64[], rt_half_window = Int64(0),
       growth_method = Int64(0), delay_params_sample = Float64[],
       alpha_estimated = true, alpha_value = 0.0, alpha_lower = 0.0,
       alpha_upper = Inf, alpha_prior_dist = Int64(2), rho_estimated = true,
       rho_value = 0.0, rho_prior_dist = Int64(0), rt_prior_dist = Int64(0),
       rt_prior_lower = 0.0, rt_prior_upper = Inf, gp_type = Int64(2),
       nu = 1.5, w0 = 1.0)
end
