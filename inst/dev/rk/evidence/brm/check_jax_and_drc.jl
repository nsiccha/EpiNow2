using BayesianRegressionModels
using EpiRenewal
using Distributions
using ReactiveKernels, ReactiveKernelsPPL
using Enzyme, ADTypes, LogDensityProblems
using JSON

include(joinpath(@__DIR__, "../../generated/brm_models.jl"))
include(joinpath(@__DIR__, "../../generated/primary.jl"))
include(joinpath(@__DIR__, "../secondary/points-stage2.jl"))

const AD = AutoEnzyme(; mode = Enzyme.Reverse)
const _KB_JAX_PY = joinpath(homedir(), ".local", "bin", "kb-jax-python")
const JAX_PY = get(ENV, "JAX_PYTHON", isfile(_KB_JAX_PY) ? _KB_JAX_PY : "python3")

py_float(v::Real) = isnan(v) ? "float('nan')" : isinf(v) ? (v > 0 ? "float('inf')" : "float('-inf')") : repr(Float64(v))

function py_literal(v)
    if v isa Bool
        return v ? "True" : "False"
    elseif v isa Integer
        return string(Int(v))
    elseif v isa AbstractFloat
        return py_float(v)
    elseif v isa AbstractString || v isa Symbol
        return repr(string(v))
    elseif v isa Tuple
        inner = join([py_literal(x) for x in v], ", ")
        return "(" * inner * (length(v) == 1 ? "," : "") * ")"
    elseif v isa AbstractVector{<:AbstractVector}
        inner = join([py_literal(x) for x in v], ", ")
        return "[$inner]"
    elseif v isa AbstractArray
        el = eltype(v)
        dt = el <: Bool ? "bool" : el <: Integer ? "np.int64" : el <: AbstractFloat ? "np.float64" : "object"
        vals = if el <: AbstractFloat
            "[" * join([py_float(x) for x in vec(v)], ", ") * "]"
        elseif el <: Bool
            "[" * join([x ? "True" : "False" for x in vec(v)], ", ") * "]"
        elseif el <: Integer
            "[" * join([string(Int(x)) for x in vec(v)], ", ") * "]"
        else
            "[" * join([py_literal(x) for x in vec(v)], ", ") * "]"
        end
        shp = "(" * join(size(v), ", ") * (ndims(v) == 1 ? "," : "") * ")"
        return "np.array($vals, dtype=$dt).reshape($shp, order='F')"
    else
        error("unsupported Python literal type: $(typeof(v))")
    end
end

function jax_raw_dict(rk)
    bd = rk_bound_data(rk)
    out = Dict{String,Any}()
    for (k, v) in pairs(bd)
        out[string(k)] = v
    end
    out
end

