# The program's coordinate for each of the earlier kernel's coordinates
# (parameter name, entry), matched by name: a coordinate `params.3`, or
# `estimated.params.3` from a submodel call, is entry 3 of `params`.
function coordinate_map(names, coordinates)
    position = Dict{Tuple{Symbol, Int}, Int}()
    for (k, name) in enumerate(names)
        parts = split(string(name), '.')
        entry = tryparse(Int, parts[end])
        key = entry === nothing ? (Symbol(parts[end]), 1) :
            (Symbol(parts[end - 1]), entry)
        haskey(position, key) && error("two coordinates map to ", key)
        position[key] = k
    end
    [get(position, c, 0) for c in coordinates]
end
