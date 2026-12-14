# The daily update's model side: carrying a draw of EpiNow2's model of the
# first t days into the coordinates of the model of a later day, so that
# yesterday's draws can be reweighted for today. The points are in the
# coordinates of the infections declaration of brm_models.jl, and each day is
# described by the model's own data for it.
#
# A carry is three steps, each a kernel or an entry of the program:
# 1. `daily_carry_rotation`: every block of the unconstrained point copied
#    into the later day's layout, the GP coefficients carried by one fixed
#    orthogonal map `exp(G)` (the same for every draw), and the coordinates
#    the later day adds drawn from their prior: a basis coefficient per day,
#    a standardised random-walk step per week, the walk's scale with its
#    first step. It returns the carried point and the log density of the
#    added coordinates.
# 2. The program's `R` at the source point (its own day's data) and at the
#    carried point (the later day's data).
# 3. `daily_carry_recentre`: upstream centres log R on the days seen, so a
#    later day moves log R on every earlier day. The step shifts log R0 by
#    the mean, over the source's days, of the source's log R minus the
#    carried point's. Log R on the source's days is then the source's up to
#    the GP's change of basis.
#
# `exp(G)` is orthogonal and depends on no coordinate, and the shift moves
# log R0 by a function of the other coordinates. With an R0 prior on
# (0, Inf) the model's coordinate is log R0, so the map has unit Jacobian.
# With other bounds the coordinate is another function of R0, and the third
# step returns the map's log Jacobian. The proposal's log density at the
# carried point is the source day's log density at the source point plus the
# added coordinates' log density minus that log Jacobian, exactly.

using AbstractFFTs: rfft, irfft

# The blocks of the infections program's unconstrained point, in the order
# `coordinate_names(built.layout)` lists them.
const COORDINATE_BLOCKS = (:day_of_week_simplex, :delay_params_free,
    :delay_params_pos, :delay_params_flat, :delay_params_bvn_z,
    :delay_np_est_raw, :params, :R0, :initial_infections, :bp_sd, :gp_noise,
    :bp_raw)

# The length of each block of COORDINATE_BLOCKS for one day's data.
@kernel coordinate_layout(week_effect::Int64, delay_params_free_length::Int64,
    delay_params_pos_length::Int64, delay_params_flat_length::Int64,
    delay_params_bvn_z_length::Int64, delay_np_est_raw_length::Int64,
    params_length::Int64, n_rt::Int64, n_bp_sd::Int64, bp_n::Int64,
    gp_on::Bool, gp_type::Int64, gp_M::Int64) = begin
    lengths = begin
        out = zeros(Int64, 12)
        out[1] = week_effect - 1
        out[2] = delay_params_free_length
        out[3] = delay_params_pos_length
        out[4] = delay_params_flat_length
        out[5] = delay_params_bvn_z_length
        out[6] = delay_np_est_raw_length
        out[7] = params_length
        out[8] = n_rt
        out[9] = n_rt
        out[10] = n_bp_sd
        out[11] = gp_on ? (gp_type == 1 ? 2 * gp_M : gp_M) : 0
        out[12] = n_bp_sd * bp_n
        out
    end
    return lengths
end

# The generator `G = alpha D + beta X` of the change of basis from one day's
# GP to another's. gp_basis_table lays the sines on the interval of days
# [a, a + W], a = (n + 1) / 2 - L (n - 1) / 2 and W = L (n - 1) for n noise
# terms and boundary factor L, as phi_j(t) = sin(j pi (t - a) / W) / sqrt(L).
# For the affine map from the source's interval coordinates to the later
# day's, lambda = W0 / W1 and mu = (a0 - a1) / W1: alpha = -mu with beta = 0
# when the width is kept, else alpha = log(lambda) mu / (1 - lambda) and
# beta = -log(lambda).
@kernel gp_shift_generator(n0::Int64, L0::Float64, n1::Int64,
    L1::Float64) = begin
    generator = begin
        out = zeros(2)
        if n0 > 1 && n1 > 1 && L0 > 0.0 && L1 > 0.0
            a0 = (n0 + 1) / 2 - L0 * (n0 - 1) / 2
            a1 = (n1 + 1) / 2 - L1 * (n1 - 1) / 2
            lambda = (L0 * (n0 - 1)) / (L1 * (n1 - 1))
            mu = (a0 - a1) / (L1 * (n1 - 1))
            if abs(lambda - 1) < 1e-12
                out[1] = -mu
            else
                kappa = log(lambda)
                out[1] = kappa * mu / (1 - lambda)
                out[2] = -kappa
            end
        end
        out
    end
    return generator
end

