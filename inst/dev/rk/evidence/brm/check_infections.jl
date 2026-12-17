using BayesianRegressionModels
using EpiRenewal
using Distributions
using ReactiveKernels, ReactiveKernelsPPL
using Enzyme, ADTypes, LogDensityProblems
using JSON

include(joinpath(@__DIR__, "../../generated/brm_models.jl"))
include(joinpath(@__DIR__, "compiled_points.jl"))
length(ARGS) >= 1 || error("usage: julia check_infections.jl POINTS.jl [smoke|all|REGEX] [OUTPUT.json] [COMPILED_DIR] [fixed]")
include(ARGS[1])

const AD = AutoEnzyme(; mode = Enzyme.Reverse)

function cut_difference(value, oracle)
    length(value) == length(oracle) || return Inf
    isnan.(value) == isnan.(oracle) || return Inf
    maximum((isnan(a) ? 0.0 : abs(a - b) / (1 + abs(b)) for (a, b) in
        zip(value, oracle)); init = 0.0)
end

# Inverse of RKPPL/Stan restricted transform on (lo, hi)
function inv_bound_transform(x::Float64, lo::Float64, hi::Float64)
    if isfinite(lo) && isfinite(hi)
        return log((x - lo) / (hi - x))
    elseif isfinite(lo)
        return log(x - lo)
    elseif isfinite(hi)
        return log(hi - x)
    else
        return x
    end
end

# Log |dx / dv| of RKPPL/Stan restricted transform evaluated at constrained x in (lo, hi)
function log_abs_det_bound(x::Float64, lo::Float64, hi::Float64)
    if isfinite(lo) && isfinite(hi)
        return log((x - lo) * (hi - x) / (hi - lo))
    elseif isfinite(lo)
        return log(x - lo)
    elseif isfinite(hi)
        return log(hi - x)
    else
        return 0.0
    end
end

# Build mapping between Stan coordinates and BRM coordinates for one group.
# Returns:
# - direct_pairs: Vector{Tuple{Int,Int}} of (stan_i, brm_i) identity-mapped coords
# - stan_Rmean, brm_R0: Int (0 if backcalc)
# - stan_bpsd, brm_bpsd: Int (0 if bp_n == 0 or backcalc)
# - stan_bpeff, brm_bpz: Vector{Int} (empty if bp_n == 0 or backcalc)
# - nuisance_bpsd: Int (Stan dead bp_sd coord when estimate_r == 0 && bp_n > 0)
# - nuisance_bpeff: Vector{Int} (Stan dead bp_effects coords when estimate_r == 0 && bp_n > 0)
function build_coord_map(brm_names::Vector{Symbol}, stan_coords, d, bd)
    brm_idx = Dict{Symbol,Int}(n => i for (i, n) in enumerate(brm_names))
    # With `mode = :data` the starting values are vectors of length estimate_r.
    start_coordinate(name) = haskey(brm_idx, name) ? name : Symbol(name, ".1")
    free_rev = Dict{Int,Int}(p => i for (i, p) in enumerate(bd.dp_free_pos))
    pos_rev  = Dict{Int,Int}(p => i for (i, p) in enumerate(bd.dp_pos_pos))
    flat_rev = Dict{Int,Int}(p => i for (i, p) in enumerate(bd.dp_flat_pos))
    est_r = Int(d.estimate_r) != 0

    direct_pairs = Tuple{Int,Int}[]
    stan_Rmean = 0
    brm_R0 = 0
    stan_bpsd = 0
    brm_bpsd = 0
    stan_bpeff = Int[]
    brm_bpz = Int[]
    nuisance_bpsd = 0
    nuisance_bpeff = Int[]
    used_brm = falses(length(brm_names))

    for (si, (sym, k)) in enumerate(stan_coords)
        if sym === :R_mean
            stan_Rmean = si
            brm_R0 = brm_idx[start_coordinate(:R0)]
            used_brm[brm_R0] = true
        elseif sym === :bp_sd
            if est_r
                stan_bpsd = si
                brm_bpsd = brm_idx[Symbol("bp_sd.1")]
                used_brm[brm_bpsd] = true
            else
                nuisance_bpsd = si
            end
        elseif sym === :bp_effects
            if est_r
                push!(stan_bpeff, si)
                bi = brm_idx[Symbol("rw_bp_raw_bp_week.z.", k)]
                push!(brm_bpz, bi)
                used_brm[bi] = true
            else
                push!(nuisance_bpeff, si)
            end
        else
            target = if sym === :initial_infections
                start_coordinate(:initial_infections)
            elseif sym === :params
                Symbol("params.", k)
            elseif sym === :eta
                Symbol("gp_noise.beta_raw.", k)
            elseif sym === :day_of_week_simplex
                Symbol("day_of_week_simplex.", k)
            elseif sym === :delay_np_est_raw
                Symbol("delay_np_est_raw.", k)
            elseif sym === :delay_params
                if haskey(free_rev, k)
                    Symbol("delay_params_free.", free_rev[k])
                elseif haskey(pos_rev, k)
                    Symbol("delay_params_pos.", pos_rev[k])
                elseif haskey(flat_rev, k)
                    Symbol("delay_params_flat.", flat_rev[k])
                else
                    error("unmapped delay_params[$k]")
                end
            else
                error("unknown Stan coord $sym[$k]")
            end
            haskey(brm_idx, target) || error("missing BRM coord $target in $brm_names")
            bi = brm_idx[target]
            used_brm[bi] = true
            push!(direct_pairs, (si, bi))
        end
    end
    all(used_brm) || error("unmatched BRM coords: $(brm_names[.!used_brm])")
    (; direct_pairs, stan_Rmean, brm_R0, stan_bpsd, brm_bpsd, stan_bpeff, brm_bpz,
       nuisance_bpsd, nuisance_bpeff, est_r)
