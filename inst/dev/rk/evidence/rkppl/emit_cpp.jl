# Portable C++ of the @rkppl model (ReactiveKernels docs/src/cpp-rkppl.md):
# the sampler density with its static-Enzyme gradient, the data entry and the
# trajectories, each translated once by `cpp_entry` (ReactiveKernelsPPL
# 0.1.364), with ReactiveKernels' R and WebAssembly bindings of them and the
# Rcpp registration of the R bindings in EpiNow2's package. One
# source should serve every data set of the program, so `emit_cpp` emits each
# entry from every binding it is given, writes the first binding's entries, and
# records which bindings emit which source (`variants.txt`): a binding outside
# the first one's class needs another source, which a package shipping one
# source cannot choose.
#
# Several programs share one source: each program's entries are emitted from
# its own bindings and written together.
#
# In a session with primary.jl loaded:
#   emit_cpp(model, [data, other_data, ...], dir; labels, name = :epinow2)
#   emit_cpp([(; name, model, datasets, labels), ...], dir)
# or, with reference points (no GROUP: every group of the points file):
#   julia --project=ENV emit_cpp.jl DIR POINTS.jl MODEL [GROUP...] \
#       [-- POINTS.jl MODEL [GROUP...]]...
using ReactiveKernels, ReactiveKernelsPPL

# Entry name => what it computes: the log density a sampler targets, the
# data-only definitions, and upstream's trajectories.
const EPINOW2_ENTRIES = (
    epinow2_lp = :sampler,
    epinow2_data = :data,
    epinow2_R = :R,
    epinow2_infections = :infections,
    epinow2_reports = :reports,
    epinow2_obs_reports = :obs_reports,
    epinow2_R_adj = :R_adj,
    epinow2_gen_R = :gen_R,
    epinow2_r = :r,
)

# estimate_secondary's density, data entry and upstream's `secondary`.
const SECONDARY_ENTRIES = (
    epinow2_secondary_lp = :sampler,
    epinow2_secondary_data = :data,
    epinow2_secondary = :secondary,
)

# Each program's entries, and its reference points' groups.
const PROGRAM_ENTRIES = (epinow2 = EPINOW2_ENTRIES,
    epinow2_secondary = SECONDARY_ENTRIES)
const PROGRAM_GROUPS = (epinow2 = :REFERENCE_GROUPS,
    epinow2_secondary = :SECONDARY_GROUPS)

# The sampler density takes `<name>_lp_gradient` beside it; the data entry
# and the trajectories are values only.
entry_gradient(want) = want === :sampler ? :unconstrained : ()

function write_entries(dir, entries)
    mkpath(dir)
    write(joinpath(dir, "epinow2.cpp"), join((e.source for e in entries), "\n"))
    write(joinpath(dir, "epinow2.h"), join(cpp_header.(entries), "\n"))
    write(joinpath(dir, "bindings_r.c"), cpp_r_bindings(entries))
    # rstantools already defines R_init_EpiNow2, so the bindings are
    # registered through Rcpp attributes beside the Stan modules.
    write(joinpath(dir, "registration.cpp"),
        cpp_r_registration(entries; package = "EpiNow2", rcpp = true))
    wasm = cpp_wasm_bindings(entries)
    write(joinpath(dir, "bindings_wasm.c"), wasm.c)
    write(joinpath(dir, "bindings.mjs"), wasm.js)
end

# One program's entries from every binding, the first binding's written;
# `value` has its sampler density without the gradient.
function program_entries(model, table, datasets, labels, variants)
    builds = map(datasets) do data
        binding = model(; data...)
        (binding, build_kernel(binding))
    end
    entries = ReactiveKernels.CppEntry[]
    for (name, want) in pairs(table)
        gradient = entry_gradient(want)
        started = time()
        classes = Dict{String, Vector{String}}()
        order = String[]
        for (k, (binding, built)) in enumerate(builds)
            entry = cpp_entry(built, binding; want, name, gradient)
            digest = string(hash(entry.source); base = 16)
            if !haskey(classes, digest)
                push!(order, digest)
                classes[digest] = String[]
            end
            push!(classes[digest], labels[k])
            k == 1 && push!(entries, entry)
        end
        println(rpad(name, 22), " ", length(entries[end].source), " bytes, ",
            length(order), " source(s) over ", length(builds), " bindings, ",
            round(time() - started; digits = 1), " s")
        for digest in order
            println(variants, name, " ", digest, " ", length(classes[digest]),
                ": ", join(classes[digest], " "))
        end
    end
    binding, built = first(builds)
    value = [want === :sampler ? cpp_entry(built, binding; want, name) : e
        for (e, (name, want)) in zip(entries, pairs(table))]
    (; entries, value, coordinates = coordinate_names(built.layout))
end

function emit_cpp(programs::AbstractVector, dir)
    mkpath(dir)
    variants = IOBuffer()
    parts = [program_entries(p.model, PROGRAM_ENTRIES[p.name], p.datasets,
        p.labels, variants) for p in programs]
    write_entries(dir, reduce(vcat, [part.entries for part in parts]))
    # The same entries with the sampler densities' values only: plain C++
    # that any C++17 compiler builds without the Enzyme plugin.
    write_entries(joinpath(dir, "value"),
        reduce(vcat, [part.value for part in parts]))
    write(joinpath(dir, "variants.txt"), take!(variants))
    for (p, part) in zip(programs, parts)
        file = p.name === :epinow2 ? "coordinates.txt" :
            "coordinates-$(p.name).txt"
        write(joinpath(dir, file),
            join(string.(part.coordinates), "\n") * "\n")
    end
    return dir
end

emit_cpp(model, datasets, dir; labels = string.(eachindex(datasets)),
    name = :epinow2) = emit_cpp([(; name, model, datasets, labels)], dir)

if abspath(PROGRAM_FILE) == @__FILE__
    include(joinpath(@__DIR__, "../../generated/primary.jl"))
    dir = ARGS[1]
    specs = [String[]]
    for arg in ARGS[2:end]
        arg == "--" ? push!(specs, String[]) : push!(specs[end], arg)
    end
    programs = map(specs) do spec
        include(abspath(spec[1]))
        name = Symbol(spec[2])
        groups = Dict(g.name => g for g in getfield(Main, PROGRAM_GROUPS[name]))
        labels = length(spec) > 2 ? spec[3:end] :
            [g.name for g in getfield(Main, PROGRAM_GROUPS[name])]
        println("ReactiveKernels ", pkgversion(ReactiveKernels),
            ", ReactiveKernelsPPL ", pkgversion(ReactiveKernelsPPL), "; ",
            name, " bound to ", length(labels), " groups, the first ",
            first(labels))
        (; name, model = getfield(Main, name),
            datasets = [groups[label].data for label in labels], labels)
    end
    emit_cpp(programs, dir)
end
