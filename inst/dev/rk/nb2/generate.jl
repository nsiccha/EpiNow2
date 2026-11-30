using ReactiveKernels
using Test
include(joinpath(@__DIR__, "../generated/primary.jl"))

length(ARGS) in (1, 2) ||
    error("usage: generate.jl OUTPUT_DIRECTORY [--native-only]")
out = abspath(ARGS[1])
include(joinpath(out, "inputs.jl"))
# Configure the shared graph for this fixed-Rt reference. These are data
# settings only; no latent equations or likelihood are copied into the driver.
test_inputs = map(test_inputs) do input
    merge(primary_rt_delay_fixture(), input, (;
        bp_n = Int64(0), breakpoints = ones(Int64, input.n_time),
        n_centre = input.n_time, reporting_pmf = Float64[],
        gp_on = false, gp_M = Int64(1), gp_future_fixed = false,
        gp_fixed_from = Int64(0), gp_stationary = true,
        rho_lower = 0.0, rho_upper = Inf, gp_squared_exponential = false))
end
query = prepare(primary_rt_delay)
open(joinpath(out, "native-values.txt"), "w") do file
    for input in test_inputs
        before = deepcopy(input)
        println(file, query(values(input)...))
        @test input == before
    end
end
"--native-only" in ARGS && exit()
write(joinpath(out, "primal.cpp"), cpp_source(primary_rt_delay;
    have = Tuple(keys(test_inputs[1])), want = :log_density,
    name = :epinow2_nb2, runtime = :portable))
println("Emitted shared Poisson/NB2 density from owned laws")
