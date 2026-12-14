# Emit portable C++ and ReactiveKernels `cpp_wasm_bindings` JS/C bindings for
# EpiNow2's daily-update carry kernels (../package/daily_entries.jl).
#
# Usage:
#   julia --startup-file=no --project=ENV build_daily_wasm.jl OUT_DIR
include(joinpath(@__DIR__, "../package/daily_entries.jl"))

out_dir = abspath(ARGS[1])
mkpath(out_dir)

entries = daily_entries()

write(joinpath(out_dir, "unit.cpp"), join((e.source for e in entries), "\n"))
for e in entries
    write(joinpath(out_dir, "$(e.name).cpp"), e.source)
end
wasm = cpp_wasm_bindings(entries)
write(joinpath(out_dir, "bindings.c"), wasm.c)
write(joinpath(out_dir, "bindings.mjs"), wasm.js)
println("Emitted daily carry C++/Wasm sources to ", out_dir)
