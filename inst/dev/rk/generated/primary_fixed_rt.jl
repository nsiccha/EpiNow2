# Numerical smoke model derived from EpiNow2 main 5f089a4d, MIT EpiForecasts.
# R_to_r's Newton method carries upstream Apache-2.0 CDCgov provenance.
# Domain-specific source; intended owner is the downstream EpiNow2 RK port.
using ReactiveKernels
using ReactiveKernelsDistributionKernels.DistributionKernelSources:
    normal, poisson, negative_binomial2

@kernel primary_fixed_rt(q::Vector{Float64}, cases::Vector{Int64},
    case_times::Vector{Int64}, generation_pmf::Vector{Float64},
    n_time::Int64, seeding_time::Int64, rt_meanlog::Float64,
    rt_sdlog::Float64, initial_sd::Float64, initial_window::Int64,
    growth_tolerance::Float64, growth_max_steps::Int64,
    obs_weight::Float64, observation_family::Int64,
    reporting_overdispersion::Float64) = begin

    reproduction_number = exp(q[1])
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

    infections = scan(2:(seeding_time + n_time); init = 0.0,
        history = [exp(q[2] - growth * seeding_time)]) do carry, t, earlier
        next = if t <= seeding_time
            earlier[t - 1] * exp(growth)
        else
            # generation_pmf[1] must be zero, as required by EpiNow2.
            # The zero current-day summand therefore need not read an
            # unwritten current scan cell.
            reproduction_number * sum(
                earlier[t - k] * gt_rev_pmf[length(gt_rev_pmf) - k]
                for k in 1:min(length(gt_rev_pmf) - 1, t - 1); init = 0.0)
        end
        (carry, next)
    end
    reports = begin
        out = zeros(n_time)
        for t in 1:n_time
            out[t] = infections[seeding_time + t]
        end
        out
    end
    R = fill(reproduction_number, n_time)
    # Lognormal initial-Rt prior plus the positive-coordinate Jacobian;
    # current upstream's corrected init_priors_lp yields normal(log(R)).
    log_prior = normal(rt_meanlog, rt_sdlog).logpdf(q[1]) +
        normal(initial_guess, initial_sd).logpdf(q[2])
    log_lik = begin
        terms = zeros(length(cases))
        for i in eachindex(cases)
            rate = reports[case_times[i]]
            terms[i] = obs_weight * if observation_family == 1
                # Upstream reporting_phi has no density clamp or RNG fallback.
                phi = 1.0 / (reporting_overdispersion * reporting_overdispersion)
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

function primary_fixed_rt_fixture()
    (; q = [log(1.15), log(10.0)],
       cases = Int64[9, 12, 12, 13, 13, 15, 16, 16, 18, 19, 20, 22],
       case_times = Int64.(1:12), generation_pmf = [0.0, 0.2, 0.5, 0.3],
       n_time = Int64(15), seeding_time = Int64(3),
       rt_meanlog = log(1.1), rt_sdlog = 0.4, initial_sd = 2.0,
       initial_window = Int64(7), growth_tolerance = 1e-3,
       growth_max_steps = Int64(100), obs_weight = 1.0,
       observation_family = Int64(0), reporting_overdispersion = 0.25)
end

if abspath(PROGRAM_FILE) == @__FILE__
    inputs = primary_fixed_rt_fixture()
    kernel = prepare(primary_fixed_rt)
    println("log_density=", kernel(values(inputs)...))
    for name in (:initial_guess, :gt_rev_pmf, :growth, :infections, :reports, :log_lik)
        query = prepare(primary_fixed_rt; have = Tuple(keys(inputs)), want = name)
        println(name, "=", query(values(inputs)...))
    end
end
