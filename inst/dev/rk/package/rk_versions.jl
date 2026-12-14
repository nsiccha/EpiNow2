# Bind the build record to the checkouts used by the Julia environment.
# Earlier builds took ReactiveKernelsPPL from the ReactiveKernels tree.
using TOML

function rk_versions(expected)
    root(name) = realpath(dirname(dirname(Base.find_package(name))))
    rk = root("ReactiveKernels")
    ppl = root("ReactiveKernelsPPL")
    rk == realpath(expected) || error("Expected $expected, found $rk")
    version(dir) = TOML.parsefile(joinpath(dir, "Project.toml"))["version"]
    function revision(dir)
        ispath(joinpath(dir, ".git")) || error("Not a Git checkout: $dir")
        isempty(readchomp(`git -C $dir status --porcelain`)) ||
            error("Uncommitted changes in $dir")
        readchomp(`git -C $dir rev-parse HEAD`)
    end
    sha = revision(rk)
    bundled = ppl == joinpath(rk, "packages", "ReactiveKernelsPPL")
    (; rk_version = version(rk), rkppl_version = version(ppl),
        rk_commit = sha, rkppl_commit = bundled ? sha : revision(ppl))
end

if abspath(PROGRAM_FILE) == @__FILE__
    println(join(values(rk_versions(only(ARGS))), " "))
end
