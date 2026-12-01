# Native WANT cuts of the shared model against the R oracle, with no C or C++
# compilation.
#
#   julia --project=ENV check_cuts.jl POINTS_JL CUT...
#
# POINTS_JL comes from julia_inputs.py with oracle fields named
# oracle_<CUT> for each CUT (for example R_adj and infections). Inputs a point
# omits take the fixture's values. Each cut must agree with the oracle within
# 1e-10 relative to 1 + |oracle| at every entry, and be NaN exactly where the
# oracle is; the largest difference of each cut is reported.
using ReactiveKernels

function check_cuts(points_file::AbstractString, cuts::Vector{Symbol})
    model = Module(:CurrentModel)
    Base.include(model, normpath(joinpath(@__DIR__, "../../generated/primary.jl")))
    spec = Base.invokelatest(getfield, model, :primary_rt_delay)
    fixture = Base.invokelatest(getfield(model, :primary_rt_delay_fixture))
    query = Base.invokelatest(prepare, spec; have = Tuple(keys(fixture)), want = Tuple(cuts))
    m = Module(:Points)
    Base.include(m, abspath(points_file))
    worst = Dict(cut => 0.0 for cut in cuts)
    n = 0
    for (group, point, inputs, expected) in Base.invokelatest(getfield, m, :points)
        full = merge(fixture, inputs)
        ordered = Tuple(full[k] for k in keys(fixture))
        before = deepcopy(ordered)
        result = Base.invokelatest(query, ordered...)
        # A single WANT returns its value itself.
        result = length(cuts) == 1 ? (result,) : result
        ordered == before || error("inputs changed: $group $point")
        for (j, cut) in enumerate(cuts)
            oracle = getproperty(expected, Symbol("oracle_", cut))
            value = result[j]
            length(value) == length(oracle) || error("length of $cut: $group $point")
            isnan.(value) == isnan.(oracle) || error("NaN entries of $cut: $group $point")
            difference = maximum((isnan(a) ? 0.0 : abs(a - b) / (1 + abs(b))
                for (a, b) in zip(value, oracle)); init = 0.0)
            worst[cut] = max(worst[cut], difference)
            difference <= 1e-10 || println("OUTSIDE ", cut, " ", group, " ", point, " ", difference)
        end
        n += 1
    end
    for cut in cuts
        println(cut, ": largest scaled difference from the oracle ", worst[cut], " over ", n, " points")
    end
    all(worst[cut] <= 1e-10 for cut in cuts) || error("a cut differs from the oracle")
    return worst
end

if abspath(PROGRAM_FILE) == (@__FILE__)
    check_cuts(ARGS[1], Symbol.(ARGS[2:end]))
end