function verify_jax_parity(label::String, rk, u::Vector{Float64};
                           check_vmap::Bool = true, check_enzyme::Bool = true,
                           reuse_js::Union{Nothing,String} = nothing)
    plan = rk_bound_plan(rk)
    # 1. Fast native primal value (no Enzyme compile wait!)
    q_val = prepare_query(rk.model, plan, :sampler)
    val_nat = q_val(u)
    println("  [native primal] ", label, " val=", round(val_nat; sigdigits=10))
    flush(stdout)

    # 2. Emit (or reuse!) JAX module and run in kb-jax-python (value + grad + FD check + vmap)
    js = reuse_js === nothing ? string(jax_source(rk.model, plan)) : reuse_js
    println(reuse_js === nothing ? "  [jax_source] " : "  [jax_source REUSED] ",
        label, " ", length(js), " bytes")
    flush(stdout)
    dir = mktempdir()
    write(joinpath(dir, "model_mod.py"), js)
    raw = jax_raw_dict(rk)
    py_lines = String[
        "import sys, json, numpy as np, jax, jax.numpy as jnp",
        "jax.config.update('jax_enable_x64', True)",
        "sys.path.insert(0, $(repr(dir)))",
        "import model_mod as m",
        "raw = {}",
    ]
    for (k, v) in raw
        push!(py_lines, "raw[$(repr(k))] = $(py_literal(v))")
    end
    push!(py_lines,
        "args = [raw[k] for k in m.DATA]",
        "prep = m.prepare_data(*args)",
        "u = jnp.array($(py_literal(u)), dtype=jnp.float64)",
        "f = jax.jit(lambda x: m.log_density(x, **prep))",
        "g = jax.jit(jax.grad(lambda x: m.log_density(x, **prep)))",
        "jv = float(f(u))",
        "jg = [float(x) for x in np.asarray(g(u))]",
        "# Central finite-difference check of jax.grad on all coordinates",
        "eps = 1e-6",
        "u_np = np.asarray(u, dtype=np.float64)",
        "fd_max = 0.0",
        "for idx in range(len(u_np)):",
        "    up = u_np.copy(); up[idx] += eps",
        "    um = u_np.copy(); um[idx] -= eps",
        "    fd = (float(f(jnp.array(up))) - float(f(jnp.array(um)))) / (2.0 * eps)",
        "    fd_max = max(fd_max, abs(fd - jg[idx]) / (1.0 + abs(fd)))",
        "vmap_ok = True",
    )
    if check_vmap
        push!(py_lines,
            "U = jnp.stack([u, u + 0.01, u - 0.01, u + 0.02])",
            "vm_v = np.asarray(jax.jit(jax.vmap(lambda x: m.log_density(x, **prep)))(U))",
            "vm_g = np.asarray(jax.jit(jax.vmap(jax.grad(lambda x: m.log_density(x, **prep))))(U))",
            "vmap_ok = bool(np.all(np.isfinite(vm_v)) and np.all(np.isfinite(vm_g)) and abs(vm_v[0] - jv) <= 1e-12)",
        )
    end
    push!(py_lines,
        "print(json.dumps({'dim': int(m.dimension(prep)), 'val': jv, 'grad': jg, 'fd_rel': fd_max, 'vmap_ok': vmap_ok}))",
    )
    driver = joinpath(dir, "run.py")
    write(driver, join(py_lines, "\n") * "\n")
    res = JSON.parse(readchomp(`$JAX_PY $driver`))
    val_rel = abs(res["val"] - val_nat) / max(1.0, abs(val_nat))
    jg = Float64.(res["grad"])
    fd_rel = Float64(res["fd_rel"])
    grad_abs = NaN
    grad_rel = NaN
    if check_enzyme
        sampler = prepare_sampler(rk.model, plan, u; backend = AD)
        grad_nat = zeros(length(u))
        _, _ = sampler_value_and_gradient!(sampler, grad_nat, u)
        grad_abs = maximum(abs.(jg .- grad_nat); init = 0.0)
        grad_rel = maximum(abs(a - b) / (1 + abs(b)) for (a, b) in zip(jg, grad_nat); init = 0.0)
    end
    grad_ok = check_enzyme ? (grad_rel <= 1e-10) : (fd_rel <= 1e-5 && all(isfinite, jg))
    ok = (res["dim"] == length(u)) && (val_rel <= 1e-12) && grad_ok && Bool(res["vmap_ok"])
    println(ok ? "PASS" : "FAIL", " [JAX] ", label,
        " dim=", res["dim"], " bytes=", length(js),
        " val_rel=", round(val_rel; sigdigits=3),
        " fd_rel=", round(fd_rel; sigdigits=3),
        check_enzyme ? " enz_grad_rel=$(round(grad_rel; sigdigits=3))" : "",
        " vmap=", res["vmap_ok"])
    flush(stdout)
    ok || error("JAX parity failed for $label")
    (; dim = res["dim"], bytes = length(js), js, val_rel, fd_rel, grad_abs, grad_rel, vmap_ok = Bool(res["vmap_ok"]))
end