# c_j = sum_k b_k (K(j - k) + K(j + k)) for j, k = 1..M, with K(m) = 1 / m
# (only odd m when `odd`) and K(0) = 0: one linear convolution of b,
# mirrored to -M..M, with K on -2M..2M, by real FFTs of length N >= 6M + 1.
@kernel cauchy_convolution(b::AbstractVector{Float64}, odd::Bool) = begin
    convolved = begin
        M = length(b)
        N = 6 * M + 2
        signal = zeros(N)
        for k in 1:M
            signal[M + 1 + k] = b[k]
            signal[M + 1 - k] = b[k]
        end
        kernel = zeros(N)
        for m in 1:(2 * M)
            value = (odd && iseven(m)) ? 0.0 : 1.0 / m
            kernel[2 * M + 1 + m] = value
            kernel[2 * M + 1 - m] = -value
        end
        full = irfft(rfft(signal) .* rfft(kernel), N)
        out = zeros(M)
        for j in 1:M
            out[j] = full[3 * M + 1 + j]
        end
        out
    end
    return convolved
end

# exp(G) v, with (D v)_j = 2 sum_{j + k odd} k v_k (1 / (j - k) + 1 / (j + k))
# and (X v)_j = v_j / 2 - (-1)^j sum_k (-1)^k k v_k (1 / (j - k) +
# 1 / (j + k)), the 1 / (j - k) term left out at k = j. G is antisymmetric,
# so exp(G) is orthogonal. The Taylor series is summed until a term is below
# 1e-17 of the largest entry of v; a series that has not converged in
# `max_terms` terms gives NaN.
@kernel gp_shift(v::AbstractVector{Float64}, alpha::Float64, beta::Float64,
    max_terms::Int64) = begin
    shifted = begin
        M = length(v)
        out = zeros(M)
        term = zeros(M)
        scale = 0.0
        for j in 1:M
            out[j] = v[j]
            term[j] = v[j]
            scale = max(scale, abs(v[j]))
        end
        converged = scale == 0.0
        for p in 1:max_terms
            if !converged
                weighted = zeros(M)
                signed = zeros(M)
                for k in 1:M
                    weighted[k] = k * term[k]
                    signed[k] = (isodd(k) ? -k : k) * term[k]
                end
                odd_part = cauchy_convolution(weighted, true)
                all_part = cauchy_convolution(signed, false)
                largest = 0.0
                for j in 1:M
                    g = 2 * alpha * odd_part[j] +
                        beta * (0.5 * term[j] -
                                (isodd(j) ? -1.0 : 1.0) * all_part[j])
                    term[j] = g / p
                    out[j] += term[j]
                    largest = max(largest, abs(term[j]))
                end
                converged = largest < 1e-17 * scale
            end
        end
        if !converged
            for j in 1:M
                out[j] = NaN
            end
        end
        out
    end
    return shifted
end

# Step 1 of the carry. `src_layout` and `dst_layout` are the two days'
# `coordinate_layout`, `gp_dim` the number of days each day's GP covers.
# `new_normals` are standard normal draws for the coordinates the later day
# adds, in the order: basis coefficients, the walk's scale (when the source
# has no step), the walk's steps. NaN when the days do not fit (a smaller
# later day, or other lengths), or the model has no carry (periodic GP, or no
# R: estimate_r = 0).
@kernel daily_carry_rotation(unconstrained::AbstractVector{Float64},
    new_normals::AbstractVector{Float64}, src_layout::AbstractVector{Int64},
    dst_layout::AbstractVector{Int64}, gp_on::Bool, gp_type::Int64,
    bp_prior_sd::Float64, max_terms::Int64, src_gp_dim::Int64,
    src_gp_L::Float64, dst_gp_dim::Int64, dst_gp_L::Float64) = begin
    generator = gp_shift_generator(src_gp_dim, src_gp_L, dst_gp_dim, dst_gp_L)
    # Whether the days fit: only the walk's scale, the coefficients and the
    # walk's steps grow, the point has the source's length and there is a
    # draw per added coordinate.
    fits = begin
        ok = length(src_layout) == 12 && length(dst_layout) == 12
        if ok
            ok = src_layout[8] == 1 && (!gp_on || gp_type != 1)
            src_total = 0
            n_new = 0
            for b in 1:12
                src_total += src_layout[b]
                added = dst_layout[b] - src_layout[b]
                n_new += added
                ok = ok && added >= 0 && (b >= 10 || added == 0)
            end
            ok = ok && length(unconstrained) == src_total &&
                length(new_normals) == n_new
        end
        ok
    end
    src_eta_start = begin
        start = 1
        if fits
            for b in 1:10
                start += src_layout[b]
            end
        end
        start
    end
    padded_eta = begin
        out = zeros(fits ? dst_layout[11] : 0)
        if fits
            for j in 1:src_layout[11]
                out[j] = unconstrained[src_eta_start + j - 1]
            end
            for j in (src_layout[11] + 1):dst_layout[11]
                out[j] = new_normals[j - src_layout[11]]
            end
        end
        out
    end
    shifted_eta = gp_shift(padded_eta, generator[1], generator[2], max_terms)
    carried = begin
        dst_total = 0
        for b in 1:length(dst_layout)
            dst_total += dst_layout[b]
        end
        out = zeros(dst_total)
        if fits
            src_at = 1
            dst_at = 1
            z_at = dst_layout[11] - src_layout[11] + 1
            for b in 1:12
                if b == 11
                    for j in 1:dst_layout[11]
                        out[dst_at + j - 1] = shifted_eta[j]
                    end
                else
                    for j in 1:src_layout[b]
                        out[dst_at + j - 1] = unconstrained[src_at + j - 1]
                    end
                    if b == 10 && src_layout[10] < dst_layout[10]
                        # The walk's scale: half-normal(0, bp_prior_sd), on
                        # the log scale.
                        out[dst_at] = log(abs(bp_prior_sd * new_normals[z_at]))
                        z_at += 1
                    elseif b == 12
                        for j in (src_layout[12] + 1):dst_layout[12]
                            out[dst_at + j - 1] = new_normals[z_at]
                            z_at += 1
                        end
                    end
                end
                src_at += src_layout[b]
                dst_at += dst_layout[b]
            end
        else
            for j in 1:dst_total
                out[j] = NaN
            end
        end
        out
    end
    # The log density of the added coordinates: standard normal coefficients
    # and steps, and the half-normal scale in its log coordinate.
    log_new = fits ? begin
        total = 0.0
        half_log_two_pi = 0.5 * log(2 * pi)
        for j in 1:length(new_normals)
            total += -0.5 * new_normals[j]^2 - half_log_two_pi
        end
        if src_layout[10] < dst_layout[10]
            # A half-normal's density is twice the normal's, and the scale's
            # log coordinate multiplies it by the scale over bp_prior_sd.
            total += log(2.0) +
                log(abs(new_normals[dst_layout[11] - src_layout[11] + 1]))
        end
        total
    end : NaN
    return (carried, log_new)
