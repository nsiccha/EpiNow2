# The compiled check's inputs (check_compiled.R): every reference group's data
# by the model's names, and each point's unconstrained vector in the
# program's coordinate order, with Stan's value and gradient, the predicted
# finite-Newton attribution and the R oracle trajectories, as check_native.jl
# maps them. A non-finite number is written as the string "Inf", "-Inf" or
# "NaN", which R's as.numeric reads back.
#
# Usage: julia --project=ENV compiled_inputs.jl POINTS.jl MODEL OUTPUT.json
using ReactiveKernels, ReactiveKernelsPPL, JSON
include(joinpath(@__DIR__, "../../generated/primary.jl"))
include(joinpath(@__DIR__, "undotted.jl"))

# check_native.jl's mapping from the earlier kernel's coordinates, by name.
function coordinate_map(names, coordinates)
    position = Dict{Tuple{Symbol, Int}, Int}()
    for (k, name) in enumerate(names)
        parts = split(string(name), '.')
        entry = length(parts) == 1 ? 1 : parse(Int, parts[end])
        position[(Symbol(join(parts[1:max(1, end - 1)], '.')), entry)] = k
    end
    [get(position, c, 0) for c in coordinates]
end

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
            Dict("point" => point.point, "unconstrained" => encode(u),
                "stan_value" => encode(point.stan_value),
                "stan_gradient" => encode(point.stan_gradient),
                "predicted" => encode(point.predicted),
                "cuts" => encode(point.cuts))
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
    compiled_inputs(getfield(Main, Symbol(ARGS[2])), REFERENCE_GROUPS, ARGS[3])
end