function drc_fixture(n_time::Int = 28)
    n_centre = n_time - 7
    case_times = collect(7:7:n_centre)
    cases = Int64[18 + 3 * i for i in eachindex(case_times)]
    acc = ones(Int64, n_centre)
    for t in case_times
        acc[t] = 0
    end
    (;
        cases = cases,
        case_times = case_times,
        delay_np_pmf = Float64[],
        delay_np_pmf_groups = Int64[1],
        delay_np_est_groups = Int64[1],
        delay_np_est_pos = Int64[],
        delay_np_est_alpha = Float64[],
        delay_types_groups = Int64[1, 2, 3],
        delay_types_id = Int64[1, 2],
        delay_types_p = Int64[1, 1],
        delay_max = Int64[21, 14],
        delay_dist = Int64[2, 1],
        delay_params_groups = Int64[1, 3, 5],
        delay_params_lower = Float64[0.0, 0.0, -Inf, 0.0],
        delay_params_mean = Float64[log(8.5), log(0.65), 1.4, 0.45],
        delay_params_sd = Float64[0.15, 0.18, 0.12, 0.08],
        delay_weight = Int64[1, 1],
        delay_shift = Int64[-6, 0],
        delay_prior_log = Int64[1, 0],
        delay_prior_corr = Float64[-0.65, 0.0],
        delay_id_generation_time = 1,
        delay_id_reporting = 2,
        delay_id_truncation = 0,
        breakpoints = Int64[t <= 10 ? 1 : (t <= 20 ? 2 : 3) for t in 1:n_time],
        day_of_week = Int64[mod1(t, 7) for t in 1:n_time],
        accumulate = acc,
        prior_dist = Int64[2, 0, 2],
        params_lower = Float64[0.0, 0.0, 0.0],
        params_upper = Float64[Inf, 60.0, Inf],
        prior_dist_params = Float64[0.0, 0.2, log(14.0), 0.5, 0.0, 0.25],
        shifted_cases = Float64[],
        delay_params_sample = Float64[],
        n_time = n_time,
        seeding_time = 7,
        initial_window = 7,
        growth_max_steps = 100,
        bp_n = 2,
        n_centre = n_centre,
        gp_M = 8,
        gp_fixed_from = 0,
        observation_family = 1,
        week_effect = 7,
        use_pop = 0,
        future_time = 0,
        estimate_r = 1,
        backcalc_prior = 0,
        rt_half_window = 0,
        growth_method = 0,
        gp_type = 2,
        param_id_alpha = 1,
        param_id_rho = 2,
        param_id_dispersion = 3,
        param_id_fraction = 0,
        param_id_pop = 0,
        rt_prior_dist = 0,
        initial_sd = 2.0,
        growth_tolerance = 0.001,
        obs_weight = 1.0,
        bp_prior_sd = 0.1,
        gp_L = 1.5,
        rt_meanlog = log(1.2),
        rt_sdlog = 0.35,
        rt_prior_lower = 0.0,
        rt_prior_upper = Inf,
        nu = 1.5,
        w0 = 1.0,
        alpha_value = 0.0,
        rho_value = 0.0,
        reporting_overdispersion = 1.0,
        fraction_observed = 1.0,
        pop = 0.0,
        pop_floor = 1.0,
        gp_on = true,
        gp_future_fixed = false,
        gp_stationary = false,
        obs_scale = false,
        any_accumulate = true,
        initial_as_scale = true,
    )
end

part = length(ARGS) >= 1 ? ARGS[1] : "part1"
do_enzyme = get(ENV, "CHECK_ENZYME", "0") == "1"

