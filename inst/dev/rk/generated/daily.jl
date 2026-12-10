# The daily update's model side: carrying a draw of EpiNow2's model of the
# first t days into the coordinates of the model of a later day, so that
# yesterday's draws can be reweighted for today. Requires primary.jl.
#
# A carry is three steps, each a kernel or an entry of the program:
# 1. `daily_carry_rotation`: every block of the unconstrained point copied by
#    name into the later day's layout, the GP coefficients carried by one
#    fixed orthogonal map `exp(G)` (the same for every draw), and the
#    coordinates the later day adds drawn from their prior: a basis
#    coefficient per day, a random-walk step per week, the walk's scale with
#    its first step. It returns the carried point and the log density of
#    the added coordinates.
# 2. The program's `R` at the source point (its own day's data) and at the
#    carried point (the later day's data).
# 3. `daily_carry_recentre`: upstream centres log R on the days seen, so a
#    later day moves log R on every earlier day. The step shifts the
#    unconstrained R_mean (log R_mean, the program declares it
#    `restricted(Flat(), 0, Inf)`) by the mean, over the source's days, of
#    the source's log R minus the carried point's. Log R on the source's
#    days is then the source's up to the GP's change of basis.
#
# The map has unit Jacobian: `exp(G)` is orthogonal and depends on no
# coordinate, and the shift moves one coordinate by a function of the
# others. The proposal's log density at the carried point is therefore the
# source day's log density at the source point plus the added coordinates'
# log density, exactly.

using AbstractFFTs: rfft, irfft

# The blocks of the estimate_infections program's unconstrained point, in the
# order `coordinate_names(built.layout)` lists them.
const COORDINATE_BLOCKS = (:day_of_week_simplex, :params, :eta, :R_mean,
    :initial_infections, :bp_sd, :bp_effects, :delay_params,
    :delay_np_est_raw)

# The length of each block of COORDINATE_BLOCKS for the program's data.
@kernel coordinate_layout(week_effect::Int64, n_params::Int64, gp_on::Bool,
    gp_type::Int64, gp_M::Int64, estimate_r::Int64, bp_n::Int64,
    n_delay_params::Int64, n_delay_np_est::Int64) = begin
    lengths = begin
        out = zeros(Int64, 9)
        out[1] = week_effect - 1
        out[2] = n_params
        out[3] = gp_on ? (gp_type == 1 ? 2 * gp_M : gp_M) : 0
        out[4] = estimate_r
        out[5] = estimate_r
        out[6] = bp_n > 0 ? 1 : 0
        out[7] = bp_n
        out[8] = n_delay_params
        out[9] = n_delay_np_est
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

