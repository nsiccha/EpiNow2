# The C++ entries of the daily update's carry kernels
# (inst/dev/rk/generated/daily.jl), for the R package (emit_daily.jl) and the
# browser (browser/build_daily_wasm.jl). They need no gradient, so no Enzyme.
# Requires ReactiveKernels >= 0.1.609 (AbstractFFTs rfft/irfft via pocketfft).
using ReactiveKernels, ReactiveKernelsPPL, AbstractFFTs

include(joinpath(@__DIR__, "../generated/daily.jl"))

daily_entries() = [
    cpp_entry(coordinate_layout;
        want = :lengths,
        name = :epinow2_coordinate_layout),
    cpp_entry(daily_carry_rotation;
        want = (:carried, :log_new),
        name = :epinow2_daily_carry_rotation,
        types = (
            unconstrained = Vector{Float64},
            new_normals = Vector{Float64},
            src_layout = Vector{Int64},
            dst_layout = Vector{Int64},
        )),
    cpp_entry(daily_carry_recentre;
        want = (:recentred, :log_jacobian),
        name = :epinow2_daily_carry_recentre,
        types = (
            carried = Vector{Float64},
            src_R = Vector{Float64},
            dst_R = Vector{Float64},
            dst_layout = Vector{Int64},
        )),
]
