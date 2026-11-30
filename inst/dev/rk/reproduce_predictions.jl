using SHA
module PredictionEmitterC666
import ReactiveKernels
const KernelSpec = ReactiveKernels.KernelSpec
const Plan = ReactiveKernels.Plan
const PreparedKernel = ReactiveKernels.PreparedKernel
const ScalarDerivativeRule = ReactiveKernels.ScalarDerivativeRule
const ValueId = ReactiveKernels.ValueId
const plan = ReactiveKernels.plan
const prepare = ReactiveKernels.prepare
const canon_id = ReactiveKernels.canon_id
const valtype = ReactiveKernels.valtype
const _KernelSource = ReactiveKernels._KernelSource
const _KernelSplit = ReactiveKernels._KernelSplit
const _KernelReduction = ReactiveKernels._KernelReduction
const _KernelBranch = ReactiveKernels._KernelBranch
const _KernelSourceOp = ReactiveKernels._KernelSourceOp
const _KernelPreparedChild = ReactiveKernels._KernelPreparedChild
const _AuthoredScanOp = ReactiveKernels._AuthoredScanOp
const _AuthoredPlateOp = ReactiveKernels._AuthoredPlateOp
const _BoundConstant = ReactiveKernels._BoundConstant
const _TypeOperation = ReactiveKernels._TypeOperation
const _type_operation_type = ReactiveKernels._type_operation_type
const _traceable_source = ReactiveKernels._traceable_source
const _jax_op_body = ReactiveKernels._jax_op_body
const _kernel_endpoint_source_module = ReactiveKernels._kernel_endpoint_source_module
const _translate_in_latest_world = ReactiveKernels._translate_in_latest_world
const _KERNEL_DEFAULT_BOUNDARY = ReactiveKernels._KERNEL_DEFAULT_BOUNDARY
const _kernel_want_leaves = ReactiveKernels._kernel_want_leaves
const _ScanHistory = ReactiveKernels._ScanHistory
const _native_mul = ReactiveKernels._native_mul
const _native_exp = ReactiveKernels._native_exp
end
function reproduce_predictions(root, model, output)
    ispath(output) && !isempty(readdir(output)) && error("output must be new or empty")
    mkpath(output)
    snapshot = joinpath(output, "emitter")
    mkpath(snapshot)
    for file in ("cpp.jl", "cpp_loops.jl")
        write(joinpath(snapshot, file), read(`git -C $root show $("c66661230:src/" * file)`))
    end
    Base.include(PredictionEmitterC666, joinpath(snapshot, "cpp.jl"))
    Base.include(Main, model)
    spec = getfield(Main, :primary_fixed_rt)
    expected = Dict(
        :R => "cd4f70b425aaa42979d7cf6760a20c62e60588459e2783f0b81c69bd257f38b8",
        :infections => "925f680a997b5f08236542607bc96e747ed374add2e781cc46b8b399e44ed197",
        :reports => "a14f03c51ba42b47f568995bb93b5e1aeaaf9d100a86444ba6ca8ca25b6c8e14",
)
    for key in (:R, :infections, :reports)
        source = Base.invokelatest(PredictionEmitterC666.cpp_source, spec; want=key, name=Symbol("epinow2_",key))
        digest = bytes2hex(sha256(source))
        digest == expected[key] || error("prediction source hash mismatch for $key: $digest")
        write(joinpath(output,"epinow2-reviewed-" * String(key) * ".cpp"), source)
        println(key, " ", digest)
    end
    nothing
end
if abspath(PROGRAM_FILE) == @__FILE__
    length(ARGS) == 3 || error("usage: reproduce_predictions.jl REPOSITORY MODEL_SOURCE NEW_OUTPUT")
    reproduce_predictions(ARGS...)
end