# Step 1 of the carry. The point `unconstrained` is in the source day's
# layout; `new_normals` are standard normal draws for the coordinates the
# later day adds, in the order: basis coefficients, the walk's scale (when the
# source has no step), the walk's steps. Fields shared by both days come
# once; the day-dependent sizes come prefixed `src_` and `dst_`. NaN when the
# days do not fit (a smaller later day, or other lengths), or the model has
# no carry (periodic GP, or no R: estimate_r = 0).
@kernel daily_carry_rotation(unconstrained::AbstractVector{Float64},
    new_normals::AbstractVector{Float64}, week_effect::Int64,
    n_params::Int64, gp_on::Bool, gp_type::Int64, estimate_r::Int64,
    gp_stationary::Bool, gp_future_fixed::Bool, seeding_time::Int64,
    gp_fixed_from::Int64, n_delay_params::Int64, n_delay_np_est::Int64,
    bp_prior_sd::Float64, max_terms::Int64,
    src_gp_M::Int64, src_gp_L::Float64, src_n_time::Int64,
    src_n_centre::Int64, src_bp_n::Int64,
    dst_gp_M::Int64, dst_gp_L::Float64, dst_n_time::Int64,
    dst_n_centre::Int64, dst_bp_n::Int64) = begin
    src_layout = coordinate_layout(week_effect, n_params, gp_on, gp_type,
        src_gp_M, estimate_r, src_bp_n, n_delay_params, n_delay_np_est)
    dst_layout = coordinate_layout(week_effect, n_params, gp_on, gp_type,
        dst_gp_M, estimate_r, dst_bp_n, n_delay_params, n_delay_np_est)
    src_dimension = gp_noise_terms(gp_on, estimate_r, gp_stationary,
        gp_future_fixed, src_n_time, src_n_centre, seeding_time,
        gp_fixed_from)
    dst_dimension = gp_noise_terms(gp_on, estimate_r, gp_stationary,
        gp_future_fixed, dst_n_time, dst_n_centre, seeding_time,
        gp_fixed_from)
    generator = gp_shift_generator(src_dimension, src_gp_L, dst_dimension,
        dst_gp_L)
    # Whether the days fit: only the coefficients and the walk grow, the
    # point has the source's length and there is a draw per added
    # coordinate.
    fits = begin
        src_total = 0
        ok = estimate_r == 1 && (!gp_on || gp_type != 1)
        for b in 1:9
            src_total += src_layout[b]
            ok = ok && src_layout[b] <= dst_layout[b]
            if b != 3 && b != 6 && b != 7
                ok = ok && src_layout[b] == dst_layout[b]
            end
        end
        n_new = dst_layout[3] - src_layout[3] + dst_layout[6] -
            src_layout[6] + dst_layout[7] - src_layout[7]
        ok && length(unconstrained) == src_total &&
            length(new_normals) == n_new
    end
    src_eta_start = begin
        start = 1
        for b in 1:2
            start += src_layout[b]
        end
        start
    end
    padded_eta = begin
        out = zeros(dst_layout[3])
        if fits
            for j in 1:src_layout[3]
                out[j] = unconstrained[src_eta_start + j - 1]
            end
            for j in (src_layout[3] + 1):dst_layout[3]
                out[j] = new_normals[j - src_layout[3]]
            end
        end
        out
    end
    shifted_eta = gp_shift(padded_eta, generator[1], generator[2], max_terms)
    carried = begin
        dst_total = 0
        for b in 1:9
            dst_total += dst_layout[b]
        end
        out = zeros(dst_total)
        if fits
            src_at = 1
            dst_at = 1
            z_at = dst_layout[3] - src_layout[3] + 1
            for b in 1:9
                if b == 3
                    for j in 1:dst_layout[3]
                        out[dst_at + j - 1] = shifted_eta[j]
                    end
                elseif b == 6 && src_layout[6] < dst_layout[6]
                    # The walk's scale: half-normal(0, bp_prior_sd), on the
                    # log scale.
                    out[dst_at] = log(abs(bp_prior_sd * new_normals[z_at]))
                    z_at += 1
                elseif b == 7
                    for j in 1:src_layout[7]
                        out[dst_at + j - 1] = unconstrained[src_at + j - 1]
                    end
                    scale = exp(out[dst_at - 1])
                    for j in (src_layout[7] + 1):dst_layout[7]
                        out[dst_at + j - 1] = scale * new_normals[z_at]
                        z_at += 1
                    end
                else
                    for j in 1:dst_layout[b]
                        out[dst_at + j - 1] = unconstrained[src_at + j - 1]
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
    # The log density of the added coordinates at their values, given the
    # carried ones: standard normal coefficients, the half-normal scale in
    # its log coordinate, normal steps with the walk's scale.
    log_new = fits ? begin
        total = 0.0
        half_log_two_pi = 0.5 * log(2 * pi)
        n_eta_new = dst_layout[3] - src_layout[3]
        for j in 1:n_eta_new
            total += -0.5 * new_normals[j]^2 - half_log_two_pi
        end
        z_at = n_eta_new + 1
        if src_layout[6] < dst_layout[6]
            sd = abs(bp_prior_sd * new_normals[z_at])
            total += log(2.0) - 0.5 * (sd / bp_prior_sd)^2 -
                log(bp_prior_sd) - half_log_two_pi + log(sd)
            z_at += 1
        end
        if dst_layout[7] > src_layout[7]
            scale_at = 1
            for b in 1:5
                scale_at += dst_layout[b]
            end
            log_scale = carried[scale_at]
            z_offset = z_at - src_layout[7] - 1
            for j in (src_layout[7] + 1):dst_layout[7]
                total += -0.5 * new_normals[z_offset + j]^2 - half_log_two_pi -
                    log_scale
            end
        end
        total
    end : NaN
    return (carried, log_new)
end

# Step 3 of the carry: the carried point with its unconstrained R_mean shifted
# by the mean, over the source's n_centre days, of log src_R - log dst_R.
@kernel daily_carry_recentre(carried::AbstractVector{Float64},
    src_R::AbstractVector{Float64}, dst_R::AbstractVector{Float64},
    src_n_centre::Int64, week_effect::Int64, n_params::Int64, gp_on::Bool,
    gp_type::Int64, dst_gp_M::Int64) = begin
    recentred = begin
        shift = 0.0
        for i in 1:src_n_centre
            shift += log(src_R[i]) - log(dst_R[i])
        end
        shift /= src_n_centre
        position = week_effect + n_params +
            (gp_on ? (gp_type == 1 ? 2 * dst_gp_M : dst_gp_M) : 0)
        out = zeros(length(carried))
        for j in eachindex(carried)
            out[j] = carried[j]
        end
        out[position] += shift
        out
    end
    return recentred
end