if part == "part1_inf" || part == "part1" || part == "jax_all" || part == "all"
    println("=== 1. Data-free BRMBuilder introspection ===")
    m_inf_default = epinow2_infections_model()
    m_sec_default = epinow2_secondary_model()
    println("  infections columns: ", length(brm_columns(m_inf_default)), ", source chars=", length(sprint(show, m_inf_default)))
    println("  secondary  columns: ", length(brm_columns(m_sec_default)), ", source chars=", length(sprint(show, m_sec_default)))
    @assert length(brm_columns(m_inf_default)) > 10
    @assert length(brm_columns(m_sec_default)) > 10
    println("PASS [INTROSPECT] data-free builders + show + brm_columns")
    flush(stdout)

    println("\n=== 3. DRC infections (domain=(-20, 120), Form-2 BVN, rw, DoW, accumulate) -> JAX + IS carry ===")
    d_drc = drc_fixture(28)
    m_drc_dom = epinow2_infections_model(; gp = :matern32, mode = :renewal, domain = true,
        obs_family = :negbin, prior_dispatch = :split, rt_family = :lognormal)
    bd_T = epinow2_infections_brm_data(d_drc; domain = (-20.0, 120.0))
    rk_T = RKBRMI(m_drc_dom(bd_T))
    u_T = [0.05 * ((i % 5) - 2) for i in 1:rk_T.model.layout.total]
    r_T = verify_jax_parity("epinow2_infections (DRC domain=(-20,120) T=28)", rk_T, u_T;
        check_vmap = true, check_enzyme = do_enzyme)

    bd_T1 = epinow2_infections_brm_data(drc_fixture(29); domain = (-20.0, 120.0))
    rk_T1 = reprocess(rk_T, bd_T1; freeze_constants = false)
    @assert coordinate_names(rk_T1.model.layout) == coordinate_names(rk_T.model.layout)
    println("PASS [IS-CARRY] T=28 -> T=29 same domain preserves exact coordinate layout (dim=", rk_T1.model.layout.total, ")")
    verify_jax_parity("epinow2_infections (DRC domain=(-20,120) T=29 carry, SAME JAX module)", rk_T1, u_T;
        check_vmap = false, check_enzyme = do_enzyme, reuse_js = r_T.js)
end

if part == "part1_sec" || part == "part1" || part == "jax_all" || part == "all"
    println("\n=== 4. estimate_secondary (obs_family=:negbin, prior_dispatch=:split) -> JAX + cpp_entry ===")
    g_sec = first(g for g in SECONDARY_GROUPS if g.name == "everything")
    bd_sec = epinow2_secondary_brm_data(g_sec.data)
    m_sec_jax = epinow2_secondary_model(; obs_family = :negbin, prior_dispatch = :split)
    rk_sec = RKBRMI(m_sec_jax(bd_sec))
    u_sec = [0.05 * ((i % 5) - 2) for i in 1:rk_sec.model.layout.total]
    verify_jax_parity("epinow2_secondary (everything, split/negbin)", rk_sec, u_sec;
        check_vmap = true, check_enzyme = do_enzyme)

    cpp_sec = cpp_entry(rk_sec.model, rk_bound_plan(rk_sec); name = "epinow2_sec_brm", gradient = :unconstrained)
    cpp_len = length(cpp_sec.source)
    println("PASS [CPP-SEC] epinow2_secondary cpp_entry emitted (", cpp_len, " bytes)")
    flush(stdout)
end

if part == "part2_cpp" || part == "part2" || part == "all"
    println("\n=== 4b. estimate_secondary (obs_family=:negbin, prior_dispatch=:split) -> cpp_entry ===")
    g_sec = first(g for g in SECONDARY_GROUPS if g.name == "everything")
    bd_sec = epinow2_secondary_brm_data(g_sec.data)
    m_sec_cpp = epinow2_secondary_model(; obs_family = :negbin, prior_dispatch = :split)
    rk_sec_cpp = RKBRMI(m_sec_cpp(bd_sec))
    cpp_sec = cpp_entry(rk_sec_cpp.model, rk_bound_plan(rk_sec_cpp); name = "epinow2_sec_brm", gradient = :unconstrained)
    println("PASS [CPP-SEC] epinow2_secondary cpp_entry emitted (", length(cpp_sec.source), " bytes)")
    flush(stdout)
end

