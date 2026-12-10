# Emit portable C++ and ReactiveKernels `cpp_wasm_bindings` JS/C bindings for
# EpiNow2's data-preparation kernels (`parametric_delay_pmf` from primary.jl
# plus `truncated_prior_quantiles` and `gp_basis_settings` from prepare_data.jl).
#
# Usage: julia --project=ENV build_prepare_wasm.jl OUT_DIR

using ReactiveKernels
using ReactiveKernelsPPL

include(joinpath(@__DIR__, "../generated/prepare_data.jl"))

out_dir = abspath(ARGS[1])
mkpath(out_dir)

entries = [
    ReactiveKernels.cpp_entry(parametric_delay_pmf;
        want = :pmf,
        name = :parametric_delay_pmf,
        types = (
            delay_params = Vector{Float64},
            delay_max = Vector{Int64},
            delay_dist = Vector{Int64},
            delay_params_groups = Vector{Int64},
        )),
    ReactiveKernels.cpp_entry(shifted_parametric_delay_pmf;
        want = :pmf,
        name = :shifted_parametric_delay_pmf,
        types = (
            delay_params = Vector{Float64},
            delay_max = Vector{Int64},
            delay_dist = Vector{Int64},
            delay_params_groups = Vector{Int64},
            delay_shift = Vector{Int64},
        )),
    ReactiveKernels.cpp_entry(truncated_prior_quantiles;
        want = :quantiles,
        name = :truncated_prior_quantiles,
        types = (
            dist_code = Int64,
            p1 = Float64,
            p2 = Float64,
            upper = Float64,
            probs = Vector{Float64},
        )),
    ReactiveKernels.cpp_entry(gp_basis_settings;
        want = :settings,
        name = :gp_basis_settings),
]

write(joinpath(out_dir, "unit.cpp"), join((e.source for e in entries), "\n"))
for e in entries
    write(joinpath(out_dir, "$(e.name).cpp"), e.source)
end
wasm = ReactiveKernels.cpp_wasm_bindings(entries)
write(joinpath(out_dir, "bindings.c"), wasm.c)
write(joinpath(out_dir, "bindings.mjs"), wasm.js)
println("Emitted prepare_data C++/Wasm sources to ", out_dir)
