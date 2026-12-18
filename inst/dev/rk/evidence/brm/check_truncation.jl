# The truncation program at its reference points.
# Usage: julia check_truncation.jl [COMPILED_DIR]
include(joinpath(@__DIR__, "check_program.jl"))

include(joinpath(@__DIR__, "../truncation/points.jl"))
check_program("epinow2_truncation", epinow2_truncation_model(),
    epinow2_truncation_brm_data, TRUNCATION_GROUPS,
    (:truncation_cmf, :trunc_obs, :recon_obs, :pointwise);
    compiled_dir = isempty(ARGS) ? nothing : ARGS[1])
