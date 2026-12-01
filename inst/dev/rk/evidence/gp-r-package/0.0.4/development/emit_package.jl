# Emit the rkgpeval 0.0.4 sources from the one authored model as portable C++.
#
#   julia --project=ENV emit_package.jl OUTPUT_DIRECTORY
#
# Density cuts (ordinary static Enzyme differentiates them later):
#   gp_full   HAVE every model input in the fixture's order, WANT log_density
#   gp_staged HAVE the same plus gp_basis,                   WANT log_density
# Data preparation and deterministic outputs (not differentiated):
#   gp_basis  HAVE the eight basis inputs,                   WANT gp_basis
#   epinow2_R, epinow2_infections, epinow2_reports
#             HAVE the inputs those three outputs need, found by removing each
#             input in turn and keeping it when planning then fails.
# ENV develops ReactiveKernels and ReactiveKernelsDistributionKernels from one
# clean RK checkout. Sizes and numeric settings stay runtime inputs.
using ReactiveKernels, ReactiveKernelsDistributionKernels, SHA

const BASIS_HAVE = (:gp_on, :gp_M, :gp_L, :n_time, :n_centre, :gp_stationary,
    :gp_future_fixed, :gp_fixed_from)
const TRAJECTORIES = (:R => :epinow2_R, :infections => :epinow2_infections,
    :reports => :epinow2_reports)

function plans(spec, have, want)
    try
        cpp_source(spec; have, want, name = :probe, runtime = :portable)
        return true
    catch err
        occursin("PlanningError", sprint(showerror, err)) || rethrow()
        return false
    end
end

function emit_package(out::AbstractString)
    model = normpath(joinpath(@__DIR__, "../../../../generated/primary.jl"))
    model_hash = bytes2hex(sha256(read(model)))
    Base.include(Main, model)
    spec = Base.invokelatest(getfield, Main, :primary_rt_delay)
    fixture = Base.invokelatest(getfield(Main, :primary_rt_delay_fixture))
    rk_root = dirname(dirname(pathof(ReactiveKernels)))
    rk_commit = readchomp(`git -C $rk_root rev-parse HEAD`)
    isempty(readchomp(`git -C $rk_root status --porcelain`)) || error("ReactiveKernels checkout is dirty")
    mkpath(out)
    inputs = Tuple(keys(fixture))
    trajectory_have = Symbol[]
    trials = String[]
    for port in inputs
        rest = Tuple(p for p in inputs if p != port)
        needed = !all(plans(spec, rest, want) for (want, _) in TRAJECTORIES)
        needed && push!(trajectory_have, port)
        push!(trials, "$(port) $(needed ? "needed" : "not needed")")
    end
    all(plans(spec, Tuple(trajectory_have), want) for (want, _) in TRAJECTORIES) ||
        error("the needed inputs together do not plan the trajectories")
    sources = Pair{String, String}[
        "gp_full" => cpp_source(spec; have = inputs, want = :log_density, name = :gp_full, runtime = :portable),
        "gp_staged" => cpp_source(spec; have = (inputs..., :gp_basis), want = :log_density,
            name = :gp_staged, runtime = :portable),
        "gp_basis" => cpp_source(spec; have = BASIS_HAVE, want = :gp_basis, name = :gp_basis, runtime = :portable),
    ]
    for (want, symbol) in TRAJECTORIES
        push!(sources, String(symbol) => cpp_source(spec; have = Tuple(trajectory_have), want,
            name = symbol, runtime = :portable))
    end
    @assert model_hash == bytes2hex(sha256(read(model))) "model changed during emission"
    for (name, source) in sources
        file = joinpath(out, name * ".cpp")
        isfile(file) && error("preserve existing artifact $file")
        write(file, source)
    end
    types = Dict(String(k) => string(typeof(v)) for (k, v) in pairs(fixture))
    open(joinpath(out, "schema.json"), "w") do io
        println(io, "{")
        println(io, "  \"inputs\": [", join(("[\"$(k)\", \"$(types[String(k)])\"]" for k in inputs), ", "), "],")
        println(io, "  \"basis_have\": [", join(("\"$(k)\"" for k in BASIS_HAVE), ", "), "],")
        println(io, "  \"trajectory_have\": [", join(("\"$(k)\"" for k in trajectory_have), ", "), "]")
        println(io, "}")
    end
    open(joinpath(out, "emission.txt"), "w") do io
        println(io, "model_sha256 ", model_hash)
        println(io, "reactivekernels_commit ", rk_commit)
        println(io, "reactivekernels_version ", pkgversion(ReactiveKernels))
        println(io, "distribution_kernels_version ", pkgversion(ReactiveKernelsDistributionKernels))
        println(io, "julia ", VERSION)
        for (name, source) in sources
            println(io, name, "_cpp_sha256 ", bytes2hex(sha256(source)))
        end
        for line in trials
            println(io, "trajectory_trial ", line)
        end
    end
    print(read(joinpath(out, "emission.txt"), String))
end

abspath(PROGRAM_FILE) == (@__FILE__) && emit_package(only(ARGS))
