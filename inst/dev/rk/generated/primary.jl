# Numerical smoke model derived from EpiNow2 main 5f089a4d, MIT EpiForecasts.
# R_to_r's Newton method carries upstream Apache-2.0 CDCgov provenance.
# Domain-specific source; intended owner is the downstream EpiNow2 RK port.
using ReactiveKernels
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
    gp_squared_exponential::Bool, params_lower::Vector{Float64},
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
    future_time::Int64) = begin

    # q = [log(R_mean), initial_infections, log(bp_sd), bp_effects...,
    #      log(alpha), rho, eta..., params..., week..., log(delay_np_est_raw)...,
    #      log(delay_params - delay_params_lower)...]
    # The week_effect - 1 week coordinates exist only when week_effect > 1.
    # One delay coordinate per entry of delay_np_est_alpha, then one per
    # parametric-delay parameter.
    # The bp_sd/effect coordinates are absent when bp_n == 0.
    # One model, runtime GP on/off; all deterministic/simulation queries are
    # WANT cuts of this same graph. Alpha/rho/eta coordinates exist only on.
    # params are upstream's estimated observation parameters, one coordinate
    # each; an index of 0 selects the fixed data value (overdispersion,
    # fraction observed) instead.
    gp_offset = bp_n > 0 ? bp_n + 3 : 2
    params_offset = gp_offset + (gp_on ? gp_M + 2 : 0)
    week_offset = params_offset + length(params_lower)
    delay_np_offset = week_offset + (week_effect > 1 ? week_effect - 1 : 0)
    delay_params_offset = delay_np_offset + length(delay_np_est_alpha)
    gp_noise_time = gp_stationary ? n_time : n_time - 1
    gp_dimension = gp_on ? (gp_future_fixed ? gp_noise_time - (n_time - n_centre) + gp_fixed_from : gp_noise_time) : 0
    gp_alpha = gp_on ? exp(q[gp_offset + 1]) : 0.0
    gp_rho = if gp_on
        isfinite(rho_upper) ? rk_affine_logistic(rho_lower, rho_upper, q[gp_offset + 2]) :
            rho_lower + exp(q[gp_offset + 2])
    else
        1.0
    end
    gp_rho_log_jacobian = if gp_on
        if isfinite(rho_upper)
            u = q[gp_offset + 2]
            log(rho_upper - rho_lower) - abs(u) - 2 * rk_log1pexp(-abs(u))
        else
            q[gp_offset + 2]
        end
    else
        0.0
    end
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
        weights = zeros(gp_on ? gp_M : 0)
        if gp_on
            rho = 2 * gp_rho / max(gp_dimension - 1, 1)
            if gp_squared_exponential
                # EpiNow2 diagSPD_EQ: square root of the SE spectrum.
                factor = gp_alpha * sqrt(sqrt(2 * pi) * rho)
                exponent = -0.25 * (rho * pi / 2 / gp_L)^2
                for j in 1:gp_M
                    weights[j] = factor * exp(exponent * j * j)
                end
            else
                factor = 2 * gp_alpha * (sqrt(3.0) / rho)^1.5
                for j in 1:gp_M
                    index = pi / (2 * gp_L) * j
                    weights[j] = factor / (3 / (rho * rho) + index * index)
                end
            end
        end
        weights
    end
    # Data-only, time-major basis. A WANT query can prepare this once; a
    # later density query can supply it through HAVE without changing the model.
    gp_basis::Vector{Float64} = begin
        table = zeros(gp_on ? gp_dimension * gp_M : 0)
        if gp_on
            for t in 1:gp_dimension
                for j in 1:gp_M
                    table[(t - 1) * gp_M + j] = sin(pi / (2 * gp_L) * (gp_x[t] + gp_L) * j) / sqrt(gp_L)
                end
            end
        end
        table
    end
    # Upstream update_gp: noise = PHI * (diagSPD .* eta). Each coefficient is
    # formed once, so the reverse pass accumulates one adjoint per basis term.
    gp_coefficients = begin
        coefficients = zeros(gp_on ? gp_M : 0)
        for j in eachindex(coefficients)
            coefficients[j] = gp_spectral[j] * q[gp_offset + 2 + j]
        end
        coefficients
    end
    gp_noise = begin
        noise = zeros(gp_dimension)
        if gp_on
            for t in 1:gp_dimension
                value = 0.0
                for j in 1:gp_M
                    value += gp_basis[(t - 1) * gp_M + j] * gp_coefficients[j]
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
            levels[j + 1] = levels[j] + q[j + 3]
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
        path = zeros(n_time)
        for t in 1:n_time
            path[t] = q[1] - centre + breakpoint_levels[breakpoints[t]] + gp_path[t]
        end
        path
    end
    R = begin
        path = zeros(n_time)
        for t in 1:n_time
            path[t] = exp(log_R[t])
        end
        path
    end
    reproduction_number = R[1]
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
    # Upstream discretised_pmf: primarycensored_sone_pmf_vectorized with a
    # uniform primary window of one day, L = 0 and D = delay_max + 1. The
    # censored log CDF at day d comes from the closed-form terms at d and d - 1
    # (primarycensored_uniform_lcdf_from_terms); the PMF is its increments
    # divided by the CDF at delay_max + 1. delay_dist 1 is the lognormal
    # (meanlog, sdlog), 2 the gamma (shape, rate) and 3 the Weibull (shape,
    # scale). Any other code gives an undefined (NaN) PMF.
    delay_p_pmf = begin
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
    # The nonparametric segments end where delay_np_pmf_groups says, as
    # upstream indexes them, so a delay_np_pmf shorter than its groups fails
    # its bounds check instead of reading parametric mass.
    n_np_values = delay_np_pmf_groups[length(delay_np_pmf_groups)] - 1
    delay_component_pmf = begin
        values = zeros(n_np_values + length(delay_p_pmf))
        for k in 1:n_np_values
            values[k] = delay_np_pmf_use[k]
        end
        for k in eachindex(delay_p_pmf)
            values[n_np_values + k] = delay_p_pmf[k]
        end
        values
    end
    generation_pmf = composed_delay_pmf(delay_component_pmf, n_np_values,
        delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
        delay_types_p, delay_id_generation_time)
    # As upstream, any nonzero delay_id_reporting selects a reporting delay.
    reporting_pmf = delay_id_reporting != 0 ?
        composed_delay_pmf(delay_component_pmf, n_np_values,
            delay_np_pmf_groups, delay_max, delay_types_groups, delay_types_id,
            delay_types_p, delay_id_reporting) :
        zeros(0)
    gt_rev_pmf = begin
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
            u = q[params_offset + k]
            values[k] = if isfinite(params_lower[k])
                isfinite(params_upper[k]) ?
                    rk_affine_logistic(params_lower[k], params_upper[k], u) :
                    params_lower[k] + exp(u)
            elseif isfinite(params_upper[k])
                params_upper[k] - exp(u)
            else
                u
            end
        end
        values
    end
    params_log_jacobian = begin
        total = 0.0
        for k in eachindex(params_lower)
            u = q[params_offset + k]
            total += if isfinite(params_lower[k])
                isfinite(params_upper[k]) ?
                    log(params_upper[k] - params_lower[k]) - abs(u) -
                        2 * rk_log1pexp(-abs(u)) :
                    u
            else
                isfinite(params_upper[k]) ? u : 0.0
            end
        end
        total
    end
    # params_lp: prior_dist 0 lognormal, 1 gamma (shape, rate), 2 normal.
    # Upstream rejects any other code; the density is then undefined (NaN).
    params_log_prior = begin
        total = 0.0
        for k in eachindex(params_lower)
            prior_a = prior_dist_params[2 * k - 1]
            prior_b = prior_dist_params[2 * k]
            total += if prior_dist[k] == 0
                lognormal(prior_a, prior_b).logpdf(params[k])
            elseif prior_dist[k] == 1
                gamma(prior_a, prior_b).logpdf(params[k])
            elseif prior_dist[k] == 2
                normal(prior_a, prior_b).logpdf(params[k])
            else
                NaN
            end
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
    first_seed = obs_scale ? exp(q[2] - growth * seeding_time) / fraction :
        exp(q[2] - growth * seeding_time)
    # Upstream renewal_infections. The carry is the cumulative count of
    # infections before day t, seeds included; it is read only where
    # depletion applies: every day with use_pop 2, and with use_pop 1 the
    # last future_time days. There the susceptibles are
    # fmax(pop_floor, population - cumulative) and the new infections
    # susceptible * fmax(0, 1 - exp(-R * infectiousness / susceptible)).
    # Each fmax takes its second argument, with its gradient, when that is at
    # least the first, as upstream's adjoint does.
    infections = scan(2:(seeding_time + n_time); init = first_seed,
        history = [first_seed]) do cumulative, t, earlier
        next = if t <= seeding_time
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
                infected = 1.0 - exp(-(R[day] * infectiousness / susceptible))
                susceptible * (infected >= 0.0 ? infected : 0.0)
            else
                R[day] * infectiousness
            end
        end
        (cumulative + next, next)
    end
    # Upstream R_adj (generated quantities with use_pop > 0):
    # calculate_Rt(infections, seeding_time, gt_rev_pmf, 0), each day's
    # infections over 1e-5 plus its infectiousness, lag zero included.
    R_adj = begin
        out = zeros(n_time)
        for day in 1:n_time
            t = seeding_time + day
            infectiousness = 1e-5
            total = 0.0
            for k in 0:min(length(gt_rev_pmf) - 1, t - 1)
                total += infections[t - k] * gt_rev_pmf[length(gt_rev_pmf) - k]
            end
            infectiousness += total
            out[day] = infections[t] / infectiousness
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
    initial_rt_log_prior = normal(rt_meanlog, rt_sdlog).logpdf(log_R[1]) - log_R[1]
    initial_rt_relative_log_jacobian = log_R[1] - q[1]
    positive_log_jacobian = q[1] + (bp_n > 0 ? q[3] : 0.0)
    breakpoint_log_prior = begin
        total = 0.0
        if bp_n > 0
            sd = exp(q[3])
            total += normal(0.0, bp_prior_sd).logpdf(sd)
            for j in 1:bp_n
                total += normal(0.0, sd).logpdf(q[j + 3])
            end
        end
        total
    end
    gp_log_jacobian = gp_on ? q[gp_offset + 1] + gp_rho_log_jacobian : 0.0
    gp_log_prior = begin
        total = 0.0
        if gp_on
            total += normal(alpha_prior_mean, alpha_prior_sd).logpdf(gp_alpha)
            total += normal(rho_prior_meanlog, rho_prior_sdlog).logpdf(log(gp_rho)) - log(gp_rho)
            for j in 1:gp_M
                total += normal(0.0, 1.0).logpdf(q[gp_offset + 2 + j])
            end
        end
        total + gp_log_jacobian
    end
    log_prior = gp_log_prior + initial_rt_log_prior + initial_rt_relative_log_jacobian +
        positive_log_jacobian + breakpoint_log_prior +
        normal(initial_guess, initial_sd).logpdf(q[2]) + params_log_prior +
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
    log_lik = begin
        terms = zeros(length(cases))
        for i in eachindex(cases)
            rate = obs_reports[case_times[i]]
            terms[i] = obs_weight * if observation_family == 1
                # Upstream reporting_phi has no density clamp or RNG fallback.
                phi = 1.0 / (dispersion * dispersion)
                negative_binomial2(rate, phi).logpdf(cases[i])
            else
                poisson(rate).logpdf(cases[i])
            end
        end
        terms
    end
    log_density = log_prior + sum(log_lik)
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
       gp_squared_exponential = false, params_lower = Float64[],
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
       future_time = Int64(0))
end