if part == "part2_bvn" || part == "part2" || part == "all"
    println("\n=== 2. DRC Form-2 BVN + shifted-gamma parity vs primary.jl ===")
    d_drc = drc_fixture(28)
    bd_drc = epinow2_infections_brm_data(d_drc)
    m_drc_stan = epinow2_infections_model(; gp = :matern32, mode = :renewal, domain = false,
        obs_family = :negbin, prior_dispatch = :split, rt_family = :lognormal)
    rk_drc = RKBRMI(m_drc_stan(bd_drc))
    plan_drc = rk_bound_plan(rk_drc)
    brm_names = coordinate_names(rk_drc.model.layout)

    p_plan = epinow2(; d_drc...)
    p_built = build_kernel(p_plan)
    p_names = coordinate_names(p_built.layout)

    brm_idx = Dict(n => i for (i, n) in enumerate(brm_names))
    p_idx = Dict(n => i for (i, n) in enumerate(p_names))

    q_d1_ad = prepare_query_ad(prepare_ad_pullback, rk_drc.model, plan_drc, (:delta_rt_1,), AD, 1.0, zeros(length(brm_names)))
    s_brm = prepare_sampler(rk_drc.model, plan_drc, zeros(length(brm_names)); backend = AD)
    s_pri = prepare_sampler(p_built, p_plan, zeros(length(p_names)); backend = AD)

    s1 = bd_drc.dp_bvn_s1[1]; s2 = bd_drc.dp_bvn_s2[1]; rho = bd_drc.dp_bvn_rho[1]
    mu1 = bd_drc.dp_bvn_mean[1]; mu2 = bd_drc.dp_bvn_mean[2]
    sq1mr2 = sqrt(1.0 - rho * rho)
    log_J_bvn = -log(s1) - log(s2) - 0.5 * log(1.0 - rho * rho)

    diffs = Float64[]
    grad_errs = Float64[]
    for (k, scale) in enumerate([0.0, 0.08, -0.07])
        u_b = [0.05 * ((i % 5) - 2) + scale * ((i % 3) - 1) for i in 1:length(brm_names)]
        u_b[brm_idx[:R0]] = 0.15 + scale
        u_b[brm_idx[Symbol("bp_sd.1")]] = -2.1 + 0.5 * scale
        u_b[brm_idx[Symbol("params_normal.1")]] = -2.5 + 0.2 * scale
        u_b[brm_idx[Symbol("params_lognormal.1")]] = -0.8 + 0.2 * scale
        u_b[brm_idx[Symbol("params_normal.2")]] = -1.3 + 0.2 * scale
        u_b[brm_idx[Symbol("delay_params_free.1")]] = 1.4 + scale
        u_b[brm_idx[Symbol("delay_params_pos.1")]] = log(0.45) + scale
        u_b[brm_idx[Symbol("delay_params_bvn_z.1")]] = 0.3 + scale
        u_b[brm_idx[Symbol("delay_params_bvn_z.2")]] = -0.4 - scale

        g_d1 = zeros(length(u_b))
        d1, _ = ad_value_and_pullback!(q_d1_ad, g_d1, 1.0, u_b)
        g_b = zeros(length(u_b))
        v_brm, _ = sampler_value_and_gradient!(s_brm, g_b, u_b)

        u_p = zeros(length(p_names))
        u_p[p_idx[Symbol("R_mean.1")]] = u_b[brm_idx[:R0]] - d1
        u_p[p_idx[Symbol("initial_infections.1")]] = u_b[brm_idx[:initial_infections]]
        u_p[p_idx[Symbol("bp_sd.1")]] = u_b[brm_idx[Symbol("bp_sd.1")]]
        bp_sd_v = exp(u_b[brm_idx[Symbol("bp_sd.1")]])
        for j in 1:2
            u_p[p_idx[Symbol("bp_effects.", j)]] = bp_sd_v * u_b[brm_idx[Symbol("rw_bp_raw_bp_week.z.", j)]]
        end
        u_p[p_idx[Symbol("params.params.1")]] = u_b[brm_idx[Symbol("params_normal.1")]]
        u_p[p_idx[Symbol("params.params.2")]] = u_b[brm_idx[Symbol("params_lognormal.1")]]
        u_p[p_idx[Symbol("params.params.3")]] = u_b[brm_idx[Symbol("params_normal.2")]]
        for j in 1:8
            u_p[p_idx[Symbol("eta.", j)]] = u_b[brm_idx[Symbol("gp_noise.beta_raw.", j)]]
        end
        for j in 1:6
            u_p[p_idx[Symbol("day_of_week_simplex.", j)]] = u_b[brm_idx[Symbol("day_of_week_simplex.", j)]]
        end
        z1 = u_b[brm_idx[Symbol("delay_params_bvn_z.1")]]
        z2 = u_b[brm_idx[Symbol("delay_params_bvn_z.2")]]
        u_p[p_idx[Symbol("delays.delay_params.1")]] = mu1 + s1 * z1
        u_p[p_idx[Symbol("delays.delay_params.2")]] = mu2 + s2 * (rho * z1 + sq1mr2 * z2)
        u_p[p_idx[Symbol("delays.delay_params.3")]] = u_b[brm_idx[Symbol("delay_params_free.1")]]
        u_p[p_idx[Symbol("delays.delay_params.4")]] = u_b[brm_idx[Symbol("delay_params_pos.1")]]

        g_p = zeros(length(u_p))
        v_pri, _ = sampler_value_and_gradient!(s_pri, g_p, u_p)
        v_brm_in_pri = v_brm - 2 * u_b[brm_idx[Symbol("bp_sd.1")]] + log_J_bvn
        push!(diffs, v_pri - v_brm_in_pri)

        # Verify ALL 26 coordinates' gradients via exact Jacobian transport:
        # v_brm(u_b) = v_pri(u_p(u_b)) + 2*u_b[bp_sd] - log_J_bvn (+ const)
        g_rmean = g_p[p_idx[Symbol("R_mean.1")]]
        g_expected = -g_rmean .* g_d1
        g_expected[brm_idx[:R0]] += g_rmean
        g_expected[brm_idx[:initial_infections]] += g_p[p_idx[Symbol("initial_infections.1")]]
        g_expected[brm_idx[Symbol("bp_sd.1")]] += g_p[p_idx[Symbol("bp_sd.1")]] + 2.0 +
            sum(g_p[p_idx[Symbol("bp_effects.", j)]] * bp_sd_v * u_b[brm_idx[Symbol("rw_bp_raw_bp_week.z.", j)]] for j in 1:2)
        for j in 1:2
            g_expected[brm_idx[Symbol("rw_bp_raw_bp_week.z.", j)]] += g_p[p_idx[Symbol("bp_effects.", j)]] * bp_sd_v
        end
        g_expected[brm_idx[Symbol("params_normal.1")]] += g_p[p_idx[Symbol("params.params.1")]]
        g_expected[brm_idx[Symbol("params_lognormal.1")]] += g_p[p_idx[Symbol("params.params.2")]]
        g_expected[brm_idx[Symbol("params_normal.2")]] += g_p[p_idx[Symbol("params.params.3")]]
        for j in 1:8
            g_expected[brm_idx[Symbol("gp_noise.beta_raw.", j)]] += g_p[p_idx[Symbol("eta.", j)]]
        end
        for j in 1:6
            g_expected[brm_idx[Symbol("day_of_week_simplex.", j)]] += g_p[p_idx[Symbol("day_of_week_simplex.", j)]]
        end
        gp1 = g_p[p_idx[Symbol("delays.delay_params.1")]]
        gp2 = g_p[p_idx[Symbol("delays.delay_params.2")]]
        g_expected[brm_idx[Symbol("delay_params_bvn_z.1")]] += s1 * gp1 + s2 * rho * gp2
        g_expected[brm_idx[Symbol("delay_params_bvn_z.2")]] += s2 * sq1mr2 * gp2
        g_expected[brm_idx[Symbol("delay_params_free.1")]] += g_p[p_idx[Symbol("delays.delay_params.3")]]
        g_expected[brm_idx[Symbol("delay_params_pos.1")]] += g_p[p_idx[Symbol("delays.delay_params.4")]]
        push!(grad_errs, maximum(abs.(g_b .- g_expected)))
    end
    bvn_spread = maximum(abs.(diffs .- diffs[1]))
    bvn_grad_err = maximum(grad_errs)
    println("  Form-2 BVN + shifted-gamma 3-point spread=", bvn_spread, " all-26-coord max_grad_err=", bvn_grad_err)
    @assert bvn_spread < 1e-11
    @assert bvn_grad_err < 1e-10
    println("PASS [DRC-BVN] exact value + full 26-coord gradient parity vs primary.jl")
    flush(stdout)
