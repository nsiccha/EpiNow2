# Reference points in the form ../rkppl/check_compiled.R reads, one file per
# compiled program, and the native values and gradients at the same points.
# A group records upstream's fields, the declaration's data made of them, the
# unconstrained point in program coordinates, and Stan's value and gradient in
# the coordinates `old_to_program` selects from the program's gradient.
using JSON

encode(x::AbstractFloat) = isfinite(x) ? x : string(x)
encode(x::Union{Integer, Bool}) = x
encode(x::AbstractVector) = map(encode, x)
# The form the generated JavaScript bindings take, by column.
encode(x::AbstractMatrix) = (; data = encode(vec(x)), rows = size(x, 1),
    cols = size(x, 2))
encode(x::NamedTuple) = Dict(string(k) => encode(v) for (k, v) in pairs(x))

function compiled_point(pt, unconstrained, stan_value, stan_gradient,
        predicted)
    obj = Dict{String, Any}("point" => pt.point,
        "unconstrained" => encode(unconstrained),
        "stan_value" => encode(stan_value),
        "stan_gradient" => encode(stan_gradient),
        "predicted" => encode(predicted), "cuts" => encode(pt.cuts))
    if hasproperty(pt, :oracle_value)
        obj["oracle_value"] = encode(pt.oracle_value)
    end
    obj
end

native_point(pt, value, gradient) = Dict{String, Any}("point" => pt.point,
    "value" => encode(value), "gradient" => encode(gradient))

# `data` is the declaration's data and `fields` the names its entries take.
compiled_group(group, data, fields, old_to_program, points) = (; group.name,
    group.source, group.gradient_exception, group.value_exception,
    upstream = encode(group.data),
    data = encode(NamedTuple{fields}(data)), mapped = true,
    old_to_program, points)

function write_compiled_points(dir, program, groups, natives)
    mkpath(dir)
    open(joinpath(dir, "$(program)-points.json"), "w") do io
        JSON.json(io, groups)
    end
    open(joinpath(dir, "$(program)-native.json"), "w") do io
        JSON.json(io, (; results = natives))
    end
    println("COMPILED_POINTS ", program, " ", length(groups), " groups ",
        sum(length(g.points) for g in groups; init = 0), " points")
    flush(stdout)
end
