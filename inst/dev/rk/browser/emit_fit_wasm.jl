# Emit portable C++ and ReactiveKernelMethods wasm_sources for the browser
# page's model and evidence-ended PreWarmupHMC sampler (EffectChartFamily,
# 4 chains, runtime data and runtime dimensions via online_rkppl_model +
# online_inputs).
#
# Usage:
#   julia --startup-file=no --project=ENV emit_fit_wasm.jl CASES_JL OUT_DIR
#   CASES_JL  output of prepare_coordinates.R (`example` and `every_block`)
#   OUT_DIR   directory written by ReactiveKernelMethods.wasm_sources
using ReactiveKernels, ReactiveKernelsPPL, ReactiveKernelsDistributionKernels
using ReactiveKernelMethods, PreWarmupHMC, SpecialFunctions, Enzyme
using ADTypes: AutoEnzyme

const RKM = ReactiveKernelMethods
const EXT = Base.get_extension(PreWarmupHMC, :PreWarmupHMCReactiveKernelMethodsExt)

length(ARGS) == 2 || error("Usage: emit_fit_wasm.jl CASES_JL OUT_DIR")
cases_jl = abspath(ARGS[1])
out_dir = abspath(ARGS[2])

include(joinpath(@__DIR__, "..", "generated", "primary.jl"))
include(cases_jl)

epinow2_fit = merge(epinow2, quote
    gp_log_weights = log.(gp_weights)
end)

ex_data = COORDINATE_CASES[1].data
eb_data = COORDINATE_CASES[2].data
plan_ex = ReactiveKernelsPPL.bind_data(epinow2_fit(; ex_data...))
built_ex = build_kernel(plan_ex)
data_ex = PreWarmupHMC.online_rkppl_data(plan_ex)
plan_eb = ReactiveKernelsPPL.bind_data(epinow2_fit(; eb_data...))
built_eb = build_kernel(plan_eb)

traj_spec = ReactiveKernelsPPL.entry_kernel(built_ex, plan_ex;
    want = (:R, :infections, :reports, :obs_reports), record = :data)
const GP_CELL = (eta = (location = 0.0, log_scale = :gp_log_weights, target = 0.0),)
model = PreWarmupHMC.online_rkppl_model(built_ex, plan_ex; cells = GP_CELL,
    backend = AutoEnzyme(; mode = Enzyme.Reverse))

settings = PreWarmupHMC.OnlineSettings(; chains = 4, ess = 400.0, rhat = 1.01,
    look = 50, rounds_per_batch = 64)
E = PreWarmupHMC.online_entries(model; chains = 4, settings = settings, prepare = false)
closed = E.bindings

entries = ReactiveKernels.CppEntry[
    ReactiveKernels.cpp_entry(built_ex, plan_ex; want = :data, name = :epinow2_data),
    ReactiveKernels.cpp_entry(model.density.spec; have = (:x, :data), want = (:lp, :gx),
        name = :epinow2_vg, types = (; x = Vector{Float64}, data = typeof(data_ex))),
    ReactiveKernels.cpp_entry(traj_spec; have = (:unconstrained, :data),
        want = (:R, :infections, :reports, :obs_reports), name = :epinow2_trajectories,
        types = (; unconstrained = Vector{Float64}, data = typeof(data_ex))),
    ReactiveKernels.cpp_entry(
        RKM.resolved_kernel(E.entry_inputs; bindings = E.entry_inputs_bindings);
        want = :result, name = :online_inputs),
    ReactiveKernels.cpp_entry(
        RKM.resolved_kernel(E.start; bindings = (; vg_model = closed.vg_model));
        want = :result, name = :online_start),
    ReactiveKernels.cpp_entry(
        RKM.resolved_kernel(E.carried; bindings = (; closed.vg_model, closed.frame_rows, closed.sits));
        want = :result, name = :carried_start),
    ReactiveKernels.cpp_entry(
        RKM.resolved_kernel(E.step; bindings = closed);
        want = :result, name = :online_step),
]

e_data_eb = ReactiveKernels.cpp_entry(built_eb, plan_eb; want = :data, name = :epinow2_data)
e_data_eb.source == entries[1].source ||
    error("epinow2_data C++ differs between example and every_block")

start_fixed = Base.structdiff(E.start_inputs, NamedTuple{(:X0, :data)})
step_fixed = Base.structdiff(E.inputs, NamedTuple{(:data,)})
for k in intersect(keys(start_fixed), keys(step_fixed))
    isequal(start_fixed[k], step_fixed[k]) || error("start and step disagree on input $k")
end
fixed = merge(start_fixed, (; seeds = Int64[1, 2, 3, 4]), step_fixed, E.reports0)

J = length(model.effects)
p = length(model.shared)
LOOK_FIELDS = ("draws", "chains", "gradients", "ess_bulk", "ess_tail", "rhat", "rhat_all", "agree_z")
length(LOOK_FIELDS) == length(E.reports0.look_row) ||
    error("LOOK_FIELDS length $(length(LOOK_FIELDS)) != look_row $(length(E.reports0.look_row))")

meta = (;
    trace = RKM.packed_layout(EXT.ONLINE_TRACE_FIELDS),
    look = RKM.packed_layout(LOOK_FIELDS),
    coordinates = Tuple(model.names),
    effects = Tuple(model.effects),
    shared = Tuple(model.shared),
    control = RKM.packed_layout((; flag = (), d = (J,), beta = (J, p), rho = (J,), m = (p,), L = (p, p))),
    chains = 4,
    ess = 400.0,
    rhat = 1.01,
    look_every = 50,
    rounds_per_batch = 64,
    family = "EffectChartFamily",
)

rm(out_dir; force = true, recursive = true)
mkpath(out_dir)
RKM.wasm_sources(out_dir, entries; inputs = fixed, meta = meta)
for e in entries
    println("CPP ", rpad(String(e.name), 22), " lines=", count(==('\n'), e.source),
        " bytes=", sizeof(e.source))
end
println("Emitted browser fit wasm_sources to ", out_dir)