end

# Stan's gradient of one point in BRM coordinates, where the renewal model's
# coordinates differ from Stan's by more than a permutation: undoes both
# bijections of run_infections_gate (log R0 = R_mean + delta_rt_1 and
# z = bp_effects / bp_sd) applied to Stan's gradient less its attribution.
function stan_gradient_in_brm(cmap, G, u, grad_d1, bp_sd_val, bp_n,
        d_v_d_logR0, d_logJ_d_logR0)
    g_mid = zeros(length(u))
    for (si, bi) in cmap.direct_pairs
        g_mid[bi] = G[si]
    end
    g_mid[cmap.brm_R0] = G[cmap.stan_Rmean]
    if cmap.stan_bpsd > 0
        dot_zg = 0.0
        for (si, bi) in zip(cmap.stan_bpeff, cmap.brm_bpz)
            g_mid[bi] = G[si] * bp_sd_val
            dot_zg += u[bi] * g_mid[bi]
        end
        g_mid[cmap.brm_bpsd] = G[cmap.stan_bpsd] + dot_zg + bp_n
    end
    g_logR0 = g_mid[cmap.brm_R0]
    target = g_mid .- g_logR0 .* grad_d1
    target[cmap.brm_R0] = (g_logR0 - d_logJ_d_logR0) / d_v_d_logR0
    target
end

