# Emit portable C++ and R bindings/registration for the daily update's carry
# kernels (inst/dev/rk/generated/daily.jl): coordinate_layout,
# daily_carry_rotation, and daily_carry_recentre.
#
# These entries need no Enzyme gradient, so the R package compiles rk_daily.cpp
# directly with its C++17 compiler (ReactiveKernels docs/src/cpp-bindings.md).
# Requires ReactiveKernels >= 0.1.609 (AbstractFFTs rfft/irfft via pocketfft).
#
# Usage:
#   julia --startup-file=no --project=ENV emit_daily.jl OUT_DIR
using ReactiveKernels, ReactiveKernelsPPL, AbstractFFTs

include(joinpath(@__DIR__, "../generated/primary.jl"))
include(joinpath(@__DIR__, "../generated/daily.jl"))

out_dir = abspath(ARGS[1])
mkpath(out_dir)

entries = [
    cpp_entry(coordinate_layout;
        want = :lengths,
        name = :epinow2_coordinate_layout),
    cpp_entry(daily_carry_rotation;
        want = (:carried, :log_new),
        name = :epinow2_daily_carry_rotation,
        types = (
            unconstrained = Vector{Float64},
            new_normals = Vector{Float64},
        )),
    cpp_entry(daily_carry_recentre;
        want = :recentred,
        name = :epinow2_daily_carry_recentre,
        types = (
            carried = Vector{Float64},
            src_R = Vector{Float64},
            dst_R = Vector{Float64},
        )),
]

write(joinpath(out_dir, "rk_daily.cpp"), join((e.source for e in entries), "\n"))
write(joinpath(out_dir, "rk_daily.h"), join(cpp_header.(entries), "\n"))
write(joinpath(out_dir, "rk_daily_bindings.c"), cpp_r_bindings(entries))
write(joinpath(out_dir, "rk_daily_exports.cpp"),
    cpp_r_registration(entries; package = "EpiNow2", rcpp = true))

println("ReactiveKernels ", pkgversion(ReactiveKernels),
    " ReactiveKernelsPPL ", pkgversion(ReactiveKernelsPPL))
for e in entries
    println("  ", e.name, ": ", length(e.source), " bytes")
end
