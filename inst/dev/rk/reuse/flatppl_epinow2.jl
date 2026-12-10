# A ReactiveKernelsPPL program with its own parameters and priors that reuses
# EpiNow2's epidemiology from ../generated/primary.jl: the single-region
# EpiNow2 example as the FlatPPL playground states it (`epinow2/epinow2.flatppl`
# of the FlatPPL examples at 565f0bbd; live.flatppl.org). It has 60
# coordinates: 45 GP coefficients, a seven-way weekday share and nine scalars.
#
# Every delay, GP, growth, renewal and reporting computation is a call into
# primary.jl, which is included once into the module EpiNow2RK; this file
# states only the priors and how the computations connect. README.md lists
# each kernel's arguments and conventions.
module EpiNow2RK
include(joinpath(@__DIR__, "..", "generated", "primary.jl"))
end

using ReactiveKernels, ReactiveKernelsPPL

"""
FlatPPL's EpiNow2 example. Data: `cases` (60 daily counts), `weekday` (the
weekday of each of the 60 observed and 7 forecast days, Monday 1),
`reporting_pmf` (the fixed reporting delay, lag 0 first), `delay_mean` and
`delay_sd` (prior means and per-day standard deviations of the generation
interval's gamma shape and rate and the incubation period's lognormal
meanlog and sdlog), `gp_boundary` (the HSGP boundary factor), `gp_prior`
(alpha's normal mean and sd, rho's lognormal meanlog and sdlog, the
dispersion's normal mean and sd), `rt_prior` (the day-one Rt prior's meanlog
and sdlog), `n_obs`, `horizon`, `n_seed` and `modes`.
"""
flatppl_epinow2 = @rkppl begin
    # FlatPPL's `truncate(D, posreals)` keeps D's density without a
    # normalising constant: `restricted`, not `truncated`.
    alpha ~ restricted(Normal(gp_prior[1], gp_prior[2]), 0, Inf)
    rho ~ restricted(LogNormal(gp_prior[3], gp_prior[4]), 0, 60)
    eta[1:modes] .~ Normal.(0, 1)
    dispersion ~ restricted(Normal(gp_prior[5], gp_prior[6]), 0, Inf)
    initial_infections ~ Normal(EpiNow2RK.initial_infections_guess(cases, 7), 2)
    # EpiNow2 applies each delay prior on every observed day: the product is
    # the normal with its standard deviation divided by sqrt(n_obs).
    delay_scale = delay_sd ./ sqrt(n_obs)
    gt_shape ~ restricted(Normal(delay_mean[1], delay_scale[1]), 0, Inf)
    gt_rate ~ restricted(Normal(delay_mean[2], delay_scale[2]), 0, Inf)
    inc_meanlog ~ Normal(delay_mean[3], delay_scale[3])
    inc_sdlog ~ restricted(Normal(delay_mean[4], delay_scale[4]), 0, Inf)
    weekday_share ~ Dirichlet(ones(7))

    # The GP on the n_obs - 1 daily changes of log Rt: Matérn 3/2 (gp_type 2,
    # nu 1.5) on `modes` Hilbert-space basis functions over [-1, 1].
    n_time = n_obs + horizon
    gp_basis = EpiNow2RK.gp_basis_table(true, 2, modes, gp_boundary, 0.0,
        n_obs - 1)
    gp_lambda = EpiNow2RK.gp_basis_lambda(true, 2, modes, gp_boundary)
    gp_weights = EpiNow2RK.gp_spectral_weights(true, 2, 1.5, modes, gp_lambda,
        zeros(Int64, 0), alpha, rho, n_obs - 1)
    gp_noise = gp_basis * (gp_weights .* eta)
    # The nonstationary path, centred over the observed days and held over
    # the forecast, at unit mean: its first entry is minus the path's mean.
    # FlatPPL keeps the prior on day-one Rt by stating R_mean's prior given
    # the path.
    unit_log_R = EpiNow2RK.log_rt_path(ones(1), zeros(0), zeros(Int64, n_time),
        n_obs, gp_noise, true, false, n_time)
    R_mean ~ LogNormal(rt_prior[1] - unit_log_R[1], rt_prior[2])
    R = R_mean .* exp.(unit_log_R)

    # Primary-censored delays over lags 0 to n_seed: the gamma generation
    # interval (code 2: shape, rate) conditioned on positive lags and
    # reversed, and the lognormal incubation period (code 1: meanlog, sdlog)
    # followed by the fixed reporting delay, convolved and reversed.
    gt_rev = EpiNow2RK.rev_generation_pmf(
        EpiNow2RK.parametric_delay_pmf([gt_shape, gt_rate], [n_seed], [2], [1]))
    inc_pmf = EpiNow2RK.parametric_delay_pmf([inc_meanlog, inc_sdlog], [n_seed],
        [1], [1])
    n_report = length(reporting_pmf)
    report_rev = EpiNow2RK.reporting_rev_pmf(
        EpiNow2RK.delay_component_vector(reporting_pmf, n_report, inc_pmf),
        n_report, [1, n_report + 1], [n_seed], [1, 3], [1, 1], [1, 0], 1)

    # Seed infections grow at the Euler–Lotka rate of day-one Rt (tolerance
    # 0.001, at most 100 Newton steps); renewal, then the delayed reports
    # with the weekday share (week_effect 7). No population depletion.
    growth = EpiNow2RK.growth_rate(R[1], gt_rev, 0.001, 100)
    infections = EpiNow2RK.latent_infections(1, true, 0, zeros(0), gp_noise,
        [initial_infections], growth, n_seed, n_time, false, 1.0, R, gt_rev, 0,
        horizon, 0.0, 0.0, true)
    convolved = EpiNow2RK.convolved_reports(infections, report_rev, n_seed,
        n_time)
    reports = EpiNow2RK.day_of_week_effect(convolved, 7, weekday_share, weekday)
    y .~ NegativeBinomial2.(reports[1:n_obs], 1 / dispersion^2)
end

# The program's data from the example's `data.json`.
function flatppl_epinow2_data(raw)
    (; cases = Int64.(raw["cases"]),
        weekday = Int64.(vcat(raw["observed_weekday"],
            raw["forecast_weekday"])),
        reporting_pmf = Float64.(raw["reporting_pmf"]),
        delay_mean = Float64.(raw["delay_mean"]),
        delay_sd = Float64.(raw["delay_sd"]),
        gp_boundary = Float64(raw["gp_boundary"]),
        gp_prior = Float64.(raw["prior"]), rt_prior = Float64.(raw["r0_prior"]),
        n_obs = length(raw["cases"]), horizon = length(raw["forecast_weekday"]),
        n_seed = 14, modes = 45)
end
