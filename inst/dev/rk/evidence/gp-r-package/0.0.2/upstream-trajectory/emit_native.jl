module GPTrajectoryQueries
using ReactiveKernels, ReactiveKernelsDistributionKernels, Test, SHA, TOML
const compiler = "/home/niko/.local/state/kb-agents-worktrees/ReactiveKernels-cran-inline"
const commit = "cec2f75896841d9ef62f6d68096d7b94f5884537"
@assert readchomp(`git -C $compiler rev-parse HEAD`) == commit
@assert startswith(pathof(ReactiveKernels),compiler)
@assert bytes2hex(sha256(read(joinpath(@__DIR__,"primary.jl")))) == "8277d46c602c1e5daae2f8b2fc7b54b5af16aafee1269bb79c3f8a364e7e1dab"
include("primary.jl")
include("fixtures.jl")
const wants = (:R,:infections,:reports)
const original_have = Tuple(keys(first(fixture_inputs)))
selected = collect(original_have)
trials = Dict{String,Any}[]
# Only documented planning: a declared input is removed exactly when the
# public planner can still produce all three WANTs without supplying it.
for candidate in original_have
    trial = Tuple(filter(!=(candidate),selected))
    try
        plan(primary_rt_delay;have=trial,want=wants)
        global selected = collect(trial)
        push!(trials,Dict("port"=>string(candidate),"needed"=>false))
    catch err
        err isa PlanningError || rethrow()
        push!(trials,Dict("port"=>string(candidate),"needed"=>true,
            "reason"=>sprint(showerror,err)))
    end
end
const have = Tuple(selected)
query = prepare(primary_rt_delay;have,want=wants)
schema = [Dict("name"=>string(k),"type"=>string(typeof(getproperty(first(fixture_inputs),k)))) for k in have]
open(joinpath(@__DIR__,"abi.toml"),"w") do io
    TOML.print(io,Dict("have"=>collect(string.(have)),"schema"=>schema,
        "wants"=>collect(string.(wants)),"planning_trials"=>trials,
        "symbols"=>Dict(string(k)=>"epinow2_"*string(k) for k in wants),
        "abi"=>"int status; vector inputs const pointer plus int64_t length; vector output double* data, int64_t capacity, int64_t* length"))
end
println("TRAJECTORY_HAVE ",have);flush(stdout)
args(d) = Tuple(getproperty(d,k) for k in have)
rows = Dict{String,Any}[]
function check_case(name,d;archive=true)
    supplied=NamedTuple{have}(args(d));before=deepcopy(supplied)
    result=query(values(supplied)...)
    @test length(result[1])==d.n_time
    @test length(result[2])==d.seeding_time+d.n_time
    @test length(result[3])==d.n_time
    @test isequal(supplied,before)
    @test all(out -> all(input -> !(input isa AbstractArray) || !Base.mightalias(out,input),values(supplied)),result)
    saved=deepcopy(result);again=query(values(supplied)...)
    @test isequal(result,saved) && isequal(again,saved)
    @test all(!Base.mightalias(a,b) for (a,b) in zip(result,again))
    if archive
        push!(rows,Dict("name"=>name,"R"=>result[1],"infections"=>result[2],"reports"=>result[3],
            "n_time"=>d.n_time,"seeding_time"=>d.seeding_time))
    end
    result
end
ts = @testset "Shared graph trajectory WANTs with dependency-only HAVE" begin
    for (name,d) in zip(fixture_names,fixture_inputs)
        check_case(name,d)
    end
    off=fixture_inputs[findfirst(==("gp_off"),fixture_names)]
    poison=merge(off,(gp_M=Int64(-7),gp_L=-2.0,rho_lower=NaN,rho_upper=NaN))
    @test isequal(check_case("gp_off_poison",poison),query(args(off)...))
    changed=merge(off,(seeding_time=Int64(5),reporting_pmf=Float64[],))
    check_case("changed_seed_empty_delay",changed)
    wrong=merge(off,(breakpoints=off.breakpoints[1:end-1],))
    @test_throws BoundsError query(args(wrong)...)
    @test isequal(query(args(off)...),check_case("recovered",off;archive=false))
end
open(joinpath(@__DIR__,"native-results.toml"),"w") do io
    TOML.print(io,Dict("status"=>"PASS","compiler_commit"=>commit,
        "native_assertions"=>Test.get_test_counts(ts)[1],"accepted_fixture_count"=>22,
        "additional_cases"=>["gp_off_poison","changed_seed_empty_delay"],"fixtures"=>rows,
        "input_schema"=>schema,"have"=>collect(string.(have))))
end
open(joinpath(@__DIR__,"native-code.txt"),"w") do io
    show(io,code_expr(query));println(io)
end
out=joinpath(@__DIR__,"emitted");mkpath(out)
hashes=Dict{String,String}()
for want in wants
    name="epinow2_"*string(want)
    source=cpp_source(primary_rt_delay;have,want,name,runtime=:portable)
    write(joinpath(out,name*".cpp"),source);hashes[name]=bytes2hex(sha256(source))
end
open(joinpath(@__DIR__,"emission.toml"),"w") do io
    TOML.print(io,Dict("status"=>"PASS","compiler_commit"=>commit,"source_sha256"=>hashes))
end
println("PASS native trajectories and three public portable cpp_source cuts");flush(stdout)
end
