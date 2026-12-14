# Export one shared translation unit from the BRM declarations: the
# infections and the secondary program. Name one to export it alone.
# Usage: julia --project=ENV emit_cpp.jl OUT POINTS.jl [PROGRAM ...]
using ReactiveKernels, ReactiveKernelsPPL, BayesianRegressionModels

include(joinpath(@__DIR__, "../../generated/brm_models.jl"))
include(joinpath(@__DIR__, "../rkppl/emit_cpp.jl"))

# One declaration, so one program, serves every infections data set: the
# group only binds it.
function brm_programs(infections, secondary)
    group = first(infections)
    secondary_group = first(secondary)
    [(; name = :epinow2, group = group.name,
        paths = (:R, :infections, :reports, :obs_reports, :R_adj, :gen_R, :r),
        builder = epinow2_infections_model(),
        data = epinow2_infections_brm_data(group.data)),
     (; name = :epinow2_secondary, group = secondary_group.name,
        paths = :secondary, builder = epinow2_secondary_model(),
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
