# Native checks of the daily update's carry (generated/daily.jl) on London's
# models of its first t days (london_days.R), and the shares of the
# research's stored draws carried from day t to day t + 1 (london_share.jl):
#
# - exp(G) by FFT against the dense matrix exponential, in the
#   constant-width, widening and mixed cases, within 1e-12, and the norm
#   kept within 1e-12;
# - the coordinate layout against coordinate_names on every day;
# - the carry's Jacobian, (u_src, xi) -> u_dst by central differences, with
#   log |det| within 1e-6 of 0 (unit Jacobian, so p0 = the source day's log
#   density plus the added coordinates' is the proposal's log density);
# - today's density with the newest count left out (dropped from `cases` and
#   `case_times`) equal to the full density minus that count's log
#   likelihood within 1e-9;
# - per day pair, the share of draws worth counting with plain PSIS weights
#   and Pareto k.
#
# In a session with the package environment and the FFT, NPZ and PSIS
# packages:
#   include("inst/dev/rk/evidence/daily/check_carry.jl")
#   check_carry(LONDON_DAYS.jl, OUTPUT.json, FIRST, LAST; limit)
isdefined(Main, :epinow2) || include("../../generated/primary.jl")
isdefined(Main, :daily_carry_rotation) ||
    include("../../generated/daily.jl")
using Enzyme, ADTypes, LinearAlgebra, JSON, Random
include("carry.jl")
include("london_share.jl")
import SpecialFunctions

function dense_generator(M, a, b)
    G = zeros(M, M)
    for j in 1:M, k in 1:M
        isodd(j + k) && (G[j, k] += a * 4j * k / (j^2 - k^2))
        j != k && (G[j, k] += b * (-(-1.0)^(j + k) * 2j * k / (j^2 - k^2)))
    end
    G
end

function check_shift(rng)
    shift = prepare(gp_shift; want = :shifted)
    generator = prepare(gp_shift_generator; want = :generator)
    map([(label = "constant width", n0 = 29, L0 = 9.0, n1 = 30,
            L1 = 9.0 * 28 / 29),
         (label = "widening", n0 = 200, L0 = 1.2, n1 = 201, L1 = 1.2),
         (label = "both", n0 = 10, L0 = 2.0, n1 = 11, L1 = 1.7)]) do c
        g = generator(c.n0, c.L0, c.n1, c.L1)
        M = c.n1
        v = randn(rng, M)
        fast = shift(v, g[1], g[2], 400)
        dense = exp(dense_generator(M, g[1], g[2])) * v
        (; c.label, M, alpha = g[1], beta = g[2],
           dense = maximum(abs.(fast .- dense)),
           norm = abs(norm(fast) - norm(v)))
    end
end

function check_layout(days)
    map(days) do day
        d = day.data
        built = build_kernel(epinow2(; d...))
        got = [split(replace(string(x), r"\.\d+$" => ""), ".")[end]
            for x in coordinate_names(built.layout)]
        expected = reduce(vcat, [fill(string(b), n) for (b, n) in
            zip(COORDINATE_BLOCKS, coordinate_layout_native(d))])
        (; t = day.t, matches = got == expected)
    end
end

function check_jacobian(days, t; draws = (1, 777, 2000), h = 1e-6)
    src = Day(days[findfirst(d -> d.t == t, days)].data)
    dst = Day(days[findfirst(d -> d.t == t + 1, days)].data)
    n_new(src.data, dst.data) == 1 ||
        error("day $t adds more than one coefficient")
    X, names = stored(t)
    map(draws) do i
        x0 = vcat(to_model(X[i, :], names, src.data), 0.3)
        F(x) = carry(src, dst, x[1:end-1], x[end:end]).point
        J = zeros(length(x0), length(x0))
        for j in eachindex(x0)
            up = copy(x0); up[j] += h
            down = copy(x0); down[j] -= h
            J[:, j] = (F(up) .- F(down)) ./ (2h)
        end
        (; draw = i, dimension = length(x0), log_abs_det = logabsdet(J)[1])
    end
end

function check_leave_newest_out(days, t; draws = (1, 900, 2100))
    d = days[findfirst(x -> x.t == t, days)].data
    full = Day(d)
    leave = Day(merge(d, (; cases = d.cases[1:end-1],
        case_times = d.case_times[1:end-1])))
    obs = prepare_query(full.built, full.plan, (:obs_reports,))
    position = d.week_effect - 1 + d.param_id_dispersion
    X, names = stored(t)
    map(draws) do i
        u = to_model(X[i, :], names, d)
        mu = obs(u)[d.case_times[end]]
        phi = 1 / exp(u[position])^2
        y = Float64(d.cases[end])
        ll = d.obs_weight * (SpecialFunctions.loggamma(y + phi) -
            SpecialFunctions.loggamma(y + 1) - SpecialFunctions.loggamma(phi) +
            phi * log(phi / (mu + phi)) + y * log(mu / (mu + phi)))
        (; draw = i, difference = (lp(full, u) - lp(leave, u)) - ll)
    end
end

function check_carry(days_file, output, first, last; limit = typemax(Int))
    include(days_file)
    days = Base.invokelatest(() -> LONDON_DAYS)
    rng = Xoshiro(20261209)
    shift = check_shift(rng)
    layout = check_layout(days)
    jacobian = check_jacobian(days, first)
    leave = check_leave_newest_out(days, first + 1)
    shares = []
    for t in first:last
        s = share(t, days; limit)
        println(s)
        push!(shares, s)
    end
    failures = String[]
    for s in shift
        (s.dense < 1e-12 && s.norm < 1e-12) ||
            push!(failures, "exp(G) $(s.label)")
    end
    all(l.matches for l in layout) || push!(failures, "layout")
    all(abs(j.log_abs_det) < 1e-6 for j in jacobian) ||
        push!(failures, "Jacobian")
    all(abs(l.difference) < 1e-9 for l in leave) ||
        push!(failures, "leave newest out")
    k = [s.pareto_k for s in shares]
    share_values = [s.share for s in shares]
    summary = (; median_share = median(share_values),
        lowest_share = minimum(share_values), highest_k = maximum(k))
    any(>(0.7), k) && push!(failures, "Pareto k above 0.7")
    open(output, "w") do io
        JSON.print(io, (; shift, layout, jacobian, leave_newest_out = leave,
            shares, summary, failures), 2)
    end
    println("CARRY_CHECK median share ", summary.median_share, ", lowest ",
        summary.lowest_share, ", highest k ", summary.highest_k, "; ",
        isempty(failures) ? "pass" : "failures: $(join(failures, ", "))")
    return failures
end
