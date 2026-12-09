# The carry's host sequence, natively (generated/daily.jl): rotation, both
# days' R, re-centring; p0 = the source day's log density at the source point
# plus the added coordinates' log density. `Day` holds one day's program,
# its R query and its sampler density.
const CARRY_SHARED = (:week_effect, :gp_on, :gp_type, :estimate_r,
    :gp_stationary, :gp_future_fixed, :seeding_time, :gp_fixed_from,
    :bp_prior_sd)
const CARRY_DAY = (:gp_M, :gp_L, :n_time, :n_centre, :bp_n)

function carry_inputs(src, dst; max_terms = 400)
    for f in (CARRY_SHARED..., :params_lower, :params_upper,
              :delay_params_lower, :delay_np_est_alpha)
        getfield(src, f) == getfield(dst, f) ||
            error("the days differ in $f")
    end
    day(d, prefix) = NamedTuple{Tuple(Symbol(prefix, f) for f in CARRY_DAY)}(
        map(f -> getfield(d, f), CARRY_DAY))
    # In daily_carry_rotation's argument order.
    (; week_effect = src.week_effect, n_params = length(src.params_lower),
       gp_on = src.gp_on, gp_type = src.gp_type, estimate_r = src.estimate_r,
       gp_stationary = src.gp_stationary, gp_future_fixed = src.gp_future_fixed,
       seeding_time = src.seeding_time, gp_fixed_from = src.gp_fixed_from,
       n_delay_params = length(src.delay_params_lower),
       n_delay_np_est = length(src.delay_np_est_alpha),
       bp_prior_sd = src.bp_prior_sd, max_terms,
       day(src, "src_")..., day(dst, "dst_")...)
end

struct Day
    data
    built
    plan
    R
    sampler
end
function Day(data)
    plan = epinow2(; data...)
    built = build_kernel(plan)
    names = coordinate_names(built.layout)
    sampler = prepare_sampler(built, plan, zeros(length(names));
        backend = AutoEnzyme(; mode = Enzyme.Reverse))
    Day(data, built, plan, prepare_query(built, plan, (:R,)), sampler)
end
lp(day::Day, u) = sampler_value_and_gradient!(day.sampler, similar(u), u)[1]
function gradient(day::Day, u)
    g = similar(u)
    sampler_value_and_gradient!(day.sampler, g, u)
    g
end
R(day::Day, u) = day.R(u)

const ROTATION = prepare(daily_carry_rotation; want = (:carried, :log_new))
const RECENTRE = prepare(daily_carry_recentre; want = :recentred)

function carry(src::Day, dst::Day, u, z)
    inputs = carry_inputs(src.data, dst.data)
    carried, log_new = ROTATION(u, z, values(inputs)...)
    out = RECENTRE(carried, R(src, u), R(dst, carried), src.data.n_centre,
        src.data.week_effect, length(src.data.params_lower), src.data.gp_on,
        src.data.gp_type, dst.data.gp_M)
    (; point = out, rotated = carried, log_new, p0 = lp(src, u) + log_new)
end

function n_new(src, dst)
    l(d) = coordinate_layout_native(d)
    a, b = l(src), l(dst)
    (b[3] - a[3]) + (b[6] - a[6]) + (b[7] - a[7])
end
const LAYOUT = prepare(coordinate_layout; want = :lengths)
coordinate_layout_native(d) = LAYOUT(d.week_effect, length(d.params_lower),
    d.gp_on, d.gp_type, d.gp_M, d.estimate_r, d.bp_n,
    length(d.delay_params_lower), length(d.delay_np_est_alpha))
