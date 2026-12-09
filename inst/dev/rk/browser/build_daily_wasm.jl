# Emit portable C++ and ReactiveKernels `cpp_wasm_bindings` JS/C bindings for
# EpiNow2's daily-update carry kernels (`coordinate_layout`,
# `daily_carry_rotation`, and `daily_carry_recentre` in ../generated/daily.jl).
#
# Requires ReactiveKernels >= 0.1.609 (AbstractFFTs rfft/irfft via pocketfft).
#
# Usage:
#   julia --startup-file=no --project=ENV build_daily_wasm.jl OUT_DIR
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

write(joinpath(out_dir, "unit.cpp"), join((e.source for e in entries), "\n"))
for e in entries
    write(joinpath(out_dir, "$(e.name).cpp"), e.source)
end
wasm = cpp_wasm_bindings(entries)
write(joinpath(out_dir, "bindings.c"), wasm.c)
write(joinpath(out_dir, "bindings.mjs"), wasm.js)
println("Emitted daily carry C++/Wasm sources to ", out_dir)
