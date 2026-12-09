# The simulation cuts of the RK source (primary.jl's SIMULATE_INFECTIONS and
# SIMULATE_SECONDARY) at the points points_jl.R writes: each group binds its
# program to the simulation's data, prepares the cut once, and evaluates it
# at every draw's given values. Each output is compared with upstream's
# (simulate_infections.stan's own, or estimate_secondary.stan's `secondary`;
# make_points.R) where the group has it, and with the R oracle's always, to
# 1e-10 scaled by max(1, |reference|); undefined days (NaN) must be undefined
# in both. Each call repeats its bits, also with other values of what the
# cut takes but does not read, and leaves the given values unchanged. The
# overdispersion is compared where report_rng reads it, for negative binomial
# observations.
#
# In a session with primary.jl loaded:
#   check_simulations(SIMULATION_GROUPS, "OUTPUT.json")
# or: julia --project=ENV check_simulations.jl POINTS.jl OUTPUT.json
using ReactiveKernels, ReactiveKernelsPPL, JSON

const SIMULATION_CUTS = (epinow2 = SIMULATE_INFECTIONS,
    epinow2_secondary = SIMULATE_SECONDARY)

# Values a cut takes although none of its outputs reads them. RK needs every
# argument of a call the cut makes: `latent_infections` takes the Gaussian
# process noise, which it reads only when `estimate_r` is 0, so the
# infections cut takes the process's weights `eta` as a given value, and
# reads no coordinate of `unconstrained`.
const SIMULATION_UNREAD = (epinow2 = (:eta,), epinow2_secondary = ())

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

# A draw's values of the named program values, under the cut's names.
draw_values(names, given) = map(names) do name
    getfield(given, Symbol(last(split(String(name), '.'))))
end

# A group's cut at its data: the bound plan, its built kernel and the native
# query (`prepare_query`'s cut of the plan, ReactiveKernelsPPL 0.1.390),
# prepared once. Of what the cut takes per draw, the program's values are
# given values (`given`, then the unread values), and its data are runtime
# inputs (`inputs`: the secondary model's primary series), from which the
# query derives what binding derives. It is called
# `query(u, given..., unread..., inputs...)`, with `u` unread. `unread` gives
# each unread value's length, its number of coordinates in the layout.
function simulation_cut(group)
    cut = SIMULATION_CUTS[group.program]
    plan = bind_data(getfield(Main, group.program)(; group.data...))
    built = build_kernel(plan)
    names = SIMULATION_UNREAD[group.program]
    coordinates = String.(coordinate_names(built.layout))
    unread = NamedTuple{names}(map(names) do name
        count(startswith(String(name) * "."), coordinates)
    end)
    inputs = Tuple(filter(n -> haskey(group.data, n), collect(cut.have)))
    given = Tuple(filter(n -> !(n in inputs), collect(cut.have)))
    query = prepare_query(built, plan, Tuple(values(cut.want));
        have = (given..., names...), inputs)
    (; cut, plan, built, given, inputs, query, unread)
end

# The cut at a draw, with the unread values `unread`.
evaluate(c, draw, unread) = Base.invokelatest(c.query, Float64[],
    draw_values(c.given, draw.given)..., unread...,
    draw_values(c.inputs, draw.given)...)

function check_simulations(groups, output; tolerance = 1e-10)
    results = []
    failures = String[]
    fail(text) = (push!(failures, text); println("FAIL ", text))
    for group in groups
        started = time()
        c = simulation_cut(group)
        cut = c.cut
        zero = map(zeros, Tuple(c.unread))
        other = map(n -> fill(0.3, n), Tuple(c.unread))
        worst = Dict{String, Float64}()
        for (k, draw) in enumerate(group.draws)
            copies = deepcopy(draw.given)
            value = evaluate(c, draw, zero)
            again = evaluate(c, draw, other)
            outputs = NamedTuple{keys(cut.want)}(Tuple(value))
            isequal(Tuple(value), Tuple(again)) || fail("$(group.name) " *
                "draw $k: other unread values changed the outputs")
            isequal(draw.given, copies) ||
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
