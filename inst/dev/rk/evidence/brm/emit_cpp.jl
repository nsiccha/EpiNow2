# Export one shared translation unit from the BRM declarations: the
# infections, the secondary and the truncation program. Name one to export it
# alone.
# Usage: julia --project=ENV emit_cpp.jl OUT POINTS.jl [PROGRAM ...]
using ReactiveKernels, ReactiveKernelsPPL, BayesianRegressionModels

include(joinpath(@__DIR__, "../../generated/brm_models.jl"))
include(joinpath(@__DIR__, "../rkppl/emit_cpp.jl"))

@kernel epinow2_no_past() = begin
    empty_past = zeros(0)
    return empty_past
end

@kernel epinow2_no_accumulation() = begin
    no_accumulation = zeros(Int64, 0)
    return no_accumulation
end

# In order: a kernel reads what those before it return.
const INPUT_KERNELS = (;
    epinow2 = [epinow2_delay_inputs, epinow2_prior_inputs,
        epinow2_path_inputs],
    epinow2_secondary = [epinow2_delay_inputs, epinow2_prior_inputs,
        epinow2_no_past],
    epinow2_truncation = [epinow2_snapshot_inputs, epinow2_delay_inputs,
        epinow2_prior_inputs, epinow2_no_accumulation],
)

# The entry that derives, from upstream's fields, every field of the
# declaration's data that upstream's data does not hold already: `raw` is the
# declaration's data, `upstream` the group's fields. `extra` names results for
# the daily carry (generated/daily.jl) alone. BRM's own data entry derives what
# the program needs beyond the declaration's data.
function input_entry(name, kernels, raw, upstream; extra = ())
    want = (Tuple(k for k in keys(raw) if !haskey(upstream, k))..., extra...)
    kernel = foldl(compose, kernels)
    made = Set(port.name for k in kernels for port in outputs(k))
    missing_names = setdiff(want, made)
    isempty(missing_names) ||
        error("nothing derives the inputs ", join(missing_names, ", "))
    have = Tuple(unique(port.name for k in kernels for port in inputs(k)
        if !(port.name in made)))
    cpp_entry(kernel; name, have, want, types = EPINOW2_INPUT_TYPES[have])
end

# One declaration, so one program, serves every data set of a model: the
# group only binds it.
function brm_programs(infections, secondary, truncation)
    group = first(infections)
    secondary_group = first(secondary)
    truncation_group = first(truncation)
    [(; name = :epinow2, group = group.name,
        paths = (:R, :infections, :reports, :obs_reports, :R_adj, :gen_R, :r),
        builder = epinow2_infections_model(), upstream = group.data,
        extra = (:gp_dim,),
        data = epinow2_infections_brm_data(group.data)),
     (; name = :epinow2_secondary, group = secondary_group.name,
        paths = :secondary, builder = epinow2_secondary_model(),
        upstream = secondary_group.data, extra = (),
        data = epinow2_secondary_brm_data(secondary_group.data)),
     (; name = :epinow2_truncation, group = truncation_group.name,
        paths = (:truncation_cmf, :trunc_obs, :recon_obs, :pointwise),
        builder = epinow2_truncation_model(),
        upstream = truncation_group.data, extra = (),
        data = epinow2_truncation_brm_data(truncation_group.data))]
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
        raw = entry_data(rk; derived = false)
        name = Symbol(p.name, :_inputs)
        println("Emitting ", name)
        push!(entries, Base.invokelatest(input_entry, name,
            INPUT_KERNELS[p.name], raw, p.upstream; extra = p.extra))
        outputs = ((:lp, :sampler), (:data, :data), (:paths, p.paths))
        for (suffix, want) in outputs
            name = Symbol(p.name, "_", suffix)
            println("Emitting ", name)
            flush(stdout)
            push!(entries,
                cpp_entry(rk; name, want, gradient = entry_gradient(want)))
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
    include(joinpath(@__DIR__, "../truncation/points.jl"))
    programs = brm_programs(REFERENCE_GROUPS, SECONDARY_GROUPS,
        TRUNCATION_GROUPS)
    names = length(ARGS) == 2 ? getproperty.(programs, :name) :
        Symbol.(ARGS[3:end])
    emit_brm_cpp(ARGS[1], programs, names)
end
