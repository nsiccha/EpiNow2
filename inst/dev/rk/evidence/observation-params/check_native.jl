# Native Julia check of the shared model against its previous accepted
# revision, with no compilation of C or C++.
#
#   julia --project=ENV check_native.jl POINTS_JL PREVIOUS_COMMIT
#
# POINTS_JL is julia_inputs.py output for the accepted combined NB2/GP points.
# With every new input at its default (off), the current model must equal the
# previous one exactly (===). The function returns the counts it checked.
using ReactiveKernels

function check_native(points_file::AbstractString, previous::AbstractString)
    root = normpath(joinpath(@__DIR__, "../../../../.."))
    old_source = read(`git -C $root show $previous:inst/dev/rk/generated/primary.jl`, String)
    old = Module(:PreviousModel)
    Base.include_string(old, old_source, "primary.jl@$previous")
    new = Module(:CurrentModel)
    Base.include(new, normpath(joinpath(@__DIR__, "../../generated/primary.jl")))
    Base.include(Main, points_file)
    points = Base.invokelatest(getfield, Main, :points)
    old_query = Base.invokelatest(prepare, Base.invokelatest(getfield, old, :primary_rt_delay))
    new_query = Base.invokelatest(prepare, Base.invokelatest(getfield, new, :primary_rt_delay))
    fixture = Base.invokelatest(getfield(new, :primary_rt_delay_fixture))
    added = Base.structdiff(fixture, points[1][3])
    identical = 0
    for (group, point, inputs) in points
        a = Base.invokelatest(old_query, values(inputs)...)
        b = Base.invokelatest(new_query, values(merge(inputs, added))...)
        identical += a === b
        a === b || println("DIFFERENT ", group, " ", point, " ", a, " ", b)
    end
    println("defaults identical (===) at ", identical, " of ", length(points),
        " points; inputs at their defaults: ", join(keys(added), ", "))
    identical == length(points) || error("current model changed an accepted point")
    return identical
end

abspath(PROGRAM_FILE) == (@__FILE__) && check_native(ARGS[1], ARGS[2])
