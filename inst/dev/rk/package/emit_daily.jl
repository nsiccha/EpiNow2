# Emit portable C++ and R bindings/registration for the daily update's carry
# kernels (inst/dev/rk/generated/daily.jl): coordinate_layout,
# daily_carry_rotation, and daily_carry_recentre.
#
# These entries need no Enzyme gradient, so the R package compiles rk_daily.cpp
# directly with its C++17 compiler (ReactiveKernels docs/src/cpp-bindings.md).
#
# Usage:
#   julia --startup-file=no --project=ENV emit_daily.jl OUT_DIR
include("daily_entries.jl")

out_dir = abspath(ARGS[1])
mkpath(out_dir)

entries = daily_entries()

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
