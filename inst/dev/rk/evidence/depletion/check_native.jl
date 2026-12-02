# Check the authored model's infections at every depletion reference point.
# The input is emitted by observation-params/julia_inputs.py with
# oracle_infections. Relative errors must remain small even below 1e-12.
using ReactiveKernels, Test
include("../../generated/primary.jl")
# kernel_layout: earlier data's gp_squared_exponential as gp_type and nu.
include("../delays/check_native.jl")
include(abspath(only(ARGS)))

fixture = primary_rt_delay_fixture()
query = prepare(primary_rt_delay; have = Tuple(keys(fixture)),
    want = :infections)
worst = 0.0
@testset "Depletion retains small infections" begin
    for (group, point, inputs, expected) in points
        full = merge(fixture, kernel_layout(inputs))
        args = Tuple(full[k] for k in keys(fixture))
        before = deepcopy(args)
        actual = query(args...)
        oracle = expected.oracle_infections
        @test args == before
        @test length(actual) == length(oracle)
        @test all(>(0), actual)
        relative = maximum(abs.(actual ./ oracle .- 1))
        global worst = max(worst, relative)
        @test relative < 1e-10
    end
    # Independent geometric limit: the depletion correction is too small to
    # change a double when the infections/population ratio is about 1e-18.
    full = merge(fixture, (; q = [0.0, log(1e-12)], gp_on = false,
        bp_n = Int64(0), use_pop = Int64(2), pop = 1e6,
        seeding_time = Int64(1), n_time = Int64(20), n_centre = Int64(20),
        breakpoints = ones(Int64, 20), delay_np_pmf = [0.0, 1.0],
        delay_np_pmf_groups = Int64[1, 3], delay_types_groups = Int64[1, 2],
        delay_types_id = Int64[1], delay_types_p = Int64[0],
        delay_id_reporting = Int64(0)))
    actual = query(Tuple(full[k] for k in keys(fixture))...)
    @test maximum(abs.(actual ./ 1e-12 .- 1)) < 1e-14
end
println("Maximum relative infection error: ", worst)
