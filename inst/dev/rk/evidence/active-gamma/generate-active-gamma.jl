using ReactiveKernels
using ReactiveKernelsDistributionKernels.DistributionKernelSources: loggamma
@kernel active_gamma(q::Vector{Float64}) = begin
    value = loggamma(q[1])
end
write(joinpath(@__DIR__, "active-gamma.cpp"), cpp_source(active_gamma;
    want=:value, name=:gamma_core, runtime=:portable))
println("generated owned loggamma primal for ordinary C++ Enzyme acceptance")
