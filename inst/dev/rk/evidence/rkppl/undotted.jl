# The diagnostic variant `epinow2_undotted`: primary.jl's model with the
# initial-Rt Jacobian (Stan's `log(R[1]) - log(R_mean)`) written as one
# undotted LogDensity observation of its sum. RKPPL refuses the dotted factor
# primary.jl states (snag rkppl-caller-own-ad0a4fed); the undotted form builds
# but counts the term as likelihood, so this variant serves only the native
# and compiled comparisons of the sampler density until the snag lands.
# Include after primary.jl.
let source = read(joinpath(@__DIR__, "../../generated/primary.jl"), String)
    model = source[findfirst("epinow2 = @rkppl begin", source)[1]:end]
    for (from, to) in (
            "epinow2 = @rkppl begin" => "epinow2_undotted = @rkppl begin",
            "initial_R_log_jacobian = log_R[1:estimate_r] .- log.(R_mean)" =>
                "initial_R_log_jacobian = " *
                "sum(log_R[1:estimate_r] .- log.(R_mean))",
            "initial_R_log_jacobian .~ LogDensity.(log_jacobian_term)" =>
                "initial_R_log_jacobian ~ LogDensity(log_jacobian_term)")
        count(from, model) == 1 || error("expected one `$from` in primary.jl")
        model = replace(model, from => to)
    end
    include_string(Main, model, "primary.jl (undotted Jacobian)")
end
