# The secondary program at its reference points.
# Usage: julia check_secondary.jl [COMPILED_DIR]
include(joinpath(@__DIR__, "check_program.jl"))

groups = mapreduce(vcat, 1:2) do stage
    include(joinpath(@__DIR__, "../secondary/points-stage$stage.jl"))
end
check_program("epinow2_secondary", epinow2_secondary_model(),
    epinow2_secondary_brm_data, groups, (:secondary,);
    compiled_dir = isempty(ARGS) ? nothing : ARGS[1])
