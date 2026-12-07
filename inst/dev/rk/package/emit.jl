# Emit private package cuts of the one authored model through the public RK
# HAVE/WANT interface. Every dimension and numeric setting stays a runtime input.
# Data-only recipes are their own cuts: the GP basis and the weighted count
# normaliser. The density takes both as HAVEs and every trajectory takes the
# basis, so they are built once per data set rather than on every call.
using ReactiveKernels, ReactiveKernelsDistributionKernels, SHA, TOML

const BASIS_HAVE = (:gp_on, :gp_M, :gp_L, :n_time, :n_centre, :gp_stationary,
    :gp_future_fixed, :gp_fixed_from, :estimate_r, :seeding_time, :gp_type, :w0)
const NORMALISER_HAVE = (:cases, :observation_family, :obs_weight)
const TRAJECTORIES = (:R, :infections, :reports, :obs_reports, :R_adj, :gen_R, :r)

function emit_package(model, out, inventory_path)
    inventory = TOML.parsefile(inventory_path)
    function check_tools()
        for pkg in (ReactiveKernels, ReactiveKernelsDistributionKernels)
            root = dirname(dirname(pathof(pkg)))
            expected = inventory["packages"][string(nameof(pkg))]
            string(pkgversion(pkg)) == expected["version"] ||
                error("tool version mismatch: $(nameof(pkg))")
            for (file, digest) in expected["files"]
                bytes2hex(sha256(read(joinpath(root, file)))) == digest ||
                    error("tool source mismatch: $(nameof(pkg))/$file")
            end
        end
    end
    check_tools()
    rk_root = dirname(dirname(pathof(ReactiveKernels)))
    exporter_path = "benchmark/cpp_export/export.py"
    exporter = Dict(
        "source" => joinpath(rk_root, exporter_path),
        "path" => exporter_path,
        "commit" => inventory["commit"],
        "version" => string(pkgversion(ReactiveKernels)),
        "sha256" => inventory["packages"]["ReactiveKernels"]["files"][
            exporter_path],
    )
    model_hash = bytes2hex(sha256(read(model)))
    Base.include(Main, abspath(model))
    spec = Base.invokelatest(getfield, Main, :primary_rt_delay)
    fixture = Base.invokelatest(getfield(Main, :primary_rt_delay_fixture))
    inputs = Tuple(keys(fixture))
    with_basis = (inputs..., :gp_basis)
    sources = Pair{String, String}[
        "gp_staged" => cpp_source(spec;
            have = (with_basis..., :count_log_normaliser),
            want = :log_density, name = :gp_staged, runtime = :portable),
        "gp_basis" => cpp_source(spec; have = BASIS_HAVE, want = :gp_basis,
            name = :gp_basis, runtime = :portable),
        "count_log_normaliser" => cpp_source(spec; have = NORMALISER_HAVE,
            want = :count_log_normaliser, name = :count_log_normaliser,
            runtime = :portable),
    ]
    for port in TRAJECTORIES
        println("emitting trajectory ", port)
        flush(stdout)
        name = Symbol("epinow2_", port)
        push!(sources, string(name) => cpp_source(spec; have = with_basis,
            want = port, name, runtime = :portable))
    end
    @assert model_hash == bytes2hex(sha256(read(model)))
    check_tools()
    mkpath(out)
    open(joinpath(out, "exporter.toml"), "w") do io
        TOML.print(io, exporter)
    end
    for (name, source) in sources
        file = joinpath(out, name * ".cpp")
        isfile(file) && error("preserve existing artifact $file")
        write(file, source)
    end
    quoted(xs) = join(("\"$x\"" for x in xs), ", ")
    open(joinpath(out, "schema.json"), "w") do io
        println(io, "{")
        println(io, "  \"inputs\": [", join((
            "[\"$k\", \"$(typeof(v))\"]" for (k, v) in pairs(fixture)),
            ", "), "],")
        println(io, "  \"basis_have\": [", quoted(BASIS_HAVE), "],")
        println(io, "  \"normaliser_have\": [", quoted(NORMALISER_HAVE), "],")
        println(io, "  \"trajectories\": [", quoted(TRAJECTORIES), "]")
        println(io, "}")
    end
    open(joinpath(out, "emission.txt"), "w") do io
        println(io, "model_sha256 ", model_hash)
        println(io, "julia ", VERSION)
        println(io, "tool_inventory_sha256 ",
            bytes2hex(sha256(read(inventory_path))))
        for pkg in (ReactiveKernels, ReactiveKernelsDistributionKernels)
            println(io, nameof(pkg), "_commit ", inventory["commit"])
            println(io, nameof(pkg), "_version ", pkgversion(pkg))
        end
        for (name, source) in sources
            println(io, name, "_cpp_sha256 ", bytes2hex(sha256(source)))
        end
    end
    print(read(joinpath(out, "emission.txt"), String))
end

emit_package(ARGS...)
