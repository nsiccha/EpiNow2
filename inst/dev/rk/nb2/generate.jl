using ReactiveKernels
using Test
include(joinpath(@__DIR__, "../generated/primary_fixed_rt.jl"))

length(ARGS) in (1, 2) ||
    error("usage: generate.jl OUTPUT_DIRECTORY [--native-only]")
out = abspath(ARGS[1])
test_inputs = [primary_fixed_rt_fixture()]
isfile(joinpath(out, "inputs.jl")) && include(joinpath(out, "inputs.jl"))
query = prepare(primary_fixed_rt)
open(joinpath(out, "native-values.txt"), "w") do file
    for input in test_inputs
        before = deepcopy(input)
        println(file, query(values(input)...))
        @test input == before
    end
end
"--native-only" in ARGS && exit()
write(joinpath(out, "primal.cpp"), cpp_source(primary_fixed_rt;
    have = Tuple(keys(test_inputs[1])), want = :log_density,
    name = :epinow2_nb2, runtime = :portable))
println("Emitted shared Poisson/NB2 density from owned laws")
