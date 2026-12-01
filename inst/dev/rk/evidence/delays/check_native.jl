# Native Julia check of the delay-layout model against its previous accepted
# revision, with no compilation of C or C++.
#
#   julia --project=ENV check_native.jl PREVIOUS_COMMIT POINTS_JL...
#
# Each POINTS_JL is a julia_inputs.py file of accepted points in the previous
# model's inputs (generation_pmf, reporting_pmf). Each point is mapped to the
# ragged delay layout with one component per delay type (no reporting delay
# when reporting_pmf is empty); inputs the points omit take the previous
# fixture's values. The current model must equal the previous one exactly (===).
using ReactiveKernels

function delay_layout(inputs, keys_new)
    g, r = inputs.generation_pmf, inputs.reporting_pmf
    layout = isempty(r) ?
        (delay_np_pmf = copy(g), delay_np_pmf_groups = Int64[1, length(g) + 1],
         delay_types_groups = Int64[1, 2], delay_types_id = Int64[1],
         delay_id_generation_time = Int64(1), delay_id_reporting = Int64(0)) :
        (delay_np_pmf = vcat(g, r), delay_np_pmf_groups = Int64[1, length(g) + 1, length(g) + length(r) + 1],
         delay_types_groups = Int64[1, 2, 3], delay_types_id = Int64[1, 2],
         delay_id_generation_time = Int64(1), delay_id_reporting = Int64(2))
    merged = merge(Base.structdiff(inputs, NamedTuple{(:generation_pmf, :reporting_pmf)}), layout)
    NamedTuple{keys_new}(Tuple(merged[k] for k in keys_new))
end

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
    keys_new = keys(Base.invokelatest(getfield(new, :primary_rt_delay_fixture)))
    identical, total = 0, 0
    for file in points_files
        m = Module(:Points)
        Base.include(m, abspath(file))
        for (group, point, inputs) in Base.invokelatest(getfield, m, :points)
            full = merge(old_fixture, inputs)
            a = Base.invokelatest(old_query, values(full)...)
            b = Base.invokelatest(new_query, values(delay_layout(full, keys_new))...)
            total += 1
            identical += a === b
            a === b || println("DIFFERENT ", group, " ", point, " ", a, " ", b)
        end
    end
    println("one-component delay layout identical (===) to ", previous, " at ", identical,
        " of ", total, " points")
    identical == total || error("the delay layout changed an accepted point")
    return identical
end

abspath(PROGRAM_FILE) == (@__FILE__) && check_native(ARGS[1], ARGS[2:end])
