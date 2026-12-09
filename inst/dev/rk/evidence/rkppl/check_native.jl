# Native values and gradients of the @rkppl model at the retained Stan
# reference points (rkppl_points.py), compared with upstream Stan as
# delays/check_compiled.py compares the compiled kernel: per group the spread
# of Stan minus the model's log density, and per point the Stan gradient
# minus the model's, after the predicted finite-Newton attribution; and the
# trajectories against the R oracle where a point has one.
#
# Usage:
#   julia --project=ENV check_native.jl POINTS.jl OUTPUT.json [GROUP_PATTERN]
# or, in a session, `check_native(epinow2, REFERENCE_GROUPS, output; pattern)`.
using ReactiveKernels, ReactiveKernelsPPL, Enzyme, ADTypes, JSON
include(joinpath(@__DIR__, "../../generated/primary.jl"))

include(joinpath(@__DIR__, "coordinates.jl"))

# Each point's oracle trajectories (rkppl_points.py `cuts`) agree within 1e-10
# relative to 1 + |oracle|, NaN exactly where the oracle is, as
# delays/check_cuts.jl required of the earlier model.
function cut_difference(value, oracle)
    length(value) == length(oracle) || return Inf
    isnan.(value) == isnan.(oracle) || return Inf
    maximum((isnan(a) ? 0.0 : abs(a - b) / (1 + abs(b)) for (a, b) in
        zip(value, oracle)); init = 0.0)
end

# Thresholds of delays/check_compiled.py: Stan minus the model's density is
# one constant per group (spread < 1e-9), and the gradient differs from
# Stan's by its predicted finite-Newton attribution (5e-7 absolute, 2e-7
# scaled), except where a group records a Stan exception.
function check_native(model, groups, output; pattern = r"")
    backend = AutoEnzyme(; mode = Enzyme.Reverse)
    worst = Dict{String, Float64}()
    track(k, v) = (worst[k] = max(get(worst, k, 0.0), v))
    results, skipped, failures = [], [], String[]
    for group in groups
        occursin(pattern, group.name) || continue
        started = time()
        plan = model(; group.data...)
        built = build_kernel(plan)
        names = coordinate_names(built.layout)
        map_old = coordinate_map(names, group.coordinates)
        if any(==(0), map_old) || length(names) != length(group.coordinates)
            push!(skipped, (group.name, string.(names),
                string.(first.(group.coordinates))))
            println("SKIP ", group.name, ": coordinates ", names, " vs ",
                group.coordinates)
            continue
        end
        u0 = zeros(length(names))
        u0[map_old] .= group.points[1].q
        q = prepare_sampler(built, plan, u0; backend)
        cut_names = Tuple(keys(group.points[1].cuts))
        cuts = isempty(cut_names) ? nothing :
            prepare_query(built, plan, cut_names)
        offsets = Float64[]
        points = []
        for point in group.points
            u = zeros(length(names))
            u[map_old] .= point.q
            gradient = similar(u)
            value, _ = sampler_value_and_gradient!(q, gradient, u)
            old_gradient = gradient[map_old]
            residual = point.stan_gradient .- old_gradient .- point.predicted
            residual_abs = maximum(abs, residual; init = 0.0)
            residual_scaled = maximum((abs(r) / (1 + abs(s)) for (r, s) in
                zip(residual, point.stan_gradient)); init = 0.0)
            if group.gradient_exception
                track("excepted_attribution_abs_residual", residual_abs)
            else
                track("attribution_abs_residual", residual_abs)
                track("attribution_scaled_residual", residual_scaled)
                (residual_abs < 5e-7 && residual_scaled < 2e-7) ||
                    push!(failures, "$(group.name) $(point.point) attribution")
            end
            cut_differences = Dict{String, Float64}()
            if cuts !== nothing
                values = cuts(u)
                values = length(cut_names) == 1 ? (values,) : values
                for (k, name) in enumerate(cut_names)
                    d = cut_difference(values[k], point.cuts[name])
                    cut_differences[string(name)] = d
                    track("cut_$(name)_scaled", d)
                    d <= 1e-10 ||
                        push!(failures, "$(group.name) $(point.point) $(name)")
                end
            end
            # A point with the R oracle's log density, every constant
            # included, agrees within 1e-10 relative to 1 + |oracle|.
            if hasproperty(point, :oracle_value)
                d = abs(value - point.oracle_value) / (1 + abs(point.oracle_value))
                track("oracle_value_scaled", d)
                d <= 1e-10 ||
                    push!(failures, "$(group.name) $(point.point) oracle value")
            end
            push!(offsets, point.stan_value - value)
            push!(points, (; point = point.point, value,
                gradient = old_gradient, residual_abs, residual_scaled,
                cut_differences))
        end
        spread = maximum(abs.(offsets .- offsets[1]))
        if group.value_exception
            track("excepted_stan_minus_model_spread", spread)
        else
            track("stan_minus_model_spread", spread)
            spread < 1e-9 || push!(failures, "$(group.name) spread")
        end
        println(rpad(group.name, 48), " spread ", spread, " attribution ",
            maximum(p.residual_abs for p in points), " seconds ",
            round(time() - started))
        push!(results, (; name = group.name, source = group.source, spread,
            gradient_exception = group.gradient_exception,
            value_exception = group.value_exception,
            coordinate_names = string.(names), old_to_program = map_old,
            points))
    end
    println(worst)
    println(length(results), " groups checked, ", length(skipped), " skipped, ",
        length(failures), " failures")
    foreach(f -> println("FAIL ", f), failures)
    # A failing point can carry a NaN or infinite gradient; write it rather
    # than lose the run's results.
    open(output, "w") do io
        JSON.json(io, (; worst, results, skipped, failures); pretty = 1,
            allownan = true)
    end
    return (; worst, skipped, failures)
end

if abspath(PROGRAM_FILE) == @__FILE__
    include(abspath(ARGS[1]))
    check_native(epinow2, REFERENCE_GROUPS, ARGS[2];
        pattern = length(ARGS) >= 3 ? Regex(ARGS[3]) : r"")
end
