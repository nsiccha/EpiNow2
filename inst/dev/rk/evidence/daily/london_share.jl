# London's stored day-t draws (the research's arm B fits of EpiNow2's exact
# t-day models, daily/xB/day{t}_B.npz) carried to day t + 1 and weighed
# there: the share of draws still worth counting with plain Pareto-smoothed
# weights, 1 / (N sum of squared normalised weights), and Pareto k. Needs
# primary.jl, daily.jl, carry.jl and LONDON_DAYS loaded, and the draws
# converted by convert_draws.py into ENV["LONDON_DRAWS"].
using NPZ, PSIS, Random, Statistics, LinearAlgebra, JSON

const DRAWS = get(ENV, "LONDON_DRAWS",
    "/home/niko/scratch/kb-agent-artifacts/EpiNow2-rk/daily/xB-npy")
# The research's day-of-week coordinates: log w = log_softmax(Hm dow_u), Hm
# the QR factor of [1, I[:, 1:6]] without its first column (LAPACK's, as
# numpy's: they agree to 3e-16).
const RESEARCH_DOW = Matrix(qr(hcat(ones(7),
    Matrix(1.0I, 7, 7)[:, 1:6])).Q)[:, 2:end]

# Stan's isometric sum-to-zero map (sum_to_zero_constrain) as a 7 x 6 matrix.
function stan_sum_to_zero(N)
    H = zeros(N + 1, N)
    for c in 1:N
        y = zeros(N); y[c] = 1.0
        z = zeros(N + 1); sum_w = 0.0
        for i in N:-1:1
            w = y[i] / sqrt(i * (i + 1))
            sum_w += w
            z[i] += sum_w
            z[i + 1] -= w * i
        end
        H[:, c] = z
    end
    H
end
const STAN_DOW = stan_sum_to_zero(6)

# One research draw in the model's layout for day data `d`.
function to_model(x, names, d)
    at = Dict(n => i for (i, n) in enumerate(names))
    v(n) = Float64(x[at[n]])
    l = coordinate_layout_native(d)
    u = Float64[]
    dow = [v("dow_u[$i]") for i in 1:l[1]]
    append!(u, transpose(STAN_DOW) * (RESEARCH_DOW * dow))
    append!(u, [v("log_alpha"), v("rho_u"), v("log_fraction"),
        v("log_dispersion")])
    append!(u, [v("eta[$j]") for j in 1:l[3]])
    push!(u, v("log_R_mean")); push!(u, v("initial_infections"))
    l[6] == 1 && push!(u, v("log_bp_sd"))
    append!(u, [v("bp_effects[$j]") for j in 1:l[7]])
    append!(u, [v("delay_u[$j]") for j in 1:l[8]])
    length(u) == length(names) ||
        error("$(length(u)) coordinates for $(length(names)) names")
    u
end

function stored(t)
    x = npzread(joinpath(DRAWS, "day$(t)_x.npy"))        # (chains, draws, d)
    names = String.(JSON.parsefile(joinpath(DRAWS, "day$(t)_names.json")))
    reshape(permutedims(x, (2, 1, 3)), :, size(x, 3)), names
end

function share(t, days; rng = Xoshiro(20261209 + t), limit = typemax(Int))
    src_day = days[findfirst(d -> d.t == t, days)]
    dst_day = days[findfirst(d -> d.t == t + 1, days)]
    src, dst = Day(src_day.data), Day(dst_day.data)
    X, names = stored(t)
    n = min(size(X, 1), limit)
    lr = zeros(n)
    change = zeros(n)
    relative = zeros(n)
    started = time()
    for i in 1:n
        u = to_model(X[i, :], names, src.data)
        z = randn(rng, n_new(src.data, dst.data))
        c = carry(src, dst, u, z)
        lr[i] = lp(dst, c.point) - c.p0
        k = src.data.n_centre
        before = log.(R(src, u)[1:k])
        after = log.(R(dst, c.point)[1:k])
        change[i] = maximum(abs.(after .- before))
        relative[i] = norm(after .- before) / norm(before .- mean(before))
    end
    result = PSIS.psis(lr)
    w = result.weights
    (; t, draws = n, share = 1 / (n * sum(abs2, w)),
       pareto_k = result.pareto_shape,
       log_R_change_median = median(change), log_R_change_max = maximum(change),
       log_R_relative_median = median(relative),
       seconds = time() - started)
end
