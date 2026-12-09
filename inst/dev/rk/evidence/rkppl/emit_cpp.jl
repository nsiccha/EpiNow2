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
# In a session with primary.jl loaded:
#   emit_cpp(model, [data, other_data, ...], dir; labels)
# or, with the reference points (no GROUP: every reference group):
#   julia --project=ENV emit_cpp.jl POINTS.jl MODEL DIR [GROUP...]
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

# The sampler density takes `epinow2_lp_gradient` beside it; the data entry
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

function emit_cpp(model, datasets, dir; labels = string.(eachindex(datasets)))
    mkpath(dir)
    builds = map(datasets) do data
        binding = model(; data...)
        (binding, build_kernel(binding))
    end
    entries = ReactiveKernels.CppEntry[]
    variants = IOBuffer()
    for (name, want) in pairs(EPINOW2_ENTRIES)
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
    write_entries(dir, entries)
    # The same entries with the sampler density's value only: plain C++ that
    # any C++17 compiler builds without the Enzyme plugin.
    binding, built = first(builds)
    write_entries(joinpath(dir, "value"),
        [e.name === :epinow2_lp ? cpp_entry(built, binding; want = :sampler,
            name = :epinow2_lp) : e for e in entries])
    write(joinpath(dir, "variants.txt"), take!(variants))
    write(joinpath(dir, "coordinates.txt"),
        join(string.(coordinate_names(first(builds)[2].layout)), "\n") * "\n")
    return dir
end

if abspath(PROGRAM_FILE) == @__FILE__
    include(joinpath(@__DIR__, "../../generated/primary.jl"))
    include(abspath(ARGS[1]))
    model = getfield(Main, Symbol(ARGS[2]))
    groups = Dict(g.name => g for g in REFERENCE_GROUPS)
    labels = length(ARGS) > 3 ? ARGS[4:end] : [g.name for g in REFERENCE_GROUPS]
    println("ReactiveKernels ", pkgversion(ReactiveKernels),
        ", ReactiveKernelsPPL ", pkgversion(ReactiveKernelsPPL), "; ",
        ARGS[2], " bound to ", length(labels), " groups, the first ",
        first(labels))
    emit_cpp(model, [groups[name].data for name in labels], ARGS[3]; labels)
end
