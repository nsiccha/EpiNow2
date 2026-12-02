# Native Julia check of the shared model against its previous accepted
# revision, with no compilation of C or C++.
#
#   julia --project=ENV check_native.jl [--tolerance=REL] PREVIOUS_COMMIT POINTS_JL...
#
# Each POINTS_JL is a julia_inputs.py file of accepted points. Points in the
# earlier inputs (generation_pmf, reporting_pmf) are first mapped to the ragged
# delay layout with one component per delay type (no reporting delay when
# reporting_pmf is empty). Inputs a point omits take the previous model's
# fixture values, and inputs the previous model lacks take the current
# fixture's values, which switch them off. The current model must then equal
# the previous one exactly (===). With --tolerance=REL, a change that only
# reorders floating-point operations is checked instead: every value must be
# within REL * (1 + |previous|) of the previous one, and the count of identical
# values is reported.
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

# Earlier data choose the kernel with gp_squared_exponential: upstream's
# gp_type 0, or the Matérn 3/2 (gp_type 2, nu 1.5).
function kernel_layout(inputs)
    haskey(inputs, :gp_squared_exponential) && !haskey(inputs, :gp_type) || return inputs
    merge(Base.structdiff(inputs, NamedTuple{(:gp_squared_exponential,)}),
        (gp_type = inputs.gp_squared_exponential ? Int64(0) : Int64(2), nu = 1.5))
end

ordered(fixture, inputs) = NamedTuple{keys(fixture)}(Tuple(merge(fixture, inputs)[k] for k in keys(fixture)))

function check_native(previous::AbstractString, points_files; tolerance = nothing)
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
    identical, total, within, worst = 0, 0, 0, 0.0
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
            haskey(new_fixture, :gp_type) && (current = kernel_layout(current))
            # Every component of earlier data is nonparametric.
            if haskey(new_fixture, :delay_types_p) && !haskey(current, :delay_types_p)
                current = merge(current, (delay_types_p = zeros(Int64, length(current.delay_types_id)),))
            end
            b = Base.invokelatest(new_query, values(ordered(new_fixture, current))...)
            total += 1
            identical += a === b
            if tolerance === nothing
                a === b || println("DIFFERENT ", group, " ", point, " ", a, " ", b)
            else
                scaled = abs(a - b) / (1 + abs(a))
                worst = max(worst, scaled)
                within += scaled <= tolerance
                scaled <= tolerance || println("OUTSIDE ", group, " ", point, " ", a, " ", b)
            end
        end
    end
    println("identical (===) to ", previous, " at ", identical, " of ", total,
        " points; inputs at their off values: ", isempty(added) ? "none" : join(added, ", "))
    if tolerance === nothing
        identical == total || error("the current model changed an accepted point")
    else
        println("within ", tolerance, " (scaled) at ", within, " of ", total,
            " points; largest scaled difference ", worst)
        within == total || error("the current model moved an accepted point beyond the tolerance")
    end
    return identical
end

if abspath(PROGRAM_FILE) == (@__FILE__)
    args = copy(ARGS)
    tolerance = nothing
    if startswith(args[1], "--tolerance=")
        tolerance = parse(Float64, split(popfirst!(args), "=")[2])
    end
    check_native(args[1], args[2:end]; tolerance)
end
