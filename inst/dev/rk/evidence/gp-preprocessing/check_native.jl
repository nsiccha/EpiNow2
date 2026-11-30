module BasisPreprocessingPrototype
using ReactiveKernels, ReactiveKernelsDistributionKernels, Test, SHA, TOML
const compiler_root = "/home/niko/.local/state/kb-agents-worktrees/ReactiveKernels-cran-v2"
const compiler_commit = "7ae408107889ecb40032862bac8bf0cc025d7ae7"
@assert readchomp(`git -C $compiler_root rev-parse HEAD`) == compiler_commit
@assert startswith(pathof(ReactiveKernels), compiler_root)
module Original
include("original-primary.jl")
end
module Factored
include("primary.jl")
end
include("fixtures.jl")
const have = Tuple(keys(first(inputs)))
const basis_have = (:gp_on,:gp_M,:gp_L,:n_time,:n_centre,:gp_stationary,:gp_future_fixed,:gp_fixed_from)
const cached_have = (have...,:gp_basis)
const wants = (:log_density,:R,:infections,:reports,:gp_noise,:gp_path)
original = prepare(Original.primary_rt_delay; have, want=wants)
full = prepare(Factored.primary_rt_delay; have, want=wants)
preprocess = prepare(Factored.primary_rt_delay; have=basis_have, want=:gp_basis)
staged = prepare(Factored.primary_rt_delay; have=cached_have, want=wants)
function basis_args(d)
    Tuple(getproperty(d,k) for k in basis_have)
end
function check_case(d)
    before = deepcopy(d)
    basis = preprocess(basis_args(d)...)
    snapshot = copy(basis)
    a = original(values(d)...)
    b = full(values(d)...)
    c = staged(values(d)...,basis)
    @test isequal(a,b)
    @test isequal(a,c)
    @test isequal(d,before)
    @test isequal(basis,snapshot)
    dim = d.gp_on ? (d.gp_stationary ? d.n_time : d.n_time-1) : 0
    if d.gp_on && d.gp_future_fixed
        dim = dim - (d.n_time-d.n_centre) + d.gp_fixed_from
    end
    @test length(basis) == dim * (d.gp_on ? d.gp_M : 0)
    @test all(x -> !(x isa AbstractArray) || !Base.mightalias(x,basis),c)
    for result in (b,c)
        @test all(out -> !(out isa AbstractArray) ||
            all(input -> !(input isa AbstractArray) || !Base.mightalias(out,input),values(d)),result)
    end
    previous_outputs = deepcopy((b,c))
    full(values(d)...)
    staged(values(d)...,basis)
    @test isequal((b,c),previous_outputs)
    second_basis = preprocess(basis_args(d)...)
    @test isequal(basis,second_basis)
    @test !Base.mightalias(basis,second_basis)
    if d.gp_on
        @test_throws BoundsError staged(values(d)...,basis[1:end-1])
        @test isequal(c,staged(values(d)...,vcat(basis,NaN,-Inf)))
        @test isequal(basis,snapshot)
    end
    (basis=basis,value=c[1],gp_noise=c[5])
end
results = Dict{String,Any}[]
ts = @testset "One graph: full and runtime-HAVE sine basis" begin
    for (i,d) in enumerate(inputs)
        result = check_case(d)
        @test isapprox(result.value,expected_density[i];atol=3e-10,rtol=3e-12)
        push!(results,Dict("name"=>names[i],"basis"=>result.basis,
            "value"=>result.value,"gp_noise"=>result.gp_noise))
    end
    # Reuse the same data-only result at changed active parameter values.
    d = inputs[1]
    basis = preprocess(basis_args(d)...)
    snapshot = copy(basis)
    changed = merge(d,(q=d.q .+ 0.017,))
    @test isequal(original(values(changed)...),staged(values(changed)...,basis))
    @test isequal(basis,snapshot)
    # A HAVE boundary uses the caller's supplied entries, rather than recomputing.
    replacement = zeros(length(basis))
    altered = staged(values(d)...,replacement)
    @test all(iszero,altered[5])
    @test !isequal(altered[5],full(values(d)...)[5])
    @test all(iszero,replacement)
    # Changed same-length settings require refresh; independent outputs stay owned.
    for update in ((gp_L=1.9,), (n_centre=Int64(10),gp_future_fixed=true,gp_fixed_from=Int64(1)),
                   (gp_stationary=false,), (gp_future_fixed=true,gp_fixed_from=Int64(2)))
        changed = merge(d,update)
        check_case(changed)
        @test isequal(basis,snapshot)
    end
    changed_basis = preprocess(basis_args(merge(d,(gp_L=1.9,)))...)
    @test length(changed_basis)==length(basis)
    @test !isequal(changed_basis,basis)
    # Forecast extension preserves the fixed basis while full output length grows.
    held = inputs[findfirst(==("hold_forecast"),names)]
    extended = inputs[findfirst(==("extended_held_forecast"),names)]
    @test isequal(preprocess(basis_args(held)...),preprocess(basis_args(extended)...))
    # Inactive settings and supplied storage are never interpreted as a GP.
    off = inputs[findfirst(==("gp_off"),names)]
    inactive = merge(off,(gp_M=Int64(-7),gp_L=-2.0,rho_lower=NaN,rho_upper=NaN))
    @test isempty(preprocess(basis_args(inactive)...))
    @test isequal(original(values(inactive)...),full(values(inactive)...))
    unused = Float64[NaN,-Inf]
    @test isequal(full(values(inactive)...),staged(values(inactive)...,unused))
    @test isequal(unused,Float64[NaN,-Inf])
end
println("NATIVE_ASSERTIONS ", Test.get_test_counts(ts)[1])
output = joinpath(@__DIR__,"emitted")
ispath(output) && error("refusing to overwrite existing emission")
mkpath(output)
for (name,query) in (("preprocess",preprocess),("staged",staged))
    open(joinpath(output,name*"-code.txt"),"w") do io
        show(io,code_expr(query))
        println(io)
    end
end
hashes = Dict{String,String}()
for (name,spec,h,w) in (("gp_original",Original.primary_rt_delay,have,:log_density),
        ("gp_full",Factored.primary_rt_delay,have,:log_density),
        ("gp_staged",Factored.primary_rt_delay,cached_have,:log_density),
        ("gp_basis",Factored.primary_rt_delay,basis_have,:gp_basis))
    source = cpp_source(spec;have=h,want=w,name,runtime=:portable)
    write(joinpath(output,name*".cpp"),source)
    hashes[name] = bytes2hex(sha256(source))
end
counts = Test.get_test_counts(ts)
receipt = Dict("status"=>"native passed; ordinary Enzyme pending", "compiler_commit"=>compiler_commit,
    "native_assertions"=>counts[1],"native_fixture_count"=>length(inputs),
    "model_sha256"=>bytes2hex(sha256(read(joinpath(@__DIR__,"primary.jl")))),
    "basis_have"=>collect(string.(basis_have)),"cached_have"=>collect(string.(cached_have)),
    "source_sha256"=>hashes,"fixtures"=>results,
    "ownership"=>"inputs and supplied basis unchanged; output arrays independent; repeated basis results owned",
    "basis_cache_contract"=>"caller regenerates when any basis-have dependency changes; same-length stale values are not authenticated",
    "scope"=>"16 fixed points plus changed parameters/settings; Poisson likelihood, dispersion constant; no fits/chains")
open(joinpath(output,"native-receipt.toml"),"w") do io
    TOML.print(io,receipt)
end
println("PASS ",counts[1]," native assertions; four public cpp_source cuts")
end
