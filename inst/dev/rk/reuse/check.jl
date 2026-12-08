# Acceptance of the reuse recipe: flatppl_epinow2.jl, which states its own
# priors and calls EpiNow2's kernels, against referee.jl's 256-bit evaluation
# of the same model, in value, Enzyme reverse gradient and trajectories.
#
# Usage, in the environment ../evidence/rkppl/setup.sh resolves:
#   julia --project=ENV check.jl DATA.json OUTPUT.json [PROBES.json]
# DATA.json is the example's `epinow2/data.json`. PROBES.json, optional, holds
# FlatPPL's own log density and gradient at points in its coordinates
# (`probes[i].q`, `.value`, `.grad`); each finite one is checked too.
#
# The program samples Stan's coordinates (RKPPL 0.1.377+), its weekday share
# included; FlatPPL samples the share's stick-breaking ones. The referee
# evaluates each in its own coordinates, and a point moves between them
# through its constrained value.
#
# Gated: FlatPPL's initial point and four points around it (the initial
# coordinates plus 0.5 times standard normal draws, seeds 1 to 4, in the
# program's coordinates). There the program's coordinates of the referee's
# constrained point must equal the referee's within 1e-12 relative to
# 1 + |coordinate|, the log density must agree within 1e-12 relative, every
# gradient entry within 1e-9 relative to 1 + |referee|, and R, the infections
# and the reports within 1e-12 relative. FlatPPL's probes are reported, not
# gated: README.md records why the generation interval loses accuracy there.
using ReactiveKernels, ReactiveKernelsPPL, Enzyme, ADTypes, JSON, Random, SHA
include(joinpath(@__DIR__, "flatppl_epinow2.jl"))
include(joinpath(@__DIR__, "referee.jl"))

const TRAJECTORIES = (:R, :infections, :reports, :gt_rev, :inc_pmf, :growth)

relative(a, b) = maximum(abs.(a .- b) ./ abs.(b); init = 0.0)

function check_reuse(data_path, output; probes_path = nothing)
    data = flatppl_epinow2_data(JSON.parsefile(data_path))
    plan = flatppl_epinow2(; data...) | (; y = data.cases)
    built = build_kernel(plan)
    names = coordinate_names(built.layout)
    position = [findfirst(==(n), names) for n in REFEREE_NAMES]
    any(isnothing, position) && error("coordinates differ: $names")
    sampler = prepare_sampler(built, plan, zeros(length(names));
        backend = AutoEnzyme(; mode = Enzyme.Reverse))
    query = prepare_query(built, plan, TRAJECTORIES)

    initial = setprecision(BigFloat, 256) do
        referee_unconstrain((; alpha = 0.01, rho = 21.0, dispersion = 0.2,
            eta = zeros(45), R_mean = 2.0,
            initial_infections = max(0.0, log(sum(data.cases[1:7]) / 7)),
            gt_shape = data.delay_mean[1], gt_rate = data.delay_mean[2],
            inc_meanlog = data.delay_mean[3], inc_sdlog = data.delay_mean[4],
            weekday_share = fill(1 / 7, 7)))
    end
    # The uniform share has coordinates 0 under either transform.
    points = Any[(; name = "initial", q = Float64.(initial), gated = true)]
    for seed in 1:4
        push!(points, (; name = "near initial, seed $seed", gated = true,
            q = Float64.(initial) .+ 0.5 .* randn(MersenneTwister(seed), 60)))
    end
    if probes_path !== nothing
        for (k, p) in enumerate(JSON.parsefile(probes_path)["probes"])
            p["value"] === nothing && continue
            push!(points, (; name = "FlatPPL probe $k", gated = false,
                q = Float64.(p["q"]), flatppl_value = Float64(p["value"]),
                flatppl_gradient = Float64.(p["grad"])))
        end
    end

    results = []
    failures = String[]
    for point in points
        started = time()
        flatppl = hasproperty(point, :flatppl_value)
        ref, ref_gradient, theta, q, flat_ref = setprecision(BigFloat, 256) do
            # A probe's q is in FlatPPL's coordinates; the program's are Stan's.
            theta, _ = referee_constrain(BigFloat.(point.q);
                simplex = flatppl ? :stick_breaking : :isometric)
            q = flatppl ? referee_unconstrain(theta) : BigFloat.(point.q)
            flat_ref = flatppl ? (;
                value = Float64(referee(BigFloat.(point.q), data;
                    simplex = :stick_breaking).lp),
                gradient = Float64.(referee_gradient(BigFloat.(point.q), data;
                    simplex = :stick_breaking))) : nothing
            referee(q, data), Float64.(referee_gradient(q, data)), theta,
                Float64.(q), flat_ref
        end
        u = unconstrain(built.layout, map(x -> Float64.(x), theta))
        coordinates_scaled = maximum(abs.(u[position] .- q) ./ (1 .+ abs.(q)))
        gradient = similar(u)
        value, _ = sampler_value_and_gradient!(sampler, gradient, u)
        gradient = gradient[position]
        t = NamedTuple{TRAJECTORIES}(query(u))
        ref_value = Float64(ref.lp)
        r = (; point.name, point.gated, coordinates_scaled, value,
            referee_value = ref_value,
            value_relative = abs(value - ref_value) / abs(ref_value),
            gradient_scaled = maximum(abs.(gradient .- ref_gradient) ./
                (1 .+ abs.(ref_gradient))),
            R_relative = relative(t.R, Float64.(ref.R)),
            infections_relative = relative(t.infections,
                Float64.(ref.infections)),
            reports_relative = relative(t.reports, Float64.(ref.reports)),
            growth_relative = abs(t.growth - Float64(ref.growth)) /
                abs(Float64(ref.growth)),
            incubation_relative = relative(t.inc_pmf, Float64.(ref.inc)),
            generation_relative_by_lag = abs.(reverse(t.gt_rev)[2:end] .-
                Float64.(ref.gt)) ./ Float64.(ref.gt),
            flatppl = flatppl ? (;
                value_minus_referee = point.flatppl_value - flat_ref.value,
                gradient_scaled = maximum(
                    abs.(point.flatppl_gradient .- flat_ref.gradient) ./
                    (1 .+ abs.(flat_ref.gradient)))) : nothing,
            seconds = round(time() - started; digits = 1))
        push!(results, r)
        println(r.name, ": coordinates ", r.coordinates_scaled,
            ", value ", r.value_relative, ", gradient ",
            r.gradient_scaled, ", R ", r.R_relative, ", infections ",
            r.infections_relative, ", reports ", r.reports_relative,
            r.flatppl === nothing ? "" : ", FlatPPL vs referee: $(r.flatppl)")
        within = r.coordinates_scaled <= 1e-12 &&
            r.value_relative <= 1e-12 && r.gradient_scaled <= 1e-9 &&
            max(r.R_relative, r.infections_relative,
                r.reports_relative) <= 1e-12
        if point.gated && !within
            push!(failures, r.name)
        end
    end
    open(output, "w") do io
        JSON.print(io, (; data_sha256 = bytes2hex(open(sha256, data_path)),
            coordinates = string.(names),
            results, failures), 2)
    end
    isempty(failures) || error("outside the bounds: $(join(failures, ", "))")
    results
end

if abspath(PROGRAM_FILE) == @__FILE__
    check_reuse(ARGS[1], ARGS[2]; probes_path = get(ARGS, 3, nothing))
end
