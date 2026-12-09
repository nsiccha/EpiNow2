# The simulation cuts as portable C++ entries (`cpp_entry` over the built
# spec, ReactiveKernels docs/src/cpp-bindings.md), each beside its estimating
# program's data entry, which computes the data values the cut reads. Writes
# what emit_cpp.jl's write_entries writes, for export_c.sh and
# build_libraries.sh, and check_cuts_compiled.R's inputs.
#
# Each entry is emitted from every group's binding and the first group's is
# written; variants.txt records which groups emit which source, as emit_cpp.jl
# does: one source must serve every group. The inputs hold per group its data
# and per draw the given values by port, the native cut's outputs
# (check_simulations.jl's query) and the references.
#
# In a session with primary.jl, check_simulations.jl, ../rkppl/emit_cpp.jl
# and ../rkppl/compiled_inputs.jl loaded:
#   emit_cuts(SIMULATION_GROUPS, DIR)
# or: julia --project=ENV emit_cuts.jl POINTS.jl DIR

# Entry names of each program's cut and data entry.
const CUT_ENTRIES = (
    epinow2 = (cut = :epinow2_simulate_infections, data = :epinow2_data),
    epinow2_secondary = (cut = :epinow2_simulate_secondary,
        data = :epinow2_secondary_data))

# The cut's entry, typed by its unread vectors, the group's first draw and
# the plan's data. Its record names each output by its graph port, such as
# `obs_reports` for the cut's `reports`.
function cut_entry(c, group, name)
    given = given_values(c.cut, group.draws[1].given)
    types = (map(_ -> Vector{Float64}, Tuple(c.unread))...,
        map(typeof, given)...,
        map(n -> typeof(c.plan.columns[n]), c.data_ports)...)
    cpp_entry(c.built.spec; have = c.have, want = Tuple(values(c.cut.want)),
        types, name)
end

function emit_cuts(groups, dir)
    mkpath(dir)
    variants = IOBuffer()
    entries = ReactiveKernels.CppEntry[]
    inputs = []
    for program in unique(g.program for g in groups)
        names = CUT_ENTRIES[program]
        members = [g for g in groups if g.program === program]
        classes = Dict(:cut => Dict{String, Vector{String}}(),
            :data => Dict{String, Vector{String}}())
        order = Dict(:cut => String[], :data => String[])
        started = time()
        for (k, group) in enumerate(members)
            c = simulation_cut(group)
            emitted = (cut = cut_entry(c, group, names.cut),
                data = cpp_entry(c.built, c.plan; want = :data,
                    name = names.data))
            for kind in (:cut, :data)
                digest = string(hash(emitted[kind].source); base = 16)
                if !haskey(classes[kind], digest)
                    push!(order[kind], digest)
                    classes[kind][digest] = String[]
                end
                push!(classes[kind][digest], group.name)
            end
            k == 1 && append!(entries, (emitted.data, emitted.cut))
            push!(inputs, cut_inputs(c, group))
        end
        for kind in (:cut, :data)
            println(rpad(names[kind], 30), " ", length(order[kind]),
                " source(s) over ", length(members), " groups")
            for digest in order[kind]
                println(variants, names[kind], " ", digest, " ",
                    length(classes[kind][digest]), ": ",
                    join(classes[kind][digest], " "))
            end
        end
        println(program, ": ", round(time() - started; digits = 1), " s")
    end
    write_entries(dir, entries)
    write(joinpath(dir, "variants.txt"), take!(variants))
    open(io -> JSON.print(io, inputs), joinpath(dir, "cut-inputs.json"), "w")
    return dir
end

# A group's inputs for check_cuts_compiled.R: its data, the length of each
# value the cut takes but does not read (`unread`), and per draw the given
# values by port with the native cut's outputs, at zero unread values, and
# the references. `outputs` maps each output to its port, and
# `bound` holds the plan's `_rkppl_value_` ports,
# each a scalar datum under RKPPL's internal name, which the cut's entry
# takes and no data entry produces (snag cut-without-unco-546cd716,
# co-report b4dff988).
function cut_inputs(c, group)
    draws = map(group.draws) do draw
        given = given_values(c.cut, draw.given)
        value = Base.invokelatest(c.query, map(zeros, Tuple(c.unread))...,
            given...)
        Dict("given" => Dict(string(n) => encode(v)
                for (n, v) in zip(c.cut.have, given)),
            "native" => encode(NamedTuple{keys(c.cut.want)}(Tuple(value))),
            "oracle" => encode(draw.oracle),
            "upstream" => draw.upstream === nothing ? nothing :
                encode(draw.upstream))
    end
    internal = filter(n -> startswith(String(n), "_rkppl_value_"),
        c.data_ports)
    Dict("name" => group.name, "program" => string(group.program),
        "unread" => Dict(string(k) => v for (k, v) in pairs(c.unread)),
        "data" => encode(group.data),
        "outputs" => Dict(string(k) => string(v)
            for (k, v) in pairs(c.cut.want)),
        "bound" => Dict(string(n) => encode(c.plan.columns[n])
            for n in internal),
        "draws" => draws)
end

if abspath(PROGRAM_FILE) == @__FILE__
    include(joinpath(@__DIR__, "../../generated/primary.jl"))
    include(joinpath(@__DIR__, "check_simulations.jl"))
    include(joinpath(@__DIR__, "../rkppl/emit_cpp.jl"))
    include(joinpath(@__DIR__, "../rkppl/compiled_inputs.jl"))
    include(abspath(ARGS[1]))
    emit_cuts(SIMULATION_GROUPS, ARGS[2])
end
