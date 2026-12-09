# The simulation cuts of the RK source (primary.jl's SIMULATE_INFECTIONS and
# SIMULATE_SECONDARY) at the points points_jl.R writes: each group binds its
# program to the simulation's data, prepares the cut once, and evaluates it
# at every draw's given values. Each output is compared with upstream's
# (simulate_infections.stan's own, or estimate_secondary.stan's `secondary`;
# make_points.R) where the group has it, and with the R oracle's always, to
# 1e-10 scaled by max(1, |reference|); undefined days (NaN) must be undefined
# in both. Each call repeats its bits, at another sampler point too, and
# leaves the given values unchanged. The overdispersion is compared where
# report_rng reads it, for negative binomial observations.
#
# In a session with primary.jl loaded:
#   check_simulations(SIMULATION_GROUPS, "OUTPUT.json")
# or: julia --project=ENV check_simulations.jl POINTS.jl OUTPUT.json
using ReactiveKernels, ReactiveKernelsPPL, JSON

const SIMULATION_CUTS = (epinow2 = SIMULATE_INFECTIONS,
    epinow2_secondary = SIMULATE_SECONDARY)

function scaled_gap(value, reference)
    length(value) == length(reference) || return Inf
    worst = 0.0
    for (v, r) in zip(value, reference)
        isnan(v) && isnan(r) && continue
        (isnan(v) || isnan(r)) && return Inf
        worst = max(worst, abs(v - r) / max(1.0, abs(r)))
    end
    return worst
end

# The given values in the cut's order, under its graph names.
given_values(cut, given) = map(cut.have) do name
    key = Symbol(last(split(String(name), '.')))
    getfield(given, key)
end

# A group's cut at its data: the bound plan, its built kernel, the cut's HAVE
# and the native query, prepared once. HAVE keeps the sampler's point, which
# none of the outputs reads (snag cut-without-unco-546cd716), before the given
# values and the plan's data ports, which the query binds.
function simulation_cut(group)
    cut = SIMULATION_CUTS[group.program]
    plan = bind_data(getfield(Main, group.program)(; group.data...))
    built = build_kernel(plan)
    data_ports = filter(n -> n !== :unconstrained && !(n in cut.have),
        collect(built.spec.have_names))
    have = (:unconstrained, cut.have..., data_ports...)
    bound = NamedTuple(n => plan.columns[n] for n in data_ports)
    query = ReactiveKernels.prepare(built.spec; have,
        want = Tuple(values(cut.want)), bound)
    n = length(coordinate_names(built.layout))
    (; cut, plan, built, have, data_ports, query, n)
end

function check_simulations(groups, output; tolerance = 1e-10)
    results = []
    failures = String[]
    fail(text) = (push!(failures, text); println("FAIL ", text))
    for group in groups
        started = time()
        (; cut, query, n) = simulation_cut(group)
        point = zeros(n)
        worst = Dict{String, Float64}()
        for (k, draw) in enumerate(group.draws)
            inputs = given_values(cut, draw.given)
            copies = deepcopy(inputs)
            value = Base.invokelatest(query, point, inputs...)
            again = Base.invokelatest(query, fill(0.3, length(point)),
                inputs...)
            outputs = NamedTuple{keys(cut.want)}(Tuple(value))
            isequal(Tuple(value), Tuple(again)) || fail("$(group.name) " *
                "draw $k: a repeat at another point changed the outputs")
            isequal(inputs, copies) ||
                fail("$(group.name) draw $k: the given values changed")
            for (reference, values) in (("oracle", draw.oracle),
                    ("upstream", draw.upstream))
                values === nothing && continue
                for name in keys(values)
                    gap = scaled_gap(vec(collect(outputs[name])),
                        vec(collect(values[name])))
                    key = "$(reference) $(name)"
                    worst[key] = max(get(worst, key, 0.0), gap)
                    gap < tolerance || fail("$(group.name) draw $k: " *
                        "$(name) differs from the $(reference)'s by $(gap)")
                end
            end
        end
        seconds = round(time() - started; digits = 1)
        println(rpad(group.name, 40), " ", join(["$(k) $(round(v;
            sigdigits = 2))" for (k, v) in sort(collect(worst))], ", "),
            "; ", seconds, " s")
        push!(results, (; name = group.name, program = group.program,
            draws = length(group.draws), worst, seconds))
    end
    open(output, "w") do io
        JSON.print(io, (; results, failures), 2)
    end
    println(length(results), " groups checked, ", length(failures),
        " failures")
    return (; results, failures)
end

if abspath(PROGRAM_FILE) == @__FILE__
    include(joinpath(@__DIR__, "../../generated/primary.jl"))
    include(abspath(ARGS[1]))
    check_simulations(SIMULATION_GROUPS, ARGS[2])
end
