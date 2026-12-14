# Export one shared translation unit from the BRM declarations: the
# infections and the secondary program. Name one to export it alone.
# Usage: julia --project=ENV emit_cpp.jl OUT POINTS.jl [PROGRAM ...]
using ReactiveKernels, ReactiveKernelsPPL, BayesianRegressionModels

include(joinpath(@__DIR__, "../../generated/brm_models.jl"))
include(joinpath(@__DIR__, "../rkppl/emit_cpp.jl"))

# What BRM itself adds to the declaration's data when it binds a first fit:
# the length of each parameter block, the settings the GP and the weekly walk
# were fitted with, and `cov_by`'s table of kernels. Their names are BRM's.
@kernel epinow2_shared_fit(n_dp_free, n_dp_pos, n_dp_flat, n_dp_bvn, n_np_est,
    n_params) = begin
    delay_params_free_length = 1 * n_dp_free
    delay_params_pos_length = 1 * n_dp_pos
    delay_params_flat_length = 1 * n_dp_flat
    delay_params_bvn_z_length = 1 * n_dp_bvn
    delay_np_est_raw_length = 1 * n_np_est
    params_length = 1 * n_params
    return delay_params_free_length, delay_params_pos_length,
        delay_params_flat_length, delay_params_bvn_z_length,
        delay_np_est_raw_length, params_length
end

@kernel epinow2_path_fit(n_rt, n_bp_sd, bp_week, gp_step, gp_L, gp_code, gp_k,
    gp_period) = begin
    R0_length = 1 * n_rt
    initial_infections_length = 1 * n_rt
    bp_sd_length = 1 * n_bp_sd
    bp_week_fit = 1 .* bp_week
    gp_step_fit = 1.0 .* gp_step
    gp_noise_boundary_fit = [gp_L]
    gp_noise_kernel_fit = [gp_code]
    gp_noise_modes_fit = [gp_k]
    gp_noise_period_fit = [gp_period]
    return R0_length, initial_infections_length, bp_sd_length, bp_week_fit,
        gp_step_fit, gp_noise_boundary_fit, gp_noise_kernel_fit,
        gp_noise_modes_fit, gp_noise_period_fit
end

# A kernel returning the constant matrix `table` under `name`.
constant_kernel(name, table::Matrix{Float64}) = @eval @kernel $(
    Symbol(name, :_constant))() = begin
    $name = begin
        values = $(Expr(:vect, table...))
        out = zeros($(size(table, 1)), $(size(table, 2)))
        for j in 1:$(size(table, 2)), i in 1:$(size(table, 1))
            out[i, j] = values[(j - 1) * $(size(table, 1)) + i]
        end
        out
    end
    return $name
end

@kernel epinow2_no_past() = begin
    empty_past = zeros(0)
    return empty_past
end

function input_kernels(program, raw)
    shared = [epinow2_delay_inputs, epinow2_prior_inputs, epinow2_shared_fit]
    program === :epinow2_secondary && return [shared; epinow2_no_past]
    [shared; epinow2_path_inputs; epinow2_path_fit;
        constant_kernel(:gp_noise_kernels, raw.gp_noise_kernels)]
end

# The entry that derives, from upstream's fields, every input of the program's
# other entries that upstream's data does not hold already: `raw` is the bound
# plan's own record of those inputs, `upstream` the group's fields. `extra`
# names results for the daily carry (generated/daily.jl) alone.
function input_entry(name, kernels, raw, upstream; extra = ())
    want = (Tuple(k for k in keys(raw) if !haskey(upstream, k))..., extra...)
    kernel = foldl(compose, kernels)
    types = merge(EPINOW2_INPUT_TYPES, (; gp_L = Float64))
    made = Set(port.name for k in kernels for port in outputs(k))
    missing_names = setdiff(want, made)
    isempty(missing_names) ||
        error("nothing derives the inputs ", join(missing_names, ", "))
    have = Tuple(unique(port.name for k in kernels for port in inputs(k)
        if !(port.name in made)))
    cpp_entry(kernel; name, have, want, types = types[have])
end

# One declaration, so one program, serves every infections data set: the
# group only binds it.
function brm_programs(infections, secondary)
    group = first(infections)
    secondary_group = first(secondary)
    [(; name = :epinow2, group = group.name,
        paths = (:R, :infections, :reports, :obs_reports, :R_adj, :gen_R, :r),
        builder = epinow2_infections_model(), upstream = group.data,
        extra = (:gp_dim,),
        data = epinow2_infections_brm_data(group.data)),
     (; name = :epinow2_secondary, group = secondary_group.name,
        paths = :secondary, builder = epinow2_secondary_model(),
        upstream = secondary_group.data, extra = (),
        data = epinow2_secondary_brm_data(secondary_group.data))]
end

function emit_brm_cpp(dir, programs, names = getproperty.(programs, :name))
    isempty(names) && error("Select at least one program")
    allunique(names) || error("Repeated program")
    by_name = Dict(p.name => p for p in programs)
    selected = [by_name[name] for name in names]
    entries = ReactiveKernels.CppEntry[]
    for p in selected
        println("Binding ", p.name, " to ", p.group)
        rk = RKBRMI(p.builder(p.data))
        plan = rk_bound_plan(rk)
        # Preparing the data once keeps this work out of every gradient.
        raw = entry_data(plan; derived = false)
        name = Symbol(p.name, :_inputs)
        println("Emitting ", name)
        push!(entries, Base.invokelatest(input_entry, name,
            input_kernels(p.name, raw), raw, p.upstream; extra = p.extra))
        outputs = ((:lp, :sampler), (:data, :data), (:paths, p.paths))
        for (suffix, want) in outputs
            name = Symbol(p.name, "_", suffix)
            println("Emitting ", name)
            flush(stdout)
            entry = cpp_entry(rk.model, plan; name, want,
                gradient = entry_gradient(want))
            push!(entries, entry)
        end
    end
    write_entries(dir, entries)
    open(joinpath(dir, "programs.tsv"), "w") do io
        for p in selected
            println(io, p.name, '\t', p.group)
        end
    end
    dir
end

if abspath(PROGRAM_FILE) == @__FILE__
    include(abspath(ARGS[2]))
    include(joinpath(@__DIR__, "../secondary/points-stage1.jl"))
    programs = brm_programs(REFERENCE_GROUPS, SECONDARY_GROUPS)
    names = length(ARGS) == 2 ? getproperty.(programs, :name) :
        Symbol.(ARGS[3:end])
    emit_brm_cpp(ARGS[1], programs, names)
end