function run_infections_gate(groups; output_json = nothing,
        compiled_dir = nothing, fixed = false)
    # One declaration serves every group. `fixed` instead checks the
    # declarations with the GP and mode fixed, one per (gp, mode) in use.
    buckets = Dict{Tuple{Symbol,Symbol}, Vector{Any}}()
    for g in groups
        cfg = fixed ? epinow2_infections_config(g.data) :
            (gp = :data, mode = :data)
        push!(get!(buckets, (cfg.gp, cfg.mode), Any[]), g)
    end
    # Sort classes largest-first so the big renewal classes run first
    ordered_keys = sort!(collect(keys(buckets)); by = k -> (-length(buckets[k]), string(k)))
    println("Checking ", length(groups), " groups across ", length(ordered_keys), " (gp, mode) classes")
    for k in ordered_keys
        println("  class ", k, ": ", length(buckets[k]), " groups")
    end
    flush(stdout)

    n_pass = 0
    n_fail = 0
    total_reused = 0
    worst = Dict{String,Float64}()
    track(k, v) = (worst[k] = max(get(worst, k, 0.0), v))
    results = Any[]
    failures = String[]

    for (gp, mode) in ordered_keys
        cls_groups = buckets[(gp, mode)]
        builder = epinow2_infections_model(; gp = gp, mode = mode)
        program = !fixed ? "epinow2" :
            mode === :renewal ? "epi_$gp" : "epi_$(mode)_$gp"
        compiled_rows = Any[]
        native_rows = Any[]
        rk0 = nothing
        println("\n=== CLASS (gp=:$gp, mode=:$mode) [$(length(cls_groups)) groups] ===")
        flush(stdout)

        for group in cls_groups
            t0 = time()
            d = group.data
            bd = epinow2_infections_brm_data(d)
            reused_ok = false
            rk_use = if rk0 === nothing
                rk0 = RKBRMI(builder(bd))
                rk0
            else
                try
                    r = reprocess(rk0, bd; freeze_constants = false)
                    total_reused += 1
                    reused_ok = true
                    r
                catch err
                    println("  [reprocess fallback ", group.name, ": ",
                        first(sprint(showerror, err), 160), "]")
                    flush(stdout)
                    RKBRMI(builder(bd))
                end
            end
            built = reused_ok ? rk0.model : rk_use.model
            plan = rk_bound_plan(rk_use)
            brm_names = coordinate_names(rk_use.model.layout)
            cmap = try
                build_coord_map(brm_names, group.coordinates, d, bd)
            catch err
                println("FAIL [COORD] ", group.name, ": ", sprint(showerror, err))
                flush(stdout)
                push!(failures, "$(group.name) coord")
                n_fail += 1
                continue
            end

            # Helper to pack q_stan -> u_brm (with placeholder R0 = 0 first, then filled using delta_rt_1)
            n_brm = length(brm_names)
            u_init = zeros(n_brm)
            q0 = group.points[1].q
            for (si, bi) in cmap.direct_pairs
                u_init[bi] = q0[si]
            end
            if cmap.stan_bpsd > 0
                u_init[cmap.brm_bpsd] = q0[cmap.stan_bpsd]
                bp_sd_0 = exp(q0[cmap.stan_bpsd])
                for (si, bi) in zip(cmap.stan_bpeff, cmap.brm_bpz)
                    u_init[bi] = q0[si] / bp_sd_0
                end
            end

            # Prepare delta_rt_1 AD pullback when estimate_r != 0
            q_d1_ad = cmap.est_r ?
                prepare_query_ad(prepare_ad_pullback, built, plan, (:delta_rt_1,), AD, 1.0, u_init) :
                nothing
            if cmap.est_r
                d1_0, _ = ad_value_and_pullback(q_d1_ad, 1.0, u_init)
                R0_0 = exp(q0[cmap.stan_Rmean] + d1_0)
                u_init[cmap.brm_R0] = inv_bound_transform(R0_0, Float64(d.rt_prior_lower), Float64(d.rt_prior_upper))
            end

            sampler_q = prepare_sampler(built, plan, u_init; backend = AD)
            cut_names = Tuple(keys(group.points[1].cuts))
            cuts_q = isempty(cut_names) ? nothing : prepare_query(built, plan, cut_names)

            lo_rt = Float64(d.rt_prior_lower)
            hi_rt = Float64(d.rt_prior_upper)
            bp_n = cmap.est_r ? Int(d.bp_n) : 0

            offsets = Float64[]
            g_max_abs = 0.0
            g_max_rel = 0.0
            c_max = 0.0
            pt_records = Any[]
            grp_failed = false

            grad_brm = zeros(n_brm)
            grad_d1 = zeros(n_brm)

            # Outside the renewal reparametrisation the coordinates are Stan's
            # less the unused breakpoint coordinates of back-calculation.
            stan_kept = first.(sort(cmap.direct_pairs))
            old_to_program = cmap.est_r ? collect(1:n_brm) :
                last.(sort(cmap.direct_pairs))
            cpoints = Any[]
            npoints = Any[]

            for pt in group.points
                q = pt.q
                u = zeros(n_brm)
                for (si, bi) in cmap.direct_pairs
                    u[bi] = q[si]
                end
                bp_sd_val = 1.0
                if cmap.stan_bpsd > 0
                    u[cmap.brm_bpsd] = q[cmap.stan_bpsd]
                    bp_sd_val = exp(q[cmap.stan_bpsd])
                    for (si, bi) in zip(cmap.stan_bpeff, cmap.brm_bpz)
                        u[bi] = q[si] / bp_sd_val
                    end
                end

                log_J_R0 = 0.0
                d_v_d_logR0 = 1.0
                d_logJ_d_logR0 = 0.0
                if cmap.est_r
                    d1, _ = ad_value_and_pullback!(q_d1_ad, grad_d1, 1.0, u)
                    log_R0 = q[cmap.stan_Rmean] + d1
                    R0 = exp(log_R0)
                    u[cmap.brm_R0] = inv_bound_transform(R0, lo_rt, hi_rt)
                    log_J_R0 = log_R0 - log_abs_det_bound(R0, lo_rt, hi_rt)
                    d_v_d_logR0 = (isfinite(lo_rt) && isfinite(hi_rt)) ?
                        R0 * (hi_rt - lo_rt) / ((R0 - lo_rt) * (hi_rt - R0)) :
                        (isfinite(lo_rt) ? R0 / (R0 - lo_rt) : 1.0)
                    d_logJ_d_logR0 = 1.0 -
                        (isfinite(lo_rt) ? R0 / (R0 - lo_rt) : 0.0) +
                        (isfinite(hi_rt) ? R0 / (hi_rt - R0) : 0.0)
                end

                val_brm, _ = sampler_value_and_gradient!(sampler_q, grad_brm, u)

                # Transport value to Stan's unconstrained coordinates
                log_J_bp = cmap.stan_bpsd > 0 ? -bp_n * q[cmap.stan_bpsd] : 0.0
                log_J_nuis = cmap.nuisance_bpsd > 0 ? q[cmap.nuisance_bpsd] : 0.0
                val_stan_equiv = val_brm + log_J_R0 + log_J_bp + log_J_nuis
                push!(offsets, pt.stan_value - val_stan_equiv)

                # Bijection 1: undo R0 = exp(u_Rmean + d1(other_brm))
                g_mid = copy(grad_brm)
                if cmap.est_r
                    g_logR0 = grad_brm[cmap.brm_R0] * d_v_d_logR0 + d_logJ_d_logR0
                    g_mid[cmap.brm_R0] = g_logR0
                    for i in 1:n_brm
                        i == cmap.brm_R0 && continue
                        g_mid[i] += g_logR0 * grad_d1[i]
                    end
                end

                # Bijection 2: undo z = bp_effects / bp_sd and scatter to Stan coordinate order
                g_stan = zeros(length(q))
                for (si, bi) in cmap.direct_pairs
                    g_stan[si] = g_mid[bi]
                end
                if cmap.est_r
                    g_stan[cmap.stan_Rmean] = g_mid[cmap.brm_R0]
                end
                if cmap.stan_bpsd > 0
                    dot_zg = 0.0
                    for (si, bi) in zip(cmap.stan_bpeff, cmap.brm_bpz)
                        g_stan[si] = g_mid[bi] / bp_sd_val
                        dot_zg += u[bi] * g_mid[bi]
                    end
                    g_stan[cmap.stan_bpsd] = g_mid[cmap.brm_bpsd] - dot_zg - bp_n
                end
                if cmap.nuisance_bpsd > 0
                    g_stan[cmap.nuisance_bpsd] = 1.0
                    for si in cmap.nuisance_bpeff
                        g_stan[si] = 0.0
                    end
                end

                res = pt.stan_gradient .- g_stan .- pt.predicted
                ra = maximum(abs, res; init = 0.0)
                rs = maximum((abs(r) / (1 + abs(s)) for (r, s) in zip(res, pt.stan_gradient)); init = 0.0)
                g_max_abs = max(g_max_abs, ra)
                g_max_rel = max(g_max_rel, rs)
                if group.gradient_exception
                    track("excepted_grad_abs", ra)
                else
                    track("grad_abs", ra)
                    track("grad_rel", rs)
                    if !(ra < 5e-7 && rs < 2e-7)
                        grp_failed = true
                        push!(failures, "$(group.name) $(pt.point) grad (abs=$ra, rel=$rs)")
                    end
                end

                if cmap.est_r
                    target = stan_gradient_in_brm(cmap,
                        pt.stan_gradient .- pt.predicted, u, grad_d1,
                        bp_sd_val, bp_n, d_v_d_logR0, d_logJ_d_logR0)
                    track(group.gradient_exception ?
                        "excepted_brm_coordinate_abs" : "brm_coordinate_abs",
                        maximum(abs, target .- grad_brm; init = 0.0))
                    push!(cpoints, compiled_point(pt, u,
                        pt.stan_value - log_J_R0 - log_J_bp, target,
                        zeros(n_brm)))
                    push!(npoints, native_point(pt, val_brm, copy(grad_brm)))
                else
                    push!(cpoints, compiled_point(pt, u,
                        pt.stan_value - log_J_nuis, pt.stan_gradient[stan_kept],
                        pt.predicted[stan_kept]))
                    push!(npoints, native_point(pt, val_brm,
                        grad_brm[old_to_program]))
                end

                cut_diffs = Dict{String,Float64}()
                if cuts_q !== nothing
                    # This function is older than the query, whose rules it
                    # could not call directly.
                    vals = Base.invokelatest(cuts_q, u)
                    vals = length(cut_names) == 1 ? (vals,) : vals
                    for (k, cname) in enumerate(cut_names)
                        cd = cut_difference(vals[k], pt.cuts[cname])
                        cut_diffs[string(cname)] = cd
                        c_max = max(c_max, cd)
                        track("cut_$(cname)", cd)
                        if !(cd <= 1e-10)
                            grp_failed = true
                            push!(failures, "$(group.name) $(pt.point) cut $(cname)=$cd")
                        end
                    end
                end
                push!(pt_records, (; point = pt.point, val_brm, val_stan_equiv, ra, rs, cut_diffs))
            end

            spread = maximum(abs.(offsets .- offsets[1]))
            if group.value_exception
                track("excepted_spread", spread)
            else
                track("spread", spread)
                if !(spread < 1e-9)
                    grp_failed = true
                    push!(failures, "$(group.name) spread=$spread")
                end
            end

            dt = round(time() - t0; digits = 1)
            if !grp_failed
                n_pass += 1
                println("PASS ", rpad(group.name, 48), " spread=", round(spread; sigdigits=3),
                    " g_abs=", round(g_max_abs; sigdigits=3), " cut=", round(c_max; sigdigits=3),
                    " (", dt, "s)")
            else
                n_fail += 1
                println("FAIL ", rpad(group.name, 48), " spread=", spread,
                    " g_abs=", g_max_abs, " g_rel=", g_max_rel, " cut=", c_max, " (", dt, "s)")
            end
            flush(stdout)
            push!(results, (; name = group.name, gp = string(gp), mode = string(mode),
                spread, g_max_abs, g_max_rel, c_max,
                gradient_exception = group.gradient_exception,
                value_exception = group.value_exception,
                points = pt_records))
            push!(compiled_rows, compiled_group(group, bd,
                keys(entry_data(rk0; derived = false)), old_to_program,
                cpoints))
            push!(native_rows, (; group.name, points = npoints))
        end
        if compiled_dir !== nothing
            write_compiled_points(compiled_dir, program, compiled_rows,
                native_rows)
        end
    end

    println("\nSUMMARY: ", n_pass, "/", n_pass + n_fail, " PASS (", n_fail, " FAIL), reprocess_reused=", total_reused)
    println("WORST: ", worst)
    if !isempty(failures)
        println("FAILURES:")
        foreach(f -> println("  ", f), failures)
    end
    flush(stdout)
    if output_json !== nothing
        open(output_json, "w") do io
            JSON.json(io, (; passed = n_pass, failed = n_fail, total_reused, worst, failures, results);
                pretty = 1, allownan = true)
        end
    end
    n_fail == 0 || error(n_fail, " of ", n_pass + n_fail, " groups failed")
