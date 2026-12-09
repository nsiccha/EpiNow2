# The coordinate names ReactiveKernelsPPL gives `epinow2`
# (../generated/primary.jl) at each case's data, in the model's layout order,
# for test_prepare_data.mjs to compare with prepare_data.mjs's
# `meta.coordinates`. CASES.jl is prepare_coordinates.R's output. The output
# records the SHA-256 of the files the names depend on, and the test refuses
# it once one of them changes.
#
# Usage: julia --project=ENV coordinate_names.jl CASES.jl OUTPUT.json
# ENV is the environment ../evidence/rkppl/setup.sh resolves.
using ReactiveKernels, ReactiveKernelsPPL, JSON, SHA

include(joinpath(@__DIR__, "..", "generated", "primary.jl"))
include(abspath(ARGS[1]))

const SOURCES = ("inst/dev/rk/generated/primary.jl",
    "inst/dev/rk/browser/prepare_coordinates.R")
repository_file(path) = joinpath(@__DIR__, "..", "..", "..", "..", path)
file_sha256(path) = bytes2hex(open(sha256, repository_file(path)))

coordinates = map(COORDINATE_CASES) do case
    built = build_kernel(epinow2(; case.data...))
    String.(coordinate_names(built.layout))
end
for (case, n) in zip(COORDINATE_CASES, coordinates)
    println(case.name, ": ", length(n), " coordinates")
end
result = (;
    description = "The coordinate names ReactiveKernelsPPL gives " *
        "primary.jl's epinow2 at the data of prepare_coordinates.R's cases, " *
        "in the model's layout order (coordinate_names.jl).",
    sources = NamedTuple{Symbol.(SOURCES)}(map(file_sha256, SOURCES)),
    reactivekernels = string(pkgversion(ReactiveKernels)),
    reactivekernelsppl = string(pkgversion(ReactiveKernelsPPL)),
    reactivekernels_commit = readchomp(
        `git -C $(pkgdir(ReactiveKernels)) rev-parse HEAD`),
    cases = NamedTuple{Tuple(Symbol(c.name) for c in COORDINATE_CASES)}(
        Tuple(coordinates)))
open(io -> JSON.print(io, result, 1), ARGS[2], "w")
println("wrote ", ARGS[2])
