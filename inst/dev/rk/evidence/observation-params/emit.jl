# Emit the shared model's log-density cut as portable C++ with its ABI schema.
#
#   julia --project=ENV emit.jl OUTPUT_DIRECTORY
#
# ENV develops ReactiveKernels and ReactiveKernelsDistributionKernels from one
# RK checkout. The cut reads every model input (HAVE in the fixture's order)
# and returns log_density; sizes and numeric settings stay runtime inputs.
using ReactiveKernels, ReactiveKernelsDistributionKernels, SHA

function emit_observation(out::AbstractString)
    model = normpath(joinpath(@__DIR__, "../../generated/primary.jl"))
    model_hash = bytes2hex(sha256(read(model)))
    Base.include(Main, model)
    spec = Base.invokelatest(getfield, Main, :primary_rt_delay)
    fixture = Base.invokelatest(getfield(Main, :primary_rt_delay_fixture))
    rk_root = dirname(dirname(pathof(ReactiveKernels)))
    rk_commit = readchomp(`git -C $rk_root rev-parse HEAD`)
    rk_status = readchomp(`git -C $rk_root status --porcelain`)
    isempty(rk_status) || error("ReactiveKernels checkout is dirty: $rk_status")
    mkpath(out)
    file = joinpath(out, "observation.cpp")
    isfile(file) && error("preserve existing artifact $file")
    source = cpp_source(spec; have = Tuple(keys(fixture)), want = :log_density,
        name = :epinow2_observation, runtime = :portable)
    write(file, source)
    schema = [(String(name), string(typeof(value))) for (name, value) in pairs(fixture)]
    open(joinpath(out, "schema.json"), "w") do io
        println(io, "[")
        for (k, (name, type)) in enumerate(schema)
            println(io, "  [\"", name, "\", \"", type, "\"]", k < length(schema) ? "," : "")
        end
        println(io, "]")
    end
    @assert model_hash == bytes2hex(sha256(read(model))) "model changed during emission"
    open(joinpath(out, "emission.txt"), "w") do io
        println(io, "model_sha256 ", model_hash)
        println(io, "reactivekernels_commit ", rk_commit)
        println(io, "reactivekernels_version ", pkgversion(ReactiveKernels))
        println(io, "distribution_kernels_version ", pkgversion(ReactiveKernelsDistributionKernels))
        println(io, "julia ", VERSION)
        println(io, "observation_cpp_sha256 ", bytes2hex(sha256(source)))
        println(io, "observation_cpp_bytes ", ncodeunits(source))
    end
    print(read(joinpath(out, "emission.txt"), String))
end

abspath(PROGRAM_FILE) == (@__FILE__) && emit_observation(only(ARGS))