end

const SMOKE_NAMES = Set([
    "od_halfnormal_matern32",
    "od_gamma_nonstationary_hold",
    "od_empty_observations",
    "rt_normal_lower_bound_nb2_hold",
    "rt_lognormal_bounded_poisson_gp_off",
    "lognormal_fixed_sd_weight2_nb2_hold",
    "pop_forecast_into_window_nb2_matern32",
    "backcalc_breakpoints_nb2_matern32",
    "periodic_stationary_poisson_basis12",
    "week7_nb2_matern32",
])

mode_arg = length(ARGS) >= 2 ? ARGS[2] : "all"
out_arg = length(ARGS) >= 3 ? ARGS[3] : nothing
compiled_arg = length(ARGS) >= 4 ? ARGS[4] : nothing
fixed_arg = length(ARGS) >= 5 && ARGS[5] == "fixed"

selected = if mode_arg == "smoke"
    [g for g in REFERENCE_GROUPS if g.name in SMOKE_NAMES]
elseif mode_arg == "all"
    REFERENCE_GROUPS
else
    rx = Regex(mode_arg)
    [g for g in REFERENCE_GROUPS if occursin(rx, g.name)]
end

run_infections_gate(selected; output_json = out_arg,
    compiled_dir = compiled_arg, fixed = fixed_arg)