end

if part == "part3" || part == "jax_all" || part == "all"
    println("\n=== 5. OutbreakNow 2-zone pooled DRC + double_interval_censored line list -> JAX + vmap ===")
    T = 21
    H = 7
    P = 2
    zones = vcat(fill("zoneA", T), fill("zoneB", T))
    day_grid = vcat(Float64.(1:T), Float64.(1:T))
    # 2 zones with shared shifted-gamma Form-2 BVN SI + shared reporting delay informed by line list
    bd_mz = (;
        zone = zones,
        zone_names = ["zoneA", "zoneB"],
        day = day_grid,
        gp_M = 6,
        gp_dom_lo = -15.0,
        gp_dom_hi = 60.0,
        seeding_time = H,
        n_time = T,
        obs_scale = false,
        fraction = 1.0,
        initial_as_scale = true,
        growth_tolerance = 0.001,
        growth_max_steps = 50,
        seed_mean = Float64[log(15.0), log(25.0)],
        # Form-2 BVN shifted-gamma SI (shift = -6)
        delay_np_pmf = Float64[],
        delay_np_pmf_groups = Int64[1],
        delay_np_est_groups = Int64[1],
        delay_np_est_pos = Int64[],
        delay_np_est_alpha = Float64[],
        delay_types_groups = Int64[1, 2],
        delay_types_id = Int64[1],
        delay_types_p = Int64[1],
        delay_max = Int64[21],
        delay_dist = Int64[2],
        delay_params_groups = Int64[1, 3],
        delay_shift = Int64[-6],
        n_dp = 2, n_dp_free = 0, n_dp_pos = 0, n_dp_flat = 0, n_dp_bvn = 2,
        dp_free_pos = Int64[], dp_pos_pos = Int64[], dp_flat_pos = Int64[], dp_bvn_pos = Int64[1, 2],
        dp_free_mean = Float64[], dp_free_sd = Float64[],
        dp_pos_mean = Float64[], dp_pos_sd = Float64[], dp_flat_lo = Float64[],
        dp_bvn_mean = Float64[log(8.5), log(0.65)],
        dp_bvn_s1 = Float64[0.15], dp_bvn_s2 = Float64[0.18], dp_bvn_rho = Float64[-0.65],
        n_np_est = 0, n_np_values = 0,
        delay_id_generation_time = 1,
        # Line-list reporting delay observations (double_interval_censored)
        report_delay = Int64[1, 2, 3, 4, 5, 6, 7],
        obs_time = Float64[15.0, 15.0, 15.0, 15.0, 15.0, 15.0, 15.0],
        ll_count = Int64[4, 9, 12, 8, 5, 3, 1],
        # Observed zone daily cases
        cases = Int64[12, 14, 13, 15, 16, 15, 17, 18, 19, 20, 21, 20, 22, 23, 24, 23, 25, 26, 27, 26, 28,
                      22, 24, 25, 27, 26, 29, 30, 31, 33, 34, 35, 34, 37, 38, 39, 41, 42, 43, 44, 45, 46],
        obs_weights = ones(Float64, T * P),
    )

    m_mz = @brm begin
        # Shared Form-2 BVN shifted-gamma serial interval
        delay_params_bvn_z[1:n_dp_bvn] .~ Normal.(0.0, 1.0)
        delay_params_free[1:n_dp_free] .~ Normal.(dp_free_mean, dp_free_sd)
        delay_params_pos[1:n_dp_pos] .~ restricted.(Normal.(dp_pos_mean, dp_pos_sd), 0.0, Inf)
        delay_params_flat[1:n_dp_flat] .~ restricted.(Flat.(), dp_flat_lo, Inf)
        delay_np_est_raw[1:n_np_est] .~ Gamma.(delay_np_est_alpha, 1.0)
        delay_params = epinow2_assemble_delay_params(
            delay_params_free, delay_params_pos, delay_params_flat,
            delay_params_bvn_z, dp_free_pos, dp_pos_pos, dp_flat_pos,
            dp_bvn_pos, dp_bvn_mean, dp_bvn_s1, dp_bvn_s2, dp_bvn_rho, n_dp)
        delay_components = epinow2_delay_components(
            delay_params, delay_max, delay_dist, delay_params_groups,
            delay_shift, delay_np_pmf, delay_np_est_groups,
            delay_np_est_pos, delay_np_est_raw, n_np_values)
        generation_pmf = epinow2_generation_pmf(
            delay_components, n_np_values, delay_np_pmf_groups, delay_max,
            delay_types_groups, delay_types_id, delay_types_p,
            delay_id_generation_time)

        # Shared reporting delay jointly estimated from line list + renewal counts
        mu_rep ~ Normal(1.2, 0.5)
        sigma_rep ~ restricted(Normal(0.5, 0.25), 0.05, Inf)
        report_delay ~ weighted(
            double_interval_censored(LogNormal(mu_rep, sigma_rep);
                primary_event = Uniform(0, 1), upper = obs_time, interval = 1),
            fweights(ll_count))
        reporting_pmf = censored_pmf(LogNormal(mu_rep, sigma_rep); D = 15)

        # Hierarchical per-zone Rt: pooled baseline + per-zone HSGP on fixed domain
        log_R ~ 1 + (1 | zone) + hsgp(day; k = gp_M, domain = (gp_dom_lo, gp_dom_hi), cov = :matern32, by = zone)
        effect(log_R, Intercept) ~ Normal(log(1.2), 0.3)
        sd(log_R, zone) ~ restricted(Normal(0.0, 0.2), 0.0, Inf)
        sd(log_R, hsgp(day)) ~ restricted(Normal(0.0, 0.2), 0.0, Inf)
        length_scale(log_R, hsgp(day)) ~ restricted(LogNormal(log(14.0), 0.5), 0.0, Inf)

        # Per-zone seeding + EpiRenewal multi-patch renewal & delay
        log_I0 ~ 0 + offset(seed_mean) + factor(zone_names)
        effect(log_I0, zone_names) ~ Normal(0.0, 0.5)
        R = exp.(log_R)
        R0_zones = per_patch(R, seed_mean)
        past = epinow2_seeded_past_patches(
            log_I0, R0_zones, generation_pmf, seeding_time, obs_scale,
            fraction, initial_as_scale, growth_tolerance, growth_max_steps)
        I = renewal(generation_pmf, R, past)
        expected_cases = delay(reporting_pmf, I, past) .+ 1e-5

        dispersion ~ restricted(Normal(0.0, 0.25), 0.0, Inf)
        phi = 1.0 / (dispersion * dispersion)
        cases .~ weighted.(
            NegativeBinomial2.(expected_cases, phi), weights(obs_weights))
    end

    rk_mz = RKBRMI(m_mz(bd_mz))
    u_mz = [0.05 * ((i % 5) - 2) for i in 1:rk_mz.model.layout.total]
    verify_jax_parity("OutbreakNow 2-zone pooled DRC + line-list shared delay", rk_mz, u_mz;
        check_vmap = true, check_enzyme = do_enzyme)
end

println("\nPART '", part, "' PASSED!")
