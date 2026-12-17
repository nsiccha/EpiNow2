using BayesianRegressionModels
using EpiRenewal
using Distributions
using ReactiveKernels, ReactiveKernelsPPL
using Enzyme, ADTypes, LogDensityProblems

include(joinpath(@__DIR__, "../../generated/brm_models.jl"))
include(joinpath(@__DIR__, "compiled_points.jl"))

function map_secondary_coords(brm_names::Vector{Symbol}, stan_coords, brm_data)
    # Build lookup from (stan_sym, stan_idx) -> brm_coord_index
    idx = Dict{Symbol,Int}(n => i for (i, n) in enumerate(brm_names))
    free_rev = Dict{Int,Int}(p => i for (i, p) in enumerate(brm_data.dp_free_pos))
    pos_rev  = Dict{Int,Int}(p => i for (i, p) in enumerate(brm_data.dp_pos_pos))
    flat_rev = Dict{Int,Int}(p => i for (i, p) in enumerate(brm_data.dp_flat_pos))
    perm = Int[]
    for (sym, k) in stan_coords
        target = if sym === :delay_params
            if haskey(free_rev, k)
                Symbol("delay_params_free.", free_rev[k])
            elseif haskey(pos_rev, k)
                Symbol("delay_params_pos.", pos_rev[k])
            elseif haskey(flat_rev, k)
                Symbol("delay_params_flat.", flat_rev[k])
            else
                error("unmapped delay_params[$k]")
            end
        elseif sym === :params
            Symbol("params.", k)
        elseif sym === :day_of_week_simplex
            Symbol("day_of_week_simplex.", k)
        elseif sym === :delay_np_est_raw
            Symbol("delay_np_est_raw.", k)
        else
            error("unknown coord $sym[$k]")
        end
        haskey(idx, target) || error("missing brm coord $target in $brm_names")
        push!(perm, idx[target])
    end
    length(perm) == length(brm_names) || error("dim mismatch: $(length(perm)) vs $(length(brm_names)) ($brm_names)")
    perm
end

const SEC_MODEL = epinow2_secondary_model()
const AD = AutoEnzyme(; mode = Enzyme.Reverse)

# Usage: julia check_secondary.jl [COMPILED_DIR]
function run_secondary_gate(files; compiled_dir = nothing)
    compiled_rows = Any[]
    native_rows = Any[]
    n_pass = 0
    n_fail = 0
    worst_spread = 0.0
    worst_oracle = 0.0
    worst_grad_abs = 0.0
    worst_grad_rel = 0.0
    worst_cut = 0.0
    rk0 = nothing
    reused = 0
    for f in files
        include(f)
        for group in SECONDARY_GROUPS
            t0 = time()
            bd = epinow2_secondary_brm_data(group.data)
            rk_use = if rk0 === nothing
                rk0 = RKBRMI(SEC_MODEL(bd))
                rk0
            else
                try
                    r = reprocess(rk0, bd; freeze_constants = false)
                    reused += 1
                    r
                catch err
                    println("  [reprocess note ", group.name, ": ", first(sprint(showerror, err), 160), " -> fresh RKBRMI]")
                    flush(stdout)
                    RKBRMI(SEC_MODEL(bd))
                end
            end
            plan = rk_bound_plan(rk_use)
            names = coordinate_names(rk_use.model.layout)
            perm = try
                map_secondary_coords(names, group.coordinates, bd)
            catch err
                println("FAIL [COORD] ", group.name, ": ", sprint(showerror, err))
                flush(stdout)
                n_fail += 1
                continue
            end
            u0 = zeros(length(names))
            u0[perm] .= group.points[1].q
            sampler_q = prepare_sampler(rk0.model, plan, u0; backend = AD)
            cut_q = prepare_query(rk0.model, plan, (:secondary,))
            offsets = Float64[]
            g_max_abs = 0.0
            g_max_rel = 0.0
            o_max = 0.0
            c_max = 0.0
            grad = zeros(length(names))
            cpoints = Any[]
            npoints = Any[]
            for pt in group.points
                u = zeros(length(names))
                u[perm] .= pt.q
                val, _ = sampler_value_and_gradient!(sampler_q, grad, u)
                g_stan_order = grad[perm]
                res = pt.stan_gradient .- g_stan_order .- pt.predicted
                ra = maximum(abs, res; init = 0.0)
                rs = maximum((abs(r) / (1 + abs(s)) for (r, s) in zip(res, pt.stan_gradient)); init = 0.0)
                g_max_abs = max(g_max_abs, ra)
                g_max_rel = max(g_max_rel, rs)
                push!(offsets, pt.stan_value - val)
                push!(cpoints, compiled_point(pt, u, pt.stan_value,
                    pt.stan_gradient, pt.predicted))
                push!(npoints, native_point(pt, val, g_stan_order))
                if hasproperty(pt, :oracle_value)
                    od = abs(val - pt.oracle_value) / (1 + abs(pt.oracle_value))
                    o_max = max(o_max, od)
                end
                if hasproperty(pt.cuts, :secondary)
                    sec_val = Base.invokelatest(cut_q, u)
                    cd = maximum(abs(a - b) / (1 + abs(b)) for (a, b) in zip(sec_val, pt.cuts.secondary))
                    c_max = max(c_max, cd)
                end
            end
            spread = maximum(abs.(offsets .- offsets[1]))
            push!(compiled_rows, compiled_group(group, bd,
                keys(entry_data(rk0; derived = false)), perm, cpoints))
            push!(native_rows, (; group.name, points = npoints))
            ok = (spread < 1e-9) && (g_max_abs < 5e-7) && (g_max_rel < 2e-7) && (o_max <= 1e-10) && (c_max <= 1e-10)
            worst_spread = max(worst_spread, spread)
            worst_oracle = max(worst_oracle, o_max)
            worst_grad_abs = max(worst_grad_abs, g_max_abs)
            worst_grad_rel = max(worst_grad_rel, g_max_rel)
            worst_cut = max(worst_cut, c_max)
            if ok
                n_pass += 1
                println("PASS ", rpad(group.name, 34), " spread=", round(spread; sigdigits=3),
                    " oracle=", round(o_max; sigdigits=3), " g_abs=", round(g_max_abs; sigdigits=3),
                    " cut=", round(c_max; sigdigits=3), " (", round(time() - t0; digits=1), "s)")
            else
                n_fail += 1
                println("FAIL ", rpad(group.name, 34), " spread=", spread,
                    " oracle=", o_max, " g_abs=", g_max_abs, " g_rel=", g_max_rel, " cut=", c_max)
            end
            flush(stdout)
        end
    end
    if compiled_dir !== nothing
        write_compiled_points(compiled_dir, "epinow2_secondary",
            compiled_rows, native_rows)
    end
    println("\nSUMMARY: ", n_pass, "/", n_pass + n_fail, " PASS (", n_fail, " FAIL), single-program reprocess reused=", reused)
    println("WORST: spread=", worst_spread, " oracle=", worst_oracle,
        " grad_abs=", worst_grad_abs, " grad_rel=", worst_grad_rel, " cut=", worst_cut)
    flush(stdout)
    n_fail == 0 || exit(1)
end

run_secondary_gate([
        joinpath(@__DIR__, "../secondary/points-stage1.jl"),
        joinpath(@__DIR__, "../secondary/points-stage2.jl"),
    ]; compiled_dir = isempty(ARGS) ? nothing : ARGS[1])
