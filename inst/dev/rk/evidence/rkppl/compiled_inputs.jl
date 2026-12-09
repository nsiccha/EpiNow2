# The compiled check's inputs (check_compiled.R): every reference group's data
# by the model's names, and each point's unconstrained vector in the
# program's coordinate order, with Stan's value and gradient, the predicted
# finite-Newton attribution and the R oracle trajectories, as check_native.jl
# maps them. A non-finite number is written as the string "Inf", "-Inf" or
# "NaN", which R's as.numeric reads back.
#
# Usage: julia --project=ENV compiled_inputs.jl POINTS.jl MODEL OUTPUT.json [GROUPS]
# GROUPS names the points file's groups, REFERENCE_GROUPS by default.
using ReactiveKernels, ReactiveKernelsPPL, JSON
# Loaded once, so that a session or another script can include this file.
isdefined(Main, :epinow2) ||
    include(joinpath(@__DIR__, "../../generated/primary.jl"))
isdefined(Main, :coordinate_map) || include(joinpath(@__DIR__, "coordinates.jl"))

encode(x::AbstractFloat) = isfinite(x) ? x : string(x)
encode(x::Union{Integer, Bool}) = x
encode(x::AbstractVector) = map(encode, x)
encode(x::NamedTuple) = Dict(string(k) => encode(v) for (k, v) in pairs(x))

function compiled_inputs(model, groups, output)
    out = map(groups) do group
        built = build_kernel(model(; group.data...))
        names = coordinate_names(built.layout)
        map_old = coordinate_map(names, group.coordinates)
        mapped = !any(==(0), map_old) &&
            length(names) == length(group.coordinates)
        points = map(group.points) do point
            u = zeros(length(names))
            mapped && (u[map_old] .= point.q)
            fields = Dict("point" => point.point, "unconstrained" => encode(u),
                "stan_value" => encode(point.stan_value),
                "stan_gradient" => encode(point.stan_gradient),
                "predicted" => encode(point.predicted),
                "cuts" => encode(point.cuts))
            hasproperty(point, :oracle_value) &&
                (fields["oracle_value"] = encode(point.oracle_value))
            fields
        end
        println(rpad(group.name, 48), mapped ? "" : " coordinates not mapped")
        Dict("name" => group.name, "source" => group.source,
            "gradient_exception" => group.gradient_exception,
            "value_exception" => group.value_exception, "mapped" => mapped,
            "coordinate_names" => string.(names), "old_to_program" => map_old,
            "data" => encode(group.data), "points" => points)
    end
    open(io -> JSON.print(io, out), output, "w")
    return output
end

if abspath(PROGRAM_FILE) == @__FILE__
    include(abspath(ARGS[1]))
    groups = getfield(Main, Symbol(length(ARGS) > 3 ? ARGS[4] : "REFERENCE_GROUPS"))
    compiled_inputs(getfield(Main, Symbol(ARGS[2])), groups, ARGS[3])
end
