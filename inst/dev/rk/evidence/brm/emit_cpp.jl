# Export one shared translation unit from the BRM declarations. Select
# individual classes for diagnostics, or omit the names to require them all.
# Usage: julia --project=ENV emit_cpp.jl OUT POINTS.jl [CLASS ...]
using ReactiveKernels, ReactiveKernelsPPL, BayesianRegressionModels

include(joinpath(@__DIR__, "../../generated/brm_models.jl"))
include(joinpath(@__DIR__, "../rkppl/emit_cpp.jl"))

function brm_programs(infections, secondary)
    programs = NamedTuple[]
    seen = Set{Symbol}()
    for group in infections
        cfg = epinow2_infections_config(group.data)
        name = cfg.mode === :renewal ? Symbol("epi_", cfg.gp) :
            Symbol("epi_", cfg.mode, "_", cfg.gp)
        name in seen && continue
        push!(seen, name)
        paths = cfg.mode === :backcalc ?
            (:gen_R, :infections, :reports, :obs_reports, :r) :
            (:R, :infections, :reports, :obs_reports, :R_adj, :r)
        push!(programs, (; name, group = group.name, paths,
            builder = epinow2_infections_model(; cfg...),
            data = epinow2_infections_brm_data(group.data)))
    end
    group = first(secondary)
    push!(programs, (; name = :epinow2_secondary, group = group.name,
        paths = :secondary, builder = epinow2_secondary_model(),
        data = epinow2_secondary_brm_data(group.data)))
    programs
end

function emit_brm_cpp(dir, programs, classes = getproperty.(programs, :name))
    isempty(classes) && error("Select at least one model class")
    allunique(classes) || error("Repeated model class")
    by_name = Dict(p.name => p for p in programs)
    selected = [by_name[name] for name in classes]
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
    classes = length(ARGS) == 2 ? getproperty.(programs, :name) :
        Symbol.(ARGS[3:end])
    emit_brm_cpp(ARGS[1], programs, classes)
end
