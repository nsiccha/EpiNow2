# Portable C++ of the @rkppl model (ReactiveKernels docs/src/cpp-rkppl.md):
# the sampler density, the data entry and the trajectories, from one binding.
# One source serves every data set of the program, so any reference group's
# data will do; `emit_cpp` checks that another binding emits the same source.
#
# In a session with primary.jl loaded:
#   emit_cpp(epinow2, data, other_data, dir)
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

function emit_cpp(model, data, other_data, dir)
    mkpath(dir)
    # `cpp_source` takes the bound plan a binding lowers to (rkppl-use §1).
    plan = bind_data(model(; data...))
    built = build_kernel(plan)
    other = bind_data(model(; other_data...))
    other_built = build_kernel(other)
    sources = String[]
    headers = String[]
    for (name, want) in pairs(EPINOW2_ENTRIES)
        source = cpp_source(built, plan; want, name, runtime = :portable)
        source == cpp_source(other_built, other; want, name,
            runtime = :portable) ||
            error("entry $name differs between two bindings of the program")
        push!(sources, source)
        push!(headers, cpp_header(built, plan; want, name, runtime = :portable))
    end
    write(joinpath(dir, "epinow2.cpp"), join(sources, "\n"))
    write(joinpath(dir, "epinow2.h"), join(headers, "\n"))
    write(joinpath(dir, "coordinates.txt"),
        join(string.(coordinate_names(built.layout)), "\n") * "\n")
    return dir
end
