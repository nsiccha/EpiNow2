# Native Julia check of the shared model against its previous accepted
# revision, with no compilation of C or C++.
#
#   julia --project=ENV check_native.jl PREVIOUS_COMMIT POINTS_JL...
#
# Each POINTS_JL is a julia_inputs.py file of accepted points. Points in the
# earlier inputs (generation_pmf, reporting_pmf) are first mapped to the ragged
# delay layout with one component per delay type (no reporting delay when
# reporting_pmf is empty). Inputs a point omits take the previous model's
# fixture values, and inputs the previous model lacks take the current
# fixture's values, which switch them off. The current model must then equal
# the previous one exactly (===).
using ReactiveKernels

function delay_layout(inputs)
    haskey(inputs, :generation_pmf) || return inputs
    g, r = inputs.generation_pmf, inputs.reporting_pmf
    layout = isempty(r) ?
        (delay_np_pmf = copy(g), delay_np_pmf_groups = Int64[1, length(g) + 1],
         delay_types_groups = Int64[1, 2], delay_types_id = Int64[1],
         delay_id_generation_time = Int64(1), delay_id_reporting = Int64(0)) :
        (delay_np_pmf = vcat(g, r), delay_np_pmf_groups = Int64[1, length(g) + 1, length(g) + length(r) + 1],
         delay_types_groups = Int64[1, 2, 3], delay_types_id = Int64[1, 2],
         delay_id_generation_time = Int64(1), delay_id_reporting = Int64(2))
    merge(Base.structdiff(inputs, NamedTuple{(:generation_pmf, :reporting_pmf)}), layout)
end

ordered(fixture, inputs) = NamedTuple{keys(fixture)}(Tuple(merge(fixture, inputs)[k] for k in keys(fixture)))

function check_native(previous::AbstractString, points_files)
    root = normpath(joinpath(@__DIR__, "../../../../.."))
    old_source = read(`git -C $root show $previous:inst/dev/rk/generated/primary.jl`, String)
    old = Module(:PreviousModel)
    Base.include_string(old, old_source, "primary.jl@$previous")
    new = Module(:CurrentModel)
    Base.include(new, normpath(joinpath(@__DIR__, "../../generated/primary.jl")))
    old_query = Base.invokelatest(prepare, Base.invokelatest(getfield, old, :primary_rt_delay))
    new_query = Base.invokelatest(prepare, Base.invokelatest(getfield, new, :primary_rt_delay))
    old_fixture = Base.invokelatest(getfield(old, :primary_rt_delay_fixture))
    new_fixture = Base.invokelatest(getfield(new, :primary_rt_delay_fixture))
    added = keys(Base.structdiff(new_fixture, old_fixture))
    identical, total = 0, 0
    for file in points_files
        m = Module(:Points)
        Base.include(m, abspath(file))
        for (group, point, inputs) in Base.invokelatest(getfield, m, :points)
            mapped = delay_layout(inputs)
            # An input the previous model takes in the earlier form keeps it.
            previous_inputs = haskey(old_fixture, :generation_pmf) ? inputs : mapped
            a = Base.invokelatest(old_query, values(ordered(old_fixture, previous_inputs))...)
            full = ordered(old_fixture, previous_inputs)
            current = haskey(old_fixture, :generation_pmf) ? delay_layout(full) : full
            b = Base.invokelatest(new_query, values(ordered(new_fixture, current))...)
            total += 1
            identical += a === b
            a === b || println("DIFFERENT ", group, " ", point, " ", a, " ", b)
        end
    end
    println("identical (===) to ", previous, " at ", identical, " of ", total,
        " points; inputs at their off values: ", isempty(added) ? "none" : join(added, ", "))
    identical == total || error("the current model changed an accepted point")
    return identical
end

abspath(PROGRAM_FILE) == (@__FILE__) && check_native(ARGS[1], ARGS[2:end])
