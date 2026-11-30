using ReactiveKernels, ReactiveKernelsDistributionKernels, SHA, TOML
length(ARGS) == 3 || error("arguments: repaired RK root, exact commit, output directory")
root, expected_commit, out = ARGS
@assert readchomp(`git -C $root rev-parse HEAD`) == expected_commit
@assert startswith(pathof(ReactiveKernels), root)
@assert startswith(pathof(ReactiveKernelsDistributionKernels), root)
model_file = joinpath(@__DIR__, "primary_rt_delay.jl")
model_hash = bytes2hex(sha256(read(model_file)))
@assert model_hash == "65f8fac82fdb575ab286a752da89aa89d10a054dc5272108f21046b5c08a7fd1"
isdir(out) || mkpath(out)
source = joinpath(@__DIR__, "check_native.jl")
include_string(Main, first(split(read(source, String), "\nfor (want,name) in")), source)
artifacts = Dict{String,String}()
for (want,name) in ((:log_density,"epinow2_gp"),(:R,"epinow2_gp_R"),(:infections,"epinow2_gp_infections"),(:reports,"epinow2_gp_reports"),(:gp_noise,"epinow2_gp_noise"),(:gp_path,"epinow2_gp_path"),(:gp_rho,"epinow2_gp_rho"))
    file = joinpath(out,name*".cpp")
    @assert !isfile(file) "preserve existing artifact $file"
    text = cpp_source(primary_rt_delay;have=Tuple(keys(inputs[1])),want,name,runtime=:portable)
    write(file,text)
    artifacts[name] = bytes2hex(sha256(text))
    println("EMITTED ",name," bytes=",ncodeunits(text))
end
@assert model_hash == bytes2hex(sha256(read(model_file)))
open(joinpath(out,"emission.toml"),"w") do io
    TOML.print(io,Dict("emitter_commit"=>expected_commit,"model_source"=>model_file,"model_sha256"=>model_hash,"output_sha256"=>artifacts,"mode"=>"portable","native_fixture_count"=>length(inputs)))
end