end

# R0 and the log of its derivative at the model's coordinate `v`, for a prior
# on (lower, upper).
@kernel bounded_value(v::Float64, lower::Float64, upper::Float64) = begin
    value_and_slope = begin
        out = zeros(2)
        if isfinite(lower) && isfinite(upper)
            p = 1 / (1 + exp(-v))
            out[1] = lower + (upper - lower) * p
            out[2] = log(upper - lower) - log1p(exp(-v)) - log1p(exp(v))
        elseif isfinite(lower)
            out[1] = lower + exp(v)
            out[2] = v
        elseif isfinite(upper)
            out[1] = upper - exp(v)
            out[2] = v
        else
            out[1] = v
        end
        out
    end
    return value_and_slope
end

# Step 3 of the carry: the carried point with log R0 shifted by the mean, over
# the source's n_centre days, of log src_R - log dst_R, and the log Jacobian
# of that shift in the model's coordinate. Both are NaN when the shifted R0
# is outside the prior's bounds: today's model gives such a draw no weight.
@kernel daily_carry_recentre(carried::AbstractVector{Float64},
    src_R::AbstractVector{Float64}, dst_R::AbstractVector{Float64},
    src_n_centre::Int64, dst_layout::AbstractVector{Int64},
    rt_prior_lower::Float64, rt_prior_upper::Float64) = begin
    shift = begin
        total = 0.0
        for i in 1:src_n_centre
            total += log(src_R[i]) - log(dst_R[i])
        end
        total / src_n_centre
    end
    position = begin
        at = 1
        for b in 1:7
            at += dst_layout[b]
        end
        at
    end
    coordinate = begin
        v = carried[position]
        out = v + shift
        # With an R0 prior on (0, Inf) the coordinate is log R0 itself.
        if !(rt_prior_lower == 0.0 && rt_prior_upper == Inf)
            before = bounded_value(v, rt_prior_lower, rt_prior_upper)
            value = before[1] * exp(shift)
            inside = value > rt_prior_lower && value < rt_prior_upper
            if !inside
                out = NaN
            elseif isfinite(rt_prior_lower) && isfinite(rt_prior_upper)
                out = log((value - rt_prior_lower) / (rt_prior_upper - value))
            elseif isfinite(rt_prior_lower)
                out = log(value - rt_prior_lower)
            elseif isfinite(rt_prior_upper)
                out = log(rt_prior_upper - value)
            else
                out = value
            end
        end
        out
    end
    log_jacobian = begin
        out = 0.0
        if !(rt_prior_lower == 0.0 && rt_prior_upper == Inf)
            before = bounded_value(carried[position], rt_prior_lower,
                rt_prior_upper)
            after = bounded_value(coordinate, rt_prior_lower, rt_prior_upper)
            out = shift + before[2] - after[2]
        end
        out
    end
    recentred = begin
        out = zeros(length(carried))
        for j in eachindex(carried)
            out[j] = carried[j]
        end
        out[position] = coordinate
        out
    end
    return (recentred, log_jacobian)
end
