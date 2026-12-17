# EpiNow2's `estimate_infections`, `estimate_secondary` and
# `estimate_truncation` models expressed as composable `@brm` declarations on BayesianRegressionModels.jl's ReactiveKernels
# backend (`RKBRMI`) and its `EpiRenewal` epi layer.
#
# Ownership boundary (decision `1rqnm9m`, todo `1rcyvjn`):
# - BayesianRegressionModels supplies the statistical terms and laws:
#   `hsgp` (Matérn 1/2/3/2/5/2, exp-quad, periodic, chosen from data by `cov_by`
#   and switched off by `k = 0`, with `c=` or explicit `domain=`),
#   `rw(bp_week)` (weekly breakpoints), `Dirichlet(week_effect, 1.0)` (day-of-week
#   share), `censored_pmf` (primary-censored daily delay PMFs with optional shift),
#   `family_by` (data-chosen prior and observation families), `restricted`, and
#   `weighted`.
# - `EpiRenewal` supplies reporting delay convolution (`delay(pmf, I, past)`)
#   and the renewal equation (`renewal(gen_pmf, R, past)`). EpiNow2's
#   susceptible depletion is the rule passed to it as `infect`.
# - EpiNow2 keeps its own domain helpers via BRM's `_rk_callable_source!` hook:
#   delay-type composition, nonparametric Dirichlet-via-Gamma combining, Form-2
#   correlated bivariate normal log-delay parameterization, truncation,
#   accumulation, converged Newton `R_to_r` + seeding, back-calculation
#   (`estimate_r = 0`), secondary report dynamics, and Rt / growth-rate
#   post-processing.
#
# Derived from EpiNow2 main `5f089a4d` (`636d4b43` for `estimate_secondary`,
# `ceaa91dd` for `estimate_truncation`), MIT EpiForecasts; `epinow2_growth_rate`
# carries Apache-2.0 CDCgov provenance.

using BayesianRegressionModels
using BayesianRegressionModels: censored_pmf
import BayesianRegressionModels: _rk_callable_source!
using EpiRenewal
using Distributions
using ReactiveKernels
using ReactiveKernelsDistributionKernels.DistributionKernelSources:
    lognormal, gamma, weibull

# ── EpiNow2 domain helper markers (registered as RK graphs via _rk_callable_source!) ──

function epinow2_pick_param end
function epinow2_assemble_params end
function epinow2_assemble_delay_params end
function epinow2_delay_components end
function epinow2_composed_pmf end
function epinow2_generation_pmf end
function epinow2_sampled_generation_pmf end
function epinow2_truncation_rev_cmf end
function epinow2_scale_reports end
function epinow2_secondary_reports end
function epinow2_observed_reports end
function epinow2_rt_delta end
function epinow2_growth_rate end
function epinow2_seeded_past end
function epinow2_seeded_past_patches end
function epinow2_backcalc_infections end
function epinow2_cori_rt end
function epinow2_growth_rates end

function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_pick_param))
    push!(definitions, :(ReactiveKernels.@kernel $entry(params::AbstractVector{Float64},
            id::Int64, fallback::Float64) = begin
        val = id > 0 ? params[id] : fallback
        return val
    end))
    :done
end

function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_assemble_params))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            p_ln::AbstractVector{Float64}, p_gm::AbstractVector{Float64},
            p_nm::AbstractVector{Float64},
            ln_pos::AbstractVector{Int64}, gm_pos::AbstractVector{Int64},
            nm_pos::AbstractVector{Int64}, n_params::Int64) = begin
        out = begin
            v = zeros(n_params)
            for i in eachindex(ln_pos)
                v[ln_pos[i]] = p_ln[i]
            end
            for i in eachindex(gm_pos)
                v[gm_pos[i]] = p_gm[i]
            end
            for i in eachindex(nm_pos)
                v[nm_pos[i]] = p_nm[i]
            end
            v
        end
        return out
    end))
    :done
end

function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_assemble_delay_params))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            dp_free::AbstractVector{Float64}, dp_pos::AbstractVector{Float64},
            dp_flat::AbstractVector{Float64}, dp_bvn_z::AbstractVector{Float64},
            free_pos::AbstractVector{Int64}, pos_pos::AbstractVector{Int64},
            flat_pos::AbstractVector{Int64}, bvn_pos::AbstractVector{Int64},
            bvn_mean::AbstractVector{Float64}, bvn_s1::AbstractVector{Float64},
            bvn_s2::AbstractVector{Float64}, bvn_rho::AbstractVector{Float64},
            n_dp::Int64) = begin
        out = begin
            v = zeros(n_dp)
            for i in eachindex(free_pos)
                v[free_pos[i]] = dp_free[i]
            end
            for i in eachindex(pos_pos)
                v[pos_pos[i]] = dp_pos[i]
            end
            for i in eachindex(flat_pos)
                v[flat_pos[i]] = dp_flat[i]
            end
            for k in eachindex(bvn_rho)
                i1 = 2 * k - 1
                i2 = 2 * k
                z1 = dp_bvn_z[i1]
                z2 = dp_bvn_z[i2]
                rho = bvn_rho[k]
                log_a = bvn_mean[i1] + bvn_s1[k] * z1
                log_b = bvn_mean[i2] + bvn_s2[k] * (rho * z1 + sqrt(1.0 - rho * rho) * z2)
                v[bvn_pos[i1]] = exp(log_a)
                v[bvn_pos[i2]] = exp(log_b)
            end
            v
        end
        return out
    end))
    :done
end

# Parametric delay PMFs via BRM's `censored_pmf` + nonparametric combining,
# concatenated into one component vector as upstream `get_delay_rev_pmf` indexes.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_delay_components))
    cpmf = Symbol(entry, :_censored_pmf)
    ln_src = Symbol(entry, :_lognormal)
    gm_src = Symbol(entry, :_gamma)
    wb_src = Symbol(entry, :_weibull)
    push!(bindings, cpmf => censored_pmf, ln_src => lognormal,
        gm_src => gamma, wb_src => weibull)
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            delay_params::AbstractVector{Float64},
            delay_max::AbstractVector{Int64},
            delay_dist::AbstractVector{Int64},
            delay_params_groups::AbstractVector{Int64},
            delay_shift::AbstractVector{Int64},
            delay_np_pmf::AbstractVector{Float64},
            delay_np_est_groups::AbstractVector{Int64},
            delay_np_est_pos::AbstractVector{Int64},
            delay_np_est_raw::AbstractVector{Float64},
            n_np_values::Int64) = begin
        # Data-only layout metadata (hoisted to prepare_data for static JAX shapes).
        n_comp = begin
            p_len = 0
            for d in eachindex(delay_max)
                p_len += delay_max[d] + 1
            end
            n_np_values + p_len
        end
        p_offsets = begin
            offs = zeros(Int64, length(delay_max))
            acc = n_np_values
            for d in eachindex(delay_max)
                offs[d] = acc
                acc += delay_max[d] + 1
            end
            offs
        end
        np_est_starts = begin
            n_est = length(delay_np_est_groups) - 1
            s = zeros(Int64, n_est)
            for i in 1:n_est
                s[i] = delay_np_est_groups[i]
            end
            s
        end
        np_est_stops = begin
            n_est = length(delay_np_est_groups) - 1
            e = zeros(Int64, n_est)
            for i in 1:n_est
                e[i] = delay_np_est_groups[i + 1] - 1
            end
            e
        end
        components = begin
            out = zeros(n_comp)
            # Copy nonparametric PMFs, overwriting estimated segments (Dirichlet via Gamma(alpha, 1)).
            np_use = zeros(length(delay_np_pmf))
            for k in eachindex(delay_np_pmf)
                np_use[k] = delay_np_pmf[k]
            end
            for i in eachindex(np_est_starts)
                seg_sum = 0.0
                for j in np_est_starts[i]:np_est_stops[i]
                    seg_sum += delay_np_est_raw[j]
                end
                for j in np_est_starts[i]:np_est_stops[i]
                    np_use[delay_np_est_pos[j]] = delay_np_est_raw[j] / seg_sum
                end
            end
            for k in 1:n_np_values
                out[k] = np_use[k]
            end
            for d in eachindex(delay_max)
                n = delay_max[d] + 1
                a = delay_params[delay_params_groups[d]]
                b = delay_params[delay_params_groups[d] + 1]
                a_pos = a > 0.0 ? a : 1.0
                b_pos = b > 0.0 ? b : 1.0
                sh = d <= length(delay_shift) ? delay_shift[d] : 0
                masses = if delay_dist[d] == 1
                    $cpmf($ln_src(a, b_pos); D = n, shift = sh)
                elseif delay_dist[d] == 2
                    $cpmf($gm_src(a_pos, b_pos); D = n, shift = sh)
                elseif delay_dist[d] == 3
                    $cpmf($wb_src(a_pos, b_pos); D = n, shift = sh)
                else
                    fill(NaN, n)
                end
                off = p_offsets[d]
                for day in 1:n
                    out[off + day] = masses[day]
                end
            end
            out
        end
        return components
    end))
    :done
end

# Shared top-level data-only layout + convolution statements spliced directly into
# `epinow2_composed_pmf`, `epinow2_generation_pmf`, `epinow2_sampled_generation_pmf`,
# and `epinow2_truncation_rev_cmf` so RK hoists all shape/offset recipes to `prepare_data`
# (giving static JAX shapes with zero duplication).
function _epinow2_compose_stmts(comp_sym::Symbol, out_sym::Symbol; empty_identity::Bool = false)
    zero_len = empty_identity ? 1 : 0
    quote
        out_len = if delay_id == 0
            $zero_len
        else
            first_c = delay_types_groups[delay_id]
            last_c = delay_types_groups[delay_id + 1] - 1
            len = 1
            for c in first_c:last_c
                id = delay_types_id[c]
                m = delay_types_p[c] != 0 ? (delay_max[id] + 1) :
                    (delay_np_pmf_groups[id + 1] - delay_np_pmf_groups[id])
                len += m - 1
            end
            len
        end
        comp_starts = if delay_id == 0
            zeros(Int64, 0)
        else
            first_c = delay_types_groups[delay_id]
            last_c = delay_types_groups[delay_id + 1] - 1
            nc = last_c - first_c + 1
            starts = zeros(Int64, nc)
            for k in 1:nc
                c = first_c + k - 1
                id = delay_types_id[c]
                if delay_types_p[c] != 0
                    st = n_np_values + 1
                    for e in 1:(id - 1)
                        st += delay_max[e] + 1
                    end
                    starts[k] = st
                else
                    starts[k] = delay_np_pmf_groups[id]
                end
            end
            starts
        end
        comp_lens = if delay_id == 0
            zeros(Int64, 0)
        else
            first_c = delay_types_groups[delay_id]
            last_c = delay_types_groups[delay_id + 1] - 1
            nc = last_c - first_c + 1
            lens = zeros(Int64, nc)
            for k in 1:nc
                c = first_c + k - 1
                id = delay_types_id[c]
                lens[k] = delay_types_p[c] != 0 ? (delay_max[id] + 1) :
                    (delay_np_pmf_groups[id + 1] - delay_np_pmf_groups[id])
            end
            lens
        end
        comp_prev_n = begin
            nc = length(comp_lens)
            prev_n = zeros(Int64, nc)
            acc = 0
            for k in 1:nc
                prev_n[k] = acc
                acc = acc == 0 ? comp_lens[k] : acc + comp_lens[k] - 1
            end
            prev_n
        end
        $out_sym = begin
            out = zeros(out_len)
            if delay_id == 0
                $(empty_identity ? :(out[1] = 1.0) : :nothing)
            else
                previous = zeros(out_len)
                for k in eachindex(comp_lens)
                    start = comp_starts[k]
                    m = comp_lens[k]
                    n = comp_prev_n[k]
                    if n == 0
                        for j in 1:m
                            out[j] = $comp_sym[start + j - 1]
                        end
                    else
                        for i in 1:n
                            previous[i] = out[i]
                        end
                        for i in 1:out_len
                            out[i] = 0.0
                        end
                        for i in 1:n
                            for j in 1:m
                                out[i + j - 1] += previous[i] * $comp_sym[start + j - 1]
                            end
                        end
                    end
                end
            end
            out
        end
    end
end

# Forward composed PMF for `EpiRenewal.delay`: returns `[1.0]` when `delay_id == 0`
# (no delay => identity convolution `Y[t] = 1.0 * I[t]`).
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_composed_pmf))
    compose = _epinow2_compose_stmts(:component_pmf, :pmf; empty_identity = true)
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            component_pmf::AbstractVector{Float64},
            n_np_values::Int64,
            delay_np_pmf_groups::AbstractVector{Int64},
            delay_max::AbstractVector{Int64},
            delay_types_groups::AbstractVector{Int64},
            delay_types_id::AbstractVector{Int64},
            delay_types_p::AbstractVector{Int64},
            delay_id::Int64) = begin
        $(compose.args...)
        return pmf
    end))
    :done
end

# Forward generation-time PMF for `EpiRenewal.renewal(gen_pmf, R, past)`:
# lag 0 dropped, lags 1..G renormalised so `gen_pmf[s]` is lag `s >= 1`.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_generation_pmf))
    compose = _epinow2_compose_stmts(:component_pmf, :raw; empty_identity = false)
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            component_pmf::AbstractVector{Float64},
            n_np_values::Int64,
            delay_np_pmf_groups::AbstractVector{Int64},
            delay_max::AbstractVector{Int64},
            delay_types_groups::AbstractVector{Int64},
            delay_types_id::AbstractVector{Int64},
            delay_types_p::AbstractVector{Int64},
            delay_id::Int64) = begin
        $(compose.args...)
        gen_len = max(out_len - 1, 0)
        gen = begin
            mass = 0.0
            for k in 2:out_len
                mass += raw[k]
            end
            g = zeros(gen_len)
            for s in 1:gen_len
                g[s] = raw[s + 1] / mass
            end
            g
        end
        return gen
    end))
    :done
end

# Forward generation-time PMF for back-calculation (`estimate_r == 0`) generated quantities:
# reads nonparametric segments from `component_pmf[1:n_np_values]` and rebuilds parametric
# segments at `delay_params_sample` using BRM's `censored_pmf`.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_sampled_generation_pmf))
    cpmf = Symbol(entry, :_censored_pmf)
    ln_src = Symbol(entry, :_lognormal)
    gm_src = Symbol(entry, :_gamma)
    wb_src = Symbol(entry, :_weibull)
    push!(bindings, cpmf => censored_pmf, ln_src => lognormal,
        gm_src => gamma, wb_src => weibull)
    compose = _epinow2_compose_stmts(:sampled_comp, :raw; empty_identity = false)
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            component_pmf::AbstractVector{Float64},
            n_np_values::Int64,
            delay_params_sample::AbstractVector{Float64},
            delay_max::AbstractVector{Int64},
            delay_dist::AbstractVector{Int64},
            delay_params_groups::AbstractVector{Int64},
            delay_shift::AbstractVector{Int64},
            delay_np_pmf_groups::AbstractVector{Int64},
            delay_types_groups::AbstractVector{Int64},
            delay_types_id::AbstractVector{Int64},
            delay_types_p::AbstractVector{Int64},
            delay_id::Int64) = begin
        n_comp = begin
            p_len = 0
            for d in eachindex(delay_max)
                p_len += delay_max[d] + 1
            end
            n_np_values + p_len
        end
        p_offsets = begin
            offs = zeros(Int64, length(delay_max))
            acc = n_np_values
            for d in eachindex(delay_max)
                offs[d] = acc
                acc += delay_max[d] + 1
            end
            offs
        end
        # Without a generation time (`delay_id == 0`) there need be no sample.
        n_sampled = delay_id == 0 ? 0 : length(delay_max)
        sampled_comp = begin
            out = zeros(n_comp)
            for k in 1:n_np_values
                out[k] = component_pmf[k]
            end
            for d in 1:n_sampled
                n = delay_max[d] + 1
                a = delay_params_sample[delay_params_groups[d]]
                b = delay_params_sample[delay_params_groups[d] + 1]
                a_pos = a > 0.0 ? a : 1.0
                b_pos = b > 0.0 ? b : 1.0
                sh = d <= length(delay_shift) ? delay_shift[d] : 0
                masses = if delay_dist[d] == 1
                    $cpmf($ln_src(a, b_pos); D = n, shift = sh)
                elseif delay_dist[d] == 2
                    $cpmf($gm_src(a_pos, b_pos); D = n, shift = sh)
                elseif delay_dist[d] == 3
                    $cpmf($wb_src(a_pos, b_pos); D = n, shift = sh)
                else
                    fill(NaN, n)
                end
                off = p_offsets[d]
                for day in 1:n
                    out[off + day] = masses[day]
                end
            end
            out
        end
        $(compose.args...)
        gen_len = max(out_len - 1, 0)
        gen = begin
            mass = 0.0
            for k in 2:out_len
                mass += raw[k]
            end
            g = zeros(gen_len)
            for s in 1:gen_len
                g[s] = raw[s + 1] / mass
            end
            g
        end
        return gen
    end))
    :done
end

# Reversed cumulative truncation PMF (upstream `get_delay_rev_pmf(..., cumulative = 1)`).
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_truncation_rev_cmf))
    compose = _epinow2_compose_stmts(:component_pmf, :pmf; empty_identity = false)
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            component_pmf::AbstractVector{Float64},
            n_np_values::Int64,
            delay_np_pmf_groups::AbstractVector{Int64},
            delay_max::AbstractVector{Int64},
            delay_types_groups::AbstractVector{Int64},
            delay_types_id::AbstractVector{Int64},
            delay_types_p::AbstractVector{Int64},
            delay_id::Int64) = begin
        $(compose.args...)
        cmf = begin
            out = zeros(out_len)
            running = 0.0
            for k in 1:out_len
                running += pmf[k]
                out[out_len - k + 1] = running
            end
            out
        end
        return cmf
    end))
    :done
end

function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_scale_reports))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            reports::AbstractVector{Float64}, obs_scale::Bool,
            fraction::Float64) = begin
        scaled = begin
            out = zeros(length(reports))
            for day in eachindex(out)
                out[day] = obs_scale ? reports[day] * fraction : reports[day]
            end
            out
        end
        return scaled
    end))
    :done
end

function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_secondary_reports))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            scaled::AbstractVector{Float64},
            convolved::AbstractVector{Float64},
            obs::AbstractVector{Int64},
            cumulative::Bool, historic::Bool, primary_hist_additive::Bool,
            current::Bool, primary_current_additive::Bool,
            predict::Int64) = begin
        secondary = begin
            out = zeros(length(scaled))
            for i in eachindex(out)
                if cumulative && i > 1
                    out[i] = i > predict ? out[i - 1] : 1.0 * obs[i - 1]
                end
                if historic
                    if primary_hist_additive
                        out[i] = out[i] + convolved[i]
                    else
                        remaining = out[i] - convolved[i]
                        out[i] = remaining > 0 ? remaining : 0.0
                    end
                end
                if current
                    if primary_current_additive
                        out[i] = out[i] + scaled[i]
                    else
                        out[i] = out[i] - scaled[i]
                    end
                end
                out[i] = 1e-6 + out[i]
            end
            out
        end
        return secondary
    end))
    :done
end

function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_observed_reports))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            reports::AbstractVector{Float64}, n_centre::Int64,
            truncation_rev_cmf::AbstractVector{Float64},
            any_accumulate::Bool, accumulate::AbstractVector{Int64}) = begin
        observed = begin
            out = zeros(n_centre)
            for day in 1:n_centre
                out[day] = reports[day]
            end
            joint = min(n_centre, length(truncation_rev_cmf))
            for j in 1:joint
                out[n_centre - joint + j] = out[n_centre - joint + j] *
                    truncation_rev_cmf[length(truncation_rev_cmf) - joint + j]
            end
            if any_accumulate
                for i in 1:(n_centre - 1)
                    if accumulate[i] != 0
                        out[i + 1] = out[i + 1] + out[i]
                    end
                end
            end
            out
        end
        return observed
    end))
    :done
end

# Upstream update_Rt's centred breakpoint + GP delta (before adding log(R_mean)):
# stationary GP holds its last value without centring; non-stationary GP cumulates
# increments from 0 and centres over 1:n_centre; breakpoints (`bp_raw`, zero when
# `bp_n == 0`) always centre over 1:n_centre.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_rt_delta))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            bp_raw::AbstractVector{Float64},
            gp_noise::AbstractVector{Float64},
            gp_stationary::Bool, n_time::Int64, n_centre::Int64) = begin
        delta = begin
            gp_path = zeros(n_time)
            if length(gp_noise) > 0
                if gp_stationary
                    for t in 1:n_time
                        gp_path[t] = gp_noise[min(t, length(gp_noise))]
                    end
                else
                    level = 0.0
                    for t in 2:n_time
                        if t - 1 <= length(gp_noise)
                            level += gp_noise[t - 1]
                        end
                        gp_path[t] = level
                    end
                end
            end
            bp_total = 0.0
            for t in 1:n_centre
                bp_total += bp_raw[t]
            end
            centre = n_centre > 0 ? bp_total / n_centre : 0.0
            if !gp_stationary && n_centre > 0
                gp_total = 0.0
                for t in 1:n_centre
                    gp_total += gp_path[t]
                end
                centre += gp_total / n_centre
            end
            out = zeros(n_time)
            for t in 1:n_time
                out[t] = bp_raw[t] + gp_path[t] - centre
            end
            out
        end
        return delta
    end))
    :done
end

# Upstream R_to_r (Apache-2.0 CDCgov): converged Newton on forward `gen_pmf[1:G]`.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_growth_rate))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            reproduction_number::Float64,
            gen_pmf::AbstractVector{Float64},
            growth_tolerance::Float64,
            growth_max_steps::Int64) = begin
        r = begin
            mean_gt = 0.0
            for s in eachindex(gen_pmf)
                mean_gt += gen_pmf[s] * s
            end
            # No generation time (no Rt path): no growth to solve for.
            active = length(gen_pmf) > 0
            r = active ? max((reproduction_number - 1.0) /
                (reproduction_number * mean_gt), -1.0) : 0.0
            step = active ? growth_tolerance + 1.0 : 0.0
            for _ in 1:growth_max_steps
                if abs(step) > growth_tolerance
                    s0 = 0.0
                    s1 = 0.0
                    for s in eachindex(gen_pmf)
                        term = gen_pmf[s] * exp(-r * s)
                        s0 += term
                        s1 += term * s
                    end
                    step = (reproduction_number * s0 - 1.0) / (-reproduction_number * s1)
                    r -= step
                end
            end
            r
        end
        return r
    end))
    :done
end

# Upstream initial seeding vector `past[1:seeding_time]` for `EpiRenewal.renewal` and `delay`.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_seeded_past))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            initial_infections::Float64, growth::Float64,
            seeding_time::Int64, obs_scale::Bool,
            fraction::Float64, initial_as_scale::Bool) = begin
        past = begin
            first_seed = if initial_as_scale
                seed = exp(initial_infections - growth * seeding_time)
                obs_scale ? seed / fraction : seed
            else
                exp(initial_infections)
            end
            out = zeros(seeding_time)
            if seeding_time >= 1
                out[1] = first_seed
                for t in 2:seeding_time
                    out[t] = out[t - 1] * exp(growth)
                end
            end
            out
        end
        return past
    end))
    :done
end

# Multi-zone seeding matrix `past::H × P` for `EpiRenewal.renewal(gen_pmf, R, past)`
# and `EpiRenewal.delay(pmf, I, past)` using EpiNow2's converged Newton `R_to_r` per zone.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_seeded_past_patches))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            initial_infections::AbstractVector{Float64},
            R0::AbstractVector{Float64},
            gen_pmf::AbstractVector{Float64},
            seeding_time::Int64, obs_scale::Bool,
            fraction::Float64, initial_as_scale::Bool,
            growth_tolerance::Float64, growth_max_steps::Int64) = begin
        P = length(initial_infections)
        H = seeding_time
        HP = H * P
        flat = begin
            mean_gt = 0.0
            for s in eachindex(gen_pmf)
                mean_gt += gen_pmf[s] * s
            end
            out = zeros(HP)
            for g in 1:P
                reproduction_number = R0[g]
                r = max((reproduction_number - 1.0) / (reproduction_number * mean_gt), -1.0)
                step = growth_tolerance + 1.0
                for _ in 1:growth_max_steps
                    if abs(step) > growth_tolerance
                        s0 = 0.0
                        s1 = 0.0
                        for s in eachindex(gen_pmf)
                            term = gen_pmf[s] * exp(-r * s)
                            s0 += term
                            s1 += term * s
                        end
                        step = (reproduction_number * s0 - 1.0) / (-reproduction_number * s1)
                        r -= step
                    end
                end
                first_seed = if initial_as_scale
                    seed = exp(initial_infections[g] - r * H)
                    obs_scale ? seed / fraction : seed
                else
                    exp(initial_infections[g])
                end
                for h in 1:H
                    out[(g - 1) * H + h] = first_seed * exp(r * (h - 1))
                end
            end
            out
        end
        past = reshape(flat, H, P)
        return past
    end))
    :done
end

# EpiNow2's back-calculation (`estimate_r == 0`) latent infections over
# `1:total_days`; none when `total_days == 0`.
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_backcalc_infections))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            gp_on::Bool, backcalc_prior::Int64,
            shifted_cases::AbstractVector{Float64},
            gp_noise::AbstractVector{Float64},
            total_days::Int64) = begin
        first_seed = if total_days == 0
            0.0
        elseif !gp_on
            1e-5 + shifted_cases[1]
        elseif backcalc_prior == 1 || backcalc_prior == 2
            1e-5 + shifted_cases[1] * exp(gp_noise[1])
        elseif backcalc_prior == 0
            1e-5 + exp(gp_noise[1])
        else
            1e-5
        end
        path = ReactiveKernels.scan(2:total_days; init = 0.0,
                history = [first_seed]) do _, t, earlier
            next = if !gp_on
                1e-5 + shifted_cases[t]
            elseif backcalc_prior == 2
                earlier[t - 1] * exp(gp_noise[t])
            elseif backcalc_prior == 1
                1e-5 + shifted_cases[t] * exp(gp_noise[t])
            elseif backcalc_prior == 0
                1e-5 + exp(gp_noise[t])
            else
                1e-5
            end
            (0.0, next)
        end
        infections = path[1:total_days]
        return infections
    end))
    :done
end

# Upstream calculate_Rt over the `n` days after seeding (0: not computed).
function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_cori_rt))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            infections::AbstractVector{Float64}, seeding_time::Int64,
            gen_pmf::AbstractVector{Float64}, smooth::Int64,
            n::Int64) = begin
        rt = begin
            G = length(gen_pmf)
            raw = zeros(n)
            for day in 1:n
                t = seeding_time + day
                total = 0.0
                for s in 1:min(G, t - 1)
                    total += infections[t - s] * gen_pmf[s]
                end
                raw[day] = infections[t] / (1e-5 + total)
            end
            out = zeros(n)
            for s in 1:n
                if smooth != 0
                    window = 0.0
                    total = 0.0
                    for i in max(1, s - smooth):min(n, s + smooth)
                        total += raw[i]
                        window += 1.0
                    end
                    out[s] = total / window
                else
                    out[s] = raw[s]
                end
            end
            out
        end
        return rt
    end))
    :done
end

function _rk_callable_source!(definitions, bindings, entry, ::typeof(epinow2_growth_rates))
    push!(definitions, :(ReactiveKernels.@kernel $entry(
            infections::AbstractVector{Float64}, seeding_time::Int64,
            gen_pmf::AbstractVector{Float64}, growth_method::Int64) = begin
        r = begin
            n = length(infections) - seeding_time
            out = zeros(n - 1)
            if growth_method == 0
                for i in 1:(n - 1)
                    out[i] = log(infections[seeding_time + i + 1]) -
                        log(infections[seeding_time + i])
                end
            elseif growth_method == 1
                G = length(gen_pmf)
                mean_gen = 0.0
                for s in 1:G
                    mean_gen += (s + 1) * gen_pmf[s]
                end
                shift = floor(Int, mean_gen + 0.5)
                log_inf = zeros(n)
                for s in 1:n
                    t = seeding_time + s
                    total = 0.0
                    for lag in 1:min(G, t - 1)
                        total += infections[t - lag] * gen_pmf[lag]
                    end
                    log_inf[s] = 1e-5 + log(total)
                end
                for i in 1:(n - 1 - shift)
                    out[i] = log_inf[i + shift + 1] - log_inf[i + shift]
                end
                for i in (n - shift):(n - 1)
                    out[i] = NaN
                end
            else
                for i in 1:(n - 1)
                    out[i] = NaN
                end
            end
            out
        end
        return r
    end))
    :done
end

# ── Data preparation (upstream EpiNow2 Stan data -> @brm data NamedTuple) ──
#
# Each preparation is a kernel of upstream's fields, so the compiled package
# and the browser derive the declaration's data with the code Julia runs.

# The positions of `code` in `codes`.
@kernel epinow2_rows(codes, code) = begin
    rows = begin
        n = 0
        for j in 1:length(codes)
            if codes[j] == code
                n += 1
            end
        end
        out = zeros(Int64, n)
        at = 0
        for j in 1:length(codes)
            if codes[j] == code
                at += 1
                out[at] = j
            end
        end
        out
    end
    return rows
end

# Delay parameters by the prior upstream gives them: 1 normal, 2 normal above
# a finite lower bound, 3 flat (no standard deviation), 4 one of a correlated
# pair. Each standard deviation is divided by the root of its delay's weight.
@kernel epinow2_delay_inputs(delay_params_lower, delay_params_mean,
    delay_params_sd, delay_params_groups, delay_weight, delay_prior_log,
    delay_prior_corr, delay_np_pmf_groups, delay_np_est_alpha) = begin
    n_dp = length(delay_params_lower)
    dp_class = begin
        if length(delay_params_mean) != n_dp || length(delay_params_sd) != n_dp
            error("each delay parameter needs a mean, sd and lower bound")
        end
        out = zeros(Int64, n_dp)
        for k in 1:(length(delay_params_groups) - 1)
            first_j = delay_params_groups[k]
            last_j = delay_params_groups[k + 1] - 1
            paired = k <= length(delay_prior_log) && delay_prior_log[k] != 0
            if paired && last_j - first_j != 1
                error("a correlated delay prior needs two parameters")
            end
            for j in first_j:last_j
                out[j] = paired ? 4 : delay_params_sd[j] <= 0.0 ? 3 :
                    isfinite(delay_params_lower[j]) ? 2 : 1
            end
        end
        out
    end
    dp_sd = begin
        out = zeros(n_dp)
        for k in 1:(length(delay_params_groups) - 1)
            scale = 1.0 / sqrt(delay_weight[k])
            for j in delay_params_groups[k]:(delay_params_groups[k + 1] - 1)
                out[j] = delay_params_sd[j] * scale
            end
        end
        out
    end
    dp_corr = begin
        out = zeros(n_dp)
        for k in 1:(length(delay_params_groups) - 1)
            if k <= length(delay_prior_corr)
                for j in delay_params_groups[k]:(delay_params_groups[k + 1] - 1)
                    out[j] = delay_prior_corr[k]
                end
            end
        end
        out
    end
    dp_free_pos = epinow2_rows(dp_class, 1)
    dp_pos_pos = epinow2_rows(dp_class, 2)
    dp_flat_pos = epinow2_rows(dp_class, 3)
    dp_bvn_pos = epinow2_rows(dp_class, 4)
    n_dp_free = length(dp_free_pos)
    n_dp_pos = length(dp_pos_pos)
    n_dp_flat = length(dp_flat_pos)
    n_dp_bvn = length(dp_bvn_pos)
    dp_free_mean = delay_params_mean[dp_free_pos]
    dp_free_sd = dp_sd[dp_free_pos]
    dp_pos_mean = delay_params_mean[dp_pos_pos]
    dp_pos_sd = dp_sd[dp_pos_pos]
    dp_flat_lo = delay_params_lower[dp_flat_pos]
    dp_bvn_mean = delay_params_mean[dp_bvn_pos]
    dp_bvn_s1 = begin
        out = zeros(div(n_dp_bvn, 2))
        for i in 1:length(out)
            out[i] = dp_sd[dp_bvn_pos[2 * i - 1]]
        end
        out
    end
    dp_bvn_s2 = begin
        out = zeros(div(n_dp_bvn, 2))
        for i in 1:length(out)
            out[i] = dp_sd[dp_bvn_pos[2 * i]]
        end
        out
    end
    dp_bvn_rho = begin
        out = zeros(div(n_dp_bvn, 2))
        for i in 1:length(out)
            out[i] = dp_corr[dp_bvn_pos[2 * i]]
        end
        out
    end
    n_np_est = length(delay_np_est_alpha)
    n_np_values = delay_np_pmf_groups[length(delay_np_pmf_groups)] - 1
    return n_dp, n_dp_free, n_dp_pos, n_dp_flat, n_dp_bvn, dp_free_pos,
        dp_pos_pos, dp_flat_pos, dp_bvn_pos, dp_free_mean, dp_free_sd,
        dp_pos_mean, dp_pos_sd, dp_flat_lo, dp_bvn_mean, dp_bvn_s1, dp_bvn_s2,
        dp_bvn_rho, n_np_est, n_np_values
end

# The parameters' priors and the observation model. Upstream codes a family
# from 0 (lognormal, gamma, normal; Poisson, negative binomial), `family_by`
# from 1, and upstream's gamma has a rate.
@kernel epinow2_prior_inputs(params_lower, params_upper, prior_dist,
    prior_dist_params, observation_family, obs_weight, cases) = begin
    n_params = length(params_lower)
    prior_code = begin
        if length(params_upper) != n_params || length(prior_dist) != n_params ||
                length(prior_dist_params) != 2 * n_params
            error("each parameter needs two bounds, a prior and its arguments")
        end
        out = zeros(Int64, n_params)
        for i in 1:n_params
            if prior_dist[i] < 0 || prior_dist[i] > 2
                error("a parameter prior is lognormal, gamma or normal")
            end
            out[i] = prior_dist[i] + 1
        end
        out
    end
    prior_p1 = begin
        out = zeros(n_params)
        for i in 1:n_params
            out[i] = prior_dist_params[2 * i - 1]
        end
        out
    end
    prior_p2 = begin
        out = zeros(n_params)
        for i in 1:n_params
            out[i] = prior_dist_params[2 * i]
        end
        out
    end
    prior_gamma_scale = 1.0 ./ prior_p2
    params_lo = 1.0 .* params_lower
    params_hi = 1.0 .* params_upper
    obs_family_code = observation_family + 1
    obs_weights = begin
        out = zeros(length(cases))
        for i in 1:length(cases)
            out[i] = obs_weight
        end
        out
    end
    return n_params, prior_code, prior_p1, prior_p2, prior_gamma_scale,
        params_lo, params_hi, obs_family_code, obs_weights
end

# The position of upstream's GP choice in `_EPINOW2_GP_KERNELS`; a switched-off
# GP reads the first, with no basis functions.
@kernel epinow2_gp_choice(gp_on, gp_type, nu) = begin
    gp_code = begin
        code = 1
        if gp_on
            if gp_type == 1
                code = 5
            elseif gp_type == 2
                code = nu == 0.5 ? 2 : nu == 1.5 ? 3 : nu == 2.5 ? 4 : 0
            elseif gp_type != 0
                code = 0
            end
        end
        if code == 0
            error("unsupported Gaussian process kernel")
        end
        code
    end
    return gp_code
end

# The infections model's own data: the GP axis scaled to [-1, 1] as upstream's
# `setup_gp` does, the weekly walk, and the sizes that leave either the Rt path
# or the back-calculated path empty.
@kernel epinow2_path_inputs(cases, n_time, n_centre, seeding_time,
    estimate_r, gp_on, gp_type, nu, gp_M, w0, gp_stationary, gp_future_fixed,
    gp_fixed_from, bp_n, breakpoints, rt_prior_dist, rt_sdlog, initial_window,
    delay_id_generation_time) = begin
    total_days = seeding_time + n_time
    noise_time = estimate_r == 0 ? total_days :
        gp_stationary ? n_time : n_time - 1
    # A switched-off GP keeps its axis: with no basis functions (`gp_k = 0`)
    # its path over these days is zero.
    gp_dim = gp_on && gp_future_fixed ?
        noise_time - (n_time - n_centre) + gp_fixed_from : noise_time
    gp_rho_scale = gp_dim >= 2 ? 2.0 / (gp_dim - 1) : 1.0
    gp_step = begin
        centre = (gp_dim + 1) / 2.0
        out = zeros(gp_dim >= 2 ? gp_dim : 0)
        for t in 1:length(out)
            out[t] = 2.0 * (t - centre) / (gp_dim - 1)
        end
        out
    end
    gp_code = epinow2_gp_choice(gp_on, gp_type, nu)
    gp_k = begin
        modes = 0
        if gp_on
            if gp_M < 1
                error("a Gaussian process needs at least one basis function")
            end
            modes = gp_M
        end
        modes
    end
    gp_period = 2.0 * pi / w0
    n_rt = estimate_r == 0 ? 0 : 1
    n_bp_sd = bp_n > 0 ? n_rt : 0
    bp_week = begin
        out = ones(Int64, n_time)
        if n_bp_sd == 1
            if length(breakpoints) != n_time
                error("each modelled day needs a breakpoint index")
            end
            for t in 1:n_time
                out[t] = breakpoints[t]
            end
        end
        out
    end
    rt_prior_code = rt_prior_dist + 1
    rt_prior_codes = begin
        out = zeros(Int64, n_rt)
        for i in 1:n_rt
            out[i] = rt_prior_dist + 1
        end
        out
    end
    rt_gamma_scale = 1.0 / rt_sdlog
    # The log of the mean of the first `initial_window` counts, at least 0.
    initial_guess = begin
        n = min(length(cases), initial_window)
        total = 0.0
        for i in 1:n
            total += cases[i]
        end
        total > 0.0 ? max(0.0, log(total / n)) : 0.0
    end
    rt_days = n_rt * n_time
    rt_centre = n_rt * n_centre
    rt_seeding = n_rt * seeding_time
    rt_delay_id = n_rt * delay_id_generation_time
    backcalc_days = (1 - n_rt) * n_time
    backcalc_total_days = (1 - n_rt) * total_days
    backcalc_delay_id = (1 - n_rt) * delay_id_generation_time
    past_idx = begin
        out = zeros(Int64, seeding_time)
        for t in 1:seeding_time
            out[t] = t
        end
        out
    end
    active_idx = begin
        out = zeros(Int64, n_time)
        for t in 1:n_time
            out[t] = seeding_time + t
        end
        out
    end
    return gp_dim, gp_step, gp_rho_scale, gp_period, gp_code, gp_k, n_bp_sd,
        bp_week, rt_prior_code, rt_prior_codes, rt_gamma_scale,
        initial_guess, n_rt, rt_days, rt_centre, rt_seeding, rt_delay_id, backcalc_days,
        backcalc_total_days, backcalc_delay_id, total_days, past_idx,
        active_idx
end

# The truncation model's cells. `snapshots` holds the series as reported at
# each snapshot, one after the other over the same `n_time` days; the last is
# the latest, and snapshot `i` ends `obs_dist[i]` days before it. A snapshot's
# cells are its days that the truncation delay reaches back to from its last
# one. A cell's entry in the reversed cumulative PMF is its `curve` position:
# the last entry is the newest day's.
@kernel epinow2_snapshot_inputs(snapshots, obs_dist, n_time, delay_max,
    delay_np_pmf_groups, delay_types_groups, delay_types_id, delay_types_p,
    delay_id_truncation) = begin
    n_snapshots = length(obs_dist)
    n_curve = begin
        if length(snapshots) != n_time * n_snapshots
            error("each snapshot needs a count for every day")
        end
        n = 1
        for c in delay_types_groups[delay_id_truncation]:(delay_types_groups[delay_id_truncation + 1] - 1)
            k = delay_types_id[c]
            n += delay_types_p[c] != 0 ? delay_max[k] :
                delay_np_pmf_groups[k + 1] - delay_np_pmf_groups[k] - 1
        end
        n
    end
    n_recon = begin
        n = 0
        for i in 1:n_snapshots
            if obs_dist[i] < 0 || obs_dist[i] >= n_time
                error("a snapshot ends outside the latest one's days")
            end
            n += min(n_time - obs_dist[i], n_curve)
        end
        n
    end
    n_cells = n_recon - min(n_time - obs_dist[n_snapshots], n_curve)
    recon_days = begin
        out = zeros(Int64, n_recon)
        at = 0
        for i in 1:n_snapshots
            last_day = n_time - obs_dist[i]
            for day in max(1, last_day - n_curve + 1):last_day
                at += 1
                out[at] = day
            end
        end
        out
    end
    recon_curve = begin
        out = zeros(Int64, n_recon)
        at = 0
        for i in 1:n_snapshots
            last_day = n_time - obs_dist[i]
            for day in max(1, last_day - n_curve + 1):last_day
                at += 1
                out[at] = n_curve - (last_day - day)
            end
        end
        out
    end
    recon_counts = begin
        out = zeros(Int64, n_recon)
        at = 0
        for i in 1:n_snapshots
            last_day = n_time - obs_dist[i]
            for day in max(1, last_day - n_curve + 1):last_day
                at += 1
                out[at] = snapshots[(i - 1) * n_time + day]
            end
        end
        out
    end
    case_times = recon_days[1:n_cells]
    case_curve = recon_curve[1:n_cells]
    cases = recon_counts[1:n_cells]
    recon_reports = 1.0 .* recon_counts
    latest_reports = begin
        out = zeros(n_time)
        for day in 1:n_time
            out[day] = snapshots[(n_snapshots - 1) * n_time + day]
        end
        out
    end
    whole_days = ones(n_time)
    return case_times, case_curve, cases, recon_curve, recon_reports,
        latest_reports, whole_days
end

# The types of upstream's fields at these kernels' inputs, in Julia and in the
# compiled entries.
const EPINOW2_INPUT_TYPES = (;
    delay_params_lower = Vector{Float64}, delay_params_mean = Vector{Float64},
    delay_params_sd = Vector{Float64}, delay_params_groups = Vector{Int64},
    delay_weight = Vector{Int64}, delay_prior_log = Vector{Int64},
    delay_prior_corr = Vector{Float64}, delay_np_pmf_groups = Vector{Int64},
    delay_np_est_alpha = Vector{Float64}, params_lower = Vector{Float64},
    params_upper = Vector{Float64}, prior_dist = Vector{Int64},
    prior_dist_params = Vector{Float64}, observation_family = Int64,
    obs_weight = Float64, cases = Vector{Int64}, n_time = Int64,
    n_centre = Int64, seeding_time = Int64, estimate_r = Int64, gp_on = Bool,
    gp_type = Int64, nu = Float64, gp_M = Int64, w0 = Float64,
    gp_stationary = Bool, gp_future_fixed = Bool, gp_fixed_from = Int64,
    bp_n = Int64, breakpoints = Vector{Int64}, rt_prior_dist = Int64,
    rt_sdlog = Float64, initial_window = Int64,
    delay_id_generation_time = Int64, snapshots = Vector{Int64},
    obs_dist = Vector{Int64}, delay_max = Vector{Int64},
    delay_types_groups = Vector{Int64}, delay_types_id = Vector{Int64},
    delay_types_p = Vector{Int64}, delay_id_truncation = Int64,
)

# Fields upstream's data may leave out, and what they then are.
const _EPINOW2_OPTIONAL = (; delay_shift = Int64[], delay_prior_log = Int64[],
    delay_prior_corr = Float64[])

# What the preparation `kernel` returns for the data `d`, by name.
function _epinow2_prepare(kernel, d)
    fields = merge(_EPINOW2_OPTIONAL, d)
    values = map(inputs(kernel)) do port
        convert(EPINOW2_INPUT_TYPES[port.name], getproperty(fields, port.name))
    end
    names = map(port -> port.name, outputs(kernel))
    NamedTuple{Tuple(names)}(kernel(values...))
end

# The parameters grouped by prior family, for `prior_dispatch = :split`.
function _epinow2_split_params(d, prior)
    rows(code) = findall(==(code), prior.prior_code)
    ln_pos, gm_pos, nm_pos = rows(1), rows(2), rows(3)
    (;
        n_p_ln = length(ln_pos), p_ln_pos = ln_pos,
        p_ln_p1 = prior.prior_p1[ln_pos], p_ln_p2 = prior.prior_p2[ln_pos],
        p_ln_lo = prior.params_lo[ln_pos], p_ln_hi = prior.params_hi[ln_pos],
        n_p_gm = length(gm_pos), p_gm_pos = gm_pos,
        p_gm_p1 = prior.prior_p1[gm_pos],
        p_gm_scale = prior.prior_gamma_scale[gm_pos],
        p_gm_lo = prior.params_lo[gm_pos], p_gm_hi = prior.params_hi[gm_pos],
        n_p_nm = length(nm_pos), p_nm_pos = nm_pos,
        p_nm_p1 = prior.prior_p1[nm_pos], p_nm_p2 = prior.prior_p2[nm_pos],
        p_nm_lo = prior.params_lo[nm_pos], p_nm_hi = prior.params_hi[nm_pos],
    )
end

# The kernels `cov_by` lists in the data-chosen GP, in code order.
const _EPINOW2_GP_KERNELS = (:exp_quad, :matern12, :matern32, :matern52, :periodic)

"""
    epinow2_infections_config(d) -> (; gp, mode)

Infer the structural `(gp, mode)` arguments to [`epinow2_infections_model`](@ref)
from an upstream EpiNow2 `estimate_infections` Stan data NamedTuple `d`.
"""
function epinow2_infections_config(d)
    code = epinow2_gp_choice(Bool(d.gp_on), Int64(d.gp_type), Float64(d.nu))
    gp = Bool(d.gp_on) ? _EPINOW2_GP_KERNELS[code] : :none
    mode = Int(d.estimate_r) == 0 ? :backcalc :
        Int(d.use_pop) > 0 ? :depletion : :renewal
    (; gp, mode)
end

# What every model's declaration reads beside its own paths.
function _epinow2_shared_data(d)
    prior = _epinow2_prepare(epinow2_prior_inputs, d)
    merge((; delay_shift = convert(Vector{Int64},
            merge(_EPINOW2_OPTIONAL, d).delay_shift)),
        _epinow2_prepare(epinow2_delay_inputs, d), prior,
        _epinow2_split_params(d, prior))
end

"""
    epinow2_secondary_brm_data(d) -> NamedTuple

Prepare upstream `estimate_secondary` Stan data `d` for [`epinow2_secondary_model`](@ref).
"""
epinow2_secondary_brm_data(d) =
    merge(d, _epinow2_shared_data(d), (; empty_past = Float64[]))

"""
    epinow2_truncation_brm_data(d) -> NamedTuple

Prepare upstream `estimate_truncation` Stan data `d` for [`epinow2_truncation_model`](@ref).
"""
function epinow2_truncation_brm_data(d)
    cells = merge(d, _epinow2_prepare(epinow2_snapshot_inputs, d))
    merge(cells, _epinow2_shared_data(cells), (; no_accumulation = Int64[]))
end

"""
    epinow2_infections_brm_data(d; domain = nothing) -> NamedTuple

Prepare upstream `estimate_infections` Stan data `d` for [`epinow2_infections_model`](@ref).

- `domain = nothing` (default): scales the GP axis to `[-1, 1]` with `gp_L` and
  `gp_rho_scale = 2 / (gp_dim - 1)`, matching upstream Stan's `setup_gp` bit-for-bit.
- `domain = (lo, hi)`: keeps raw day indices `1.0:gp_dim` with `gp_rho_scale = 1.0`
  on the fixed approximation interval `(lo, hi)` (for next-day importance-sampling carry).
"""
function epinow2_infections_brm_data(d; domain = nothing)
    path = _epinow2_prepare(epinow2_path_inputs, d)
    axis = domain === nothing ?
        (; gp_dom_lo = -Float64(d.gp_L), gp_dom_hi = Float64(d.gp_L)) :
        (; gp_step = Float64.(1:path.gp_dim), gp_rho_scale = 1.0,
            gp_dom_lo = Float64(domain[1]), gp_dom_hi = Float64(domain[2]))
    merge(d, _epinow2_shared_data(d), path, axis, (; empty_gp = Float64[]))
end

# ── Composable @brm fragments (assembled via Base.merge(::BRMBuilder, ...)) ──

const _EPINOW2_DELAYS_FRAG = @brm begin
    delay_params = epinow2_assemble_delay_params(
        delay_params_free, delay_params_pos, delay_params_flat,
        delay_params_bvn_z, dp_free_pos, dp_pos_pos, dp_flat_pos,
        dp_bvn_pos, dp_bvn_mean, dp_bvn_s1, dp_bvn_s2, dp_bvn_rho, n_dp)
    delay_components = epinow2_delay_components(
        delay_params, delay_max, delay_dist, delay_params_groups,
        delay_shift, delay_np_pmf, delay_np_est_groups,
        delay_np_est_pos, delay_np_est_raw, n_np_values)
    truncation_cmf = epinow2_truncation_rev_cmf(
        delay_components, n_np_values, delay_np_pmf_groups, delay_max,
        delay_types_groups, delay_types_id, delay_types_p,
        delay_id_truncation)
    delay_params_free[1:n_dp_free] .~ Normal.(dp_free_mean, dp_free_sd)
    delay_params_pos[1:n_dp_pos] .~ restricted.(Normal.(dp_pos_mean, dp_pos_sd), 0.0, Inf)
    delay_params_flat[1:n_dp_flat] .~ restricted.(Flat.(), dp_flat_lo, Inf)
    delay_params_bvn_z[1:n_dp_bvn] .~ Normal.(0.0, 1.0)
    delay_np_est_raw[1:n_np_est] .~ Gamma.(delay_np_est_alpha, 1.0)
end

const _EPINOW2_REPORTING_PMF = @brm begin
    reporting_pmf = epinow2_composed_pmf(
        delay_components, n_np_values, delay_np_pmf_groups, delay_max,
        delay_types_groups, delay_types_id, delay_types_p,
        delay_id_reporting)
end

const _EPINOW2_PARAMS_FAMILY_BY = @brm begin
    params[1:n_params] .~ restricted.(
        family_by.(prior_code,
                   LogNormal.(prior_p1, prior_p2),
                   Gamma.(prior_p1, prior_gamma_scale),
                   Normal.(prior_p1, prior_p2)),
        params_lo, params_hi)
end

const _EPINOW2_PARAMS_SPLIT = @brm begin
    params = epinow2_assemble_params(
        params_lognormal, params_gamma, params_normal,
        p_ln_pos, p_gm_pos, p_nm_pos, n_params)
    params_lognormal[1:n_p_ln] .~ restricted.(LogNormal.(p_ln_p1, p_ln_p2), p_ln_lo, p_ln_hi)
    params_gamma[1:n_p_gm] .~ restricted.(Gamma.(p_gm_p1, p_gm_scale), p_gm_lo, p_gm_hi)
    params_normal[1:n_p_nm] .~ restricted.(Normal.(p_nm_p1, p_nm_p2), p_nm_lo, p_nm_hi)
end

const _EPINOW2_OBS_DATA = @brm begin
    cases .~ weighted.(
        family_by.(obs_family_code,
                   Poisson.(expected_cases),
                   NegativeBinomial2.(expected_cases, phi)),
        weights(obs_weights))
end

const _EPINOW2_OBS_NEGBIN = @brm begin
    cases .~ weighted.(
        NegativeBinomial2.(expected_cases, phi), weights(obs_weights))
end

const _EPINOW2_OBS_POISSON = @brm begin
    cases .~ weighted.(Poisson.(expected_cases), weights(obs_weights))
end

# Secondary-model dynamics fragment
const _EPINOW2_SEC_BODY = @brm begin
    dispersion = epinow2_pick_param(params, param_id_dispersion, reporting_overdispersion)
    fraction   = epinow2_pick_param(params, param_id_fraction, fraction_observed)
    phi        = 1.0 / (dispersion * dispersion)
    scaled     = epinow2_scale_reports(primary, obs_scale, fraction)
    convolved  = delay(reporting_pmf, scaled, empty_past) .+ 1e-5
    secondary_mean = epinow2_secondary_reports(
        scaled, convolved, obs, cumulative, historic,
        primary_hist_additive, current, primary_current_additive, predict)
    weekly     = secondary_mean .* (week_effect .* day_of_week_simplex[day_of_week])
    secondary  = epinow2_observed_reports(
        weekly, n_time, truncation_cmf, any_accumulate, accumulate)
    expected_cases = secondary[case_times]
    day_of_week_simplex ~ Dirichlet(week_effect, 1.0)
end

# Truncation-model dynamics: the latest snapshot divided by the fraction of each
# day's reports it holds, then each earlier snapshot's own fraction of that.
const _EPINOW2_TRUNC_BODY = @brm begin
    dispersion = epinow2_pick_param(params, param_id_dispersion, reporting_overdispersion)
    noise      = epinow2_pick_param(params, param_id_sigma, sigma)
    phi        = 1.0 / (dispersion * dispersion)
    latest_fraction = epinow2_observed_reports(
        whole_days, n_time, truncation_cmf, false, no_accumulation)
    latest_complete = latest_reports ./ latest_fraction
    trunc_obs  = latest_complete[case_times] .* truncation_cmf[case_curve] .+ noise
    recon_obs  = recon_reports ./ truncation_cmf[recon_curve]
    expected_cases = trunc_obs
end

# Infections-model parameter extraction
const _EPINOW2_INF_EXTRACT = @brm begin
    gp_alpha   = epinow2_pick_param(params, param_id_alpha, alpha_value)
    gp_rho     = epinow2_pick_param(params, param_id_rho, rho_value)
    gp_rho_eff = gp_rho * gp_rho_scale
    dispersion = epinow2_pick_param(params, param_id_dispersion, reporting_overdispersion)
    fraction   = epinow2_pick_param(params, param_id_fraction, fraction_observed)
    population = epinow2_pick_param(params, param_id_pop, pop)
    phi        = 1.0 / (dispersion * dispersion)
end

# GP fragments (data-derived `c = gp_L` and explicit `domain = (gp_dom_lo, gp_dom_hi)`)
const _EPINOW2_GP_NONE = @brm begin
    gp_noise = empty_gp
end

const _EPINOW2_GP_C = Dict{Symbol,Any}(
    :none => _EPINOW2_GP_NONE,
    :data => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_k, c = gp_L, period = gp_period,
            cov = cov_by(gp_code, :exp_quad, :matern12, :matern32, :matern52, :periodic))
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :exp_quad => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, c = gp_L, cov = :exp_quad)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :matern12 => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, c = gp_L, cov = :matern12)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :matern32 => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, c = gp_L, cov = :matern32)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :matern52 => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, c = gp_L, cov = :matern52)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :periodic => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, cov = :periodic, period = gp_period)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
)

const _EPINOW2_GP_DOMAIN = Dict{Symbol,Any}(
    :none => _EPINOW2_GP_NONE,
    :data => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_k, domain = (gp_dom_lo, gp_dom_hi), period = gp_period,
            cov = cov_by(gp_code, :exp_quad, :matern12, :matern32, :matern52, :periodic))
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :exp_quad => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, domain = (gp_dom_lo, gp_dom_hi), cov = :exp_quad)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :matern12 => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, domain = (gp_dom_lo, gp_dom_hi), cov = :matern12)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :matern32 => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, domain = (gp_dom_lo, gp_dom_hi), cov = :matern32)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :matern52 => @brm(begin
        gp_noise ~ 0 + hsgp(gp_step; k = gp_M, domain = (gp_dom_lo, gp_dom_hi), cov = :matern52)
        sd(gp_noise, hsgp(gp_step)) = gp_alpha
        length_scale(gp_noise, hsgp(gp_step)) = gp_rho_eff
    end),
    :periodic => _EPINOW2_GP_C[:periodic],
)

# Initial Rt prior fragments (sampled directly on R0 = R[1], eliminating Stan's LogDensity Jacobian)
const _EPINOW2_RT_PRIOR = Dict{Symbol,Any}(
    :data => @brm(begin
        R0 ~ restricted(
            family_by(rt_prior_code,
                      LogNormal(rt_meanlog, rt_sdlog),
                      Gamma(rt_meanlog, rt_gamma_scale),
                      Normal(rt_meanlog, rt_sdlog)),
            rt_prior_lower, rt_prior_upper)
    end),
    :lognormal => @brm(begin
        R0 ~ restricted(LogNormal(rt_meanlog, rt_sdlog), rt_prior_lower, rt_prior_upper)
    end),
    :gamma => @brm(begin
        R0 ~ restricted(Gamma(rt_meanlog, rt_gamma_scale), rt_prior_lower, rt_prior_upper)
    end),
    :normal => @brm(begin
        R0 ~ restricted(Normal(rt_meanlog, rt_sdlog), rt_prior_lower, rt_prior_upper)
    end),
)

# Starting values of a declaration that always has an Rt path
const _EPINOW2_RT_START = @brm begin
    initial_infections ~ Normal(initial_guess, initial_sd)
    initial_rt    = 1.0 * R0
    initial_level = 1.0 * initial_infections
end

# Starting values chosen by the data: `n_rt` is 1 with `estimate_r` and 0 with
# back-calculation, which has neither coordinate.
const _EPINOW2_RT_START_DATA = @brm begin
    R0[1:n_rt] .~ restricted.(
        family_by.(rt_prior_codes,
                   LogNormal.(rt_meanlog, rt_sdlog),
                   Gamma.(rt_meanlog, rt_gamma_scale),
                   Normal.(rt_meanlog, rt_sdlog)),
        rt_prior_lower, rt_prior_upper)
    initial_infections[1:n_rt] .~ Normal.(initial_guess, initial_sd)
    initial_rt    = epinow2_pick_param(R0, n_rt, 1.0)
    initial_level = epinow2_pick_param(initial_infections, n_rt, 0.0)
end

# Rt trajectory and seeding over `rt_days` days: all of them with `estimate_r`,
# none (every quantity empty) with back-calculation.
const _EPINOW2_RT_PATH = @brm begin
    bp_sd[1:n_bp_sd] .~ restricted.(Normal.(0.0, bp_prior_sd), 0.0, Inf)
    bp_sd_val = epinow2_pick_param(bp_sd, n_bp_sd, 1.0)
    bp_raw ~ 0 + rw(bp_week)
    sd(bp_raw, rw(bp_week)) = bp_sd_val

    delta_rt   = epinow2_rt_delta(bp_raw, gp_noise, gp_stationary, rt_days, rt_centre)
    delta_rt_1 = epinow2_pick_param(delta_rt, n_rt, 0.0)
    log_R      = log(initial_rt) .+ (delta_rt .- delta_rt_1)
    R          = exp.(log_R)

    generation_pmf = epinow2_generation_pmf(
        delay_components, n_np_values, delay_np_pmf_groups, delay_max,
        delay_types_groups, delay_types_id, delay_types_p, rt_delay_id)
    growth  = epinow2_growth_rate(
        initial_rt, generation_pmf, growth_tolerance, growth_max_steps)
    rt_past = epinow2_seeded_past(
        initial_level, growth, rt_seeding, obs_scale, fraction,
        initial_as_scale)
end

# The renewal path, plain or with EpiNow2's susceptible depletion: on every day
# with `use_pop == 2`, on forecast days alone with `use_pop == 1`. The
# susceptibles left never fall below `pop_floor`.
const _EPINOW2_RENEWED = @brm begin
    renewed = renewal(generation_pmf, R, rt_past; infect = (x, used, day) -> begin
        if use_pop == 2 || (use_pop == 1 && day > rt_days - future_time)
            remaining = population - used
            susceptible = remaining >= pop_floor ? remaining : pop_floor
            infected = -expm1(-(x / susceptible))
            susceptible * (infected >= 0.0 ? infected : 0.0)
        else
            x
        end
    end)
end

# Infections of either kind: the renewal path and the back-calculated path, of
# which one is empty.
const _EPINOW2_MODE_DATA = @brm begin
    backcalculated = epinow2_backcalc_infections(
        gp_on, backcalc_prior, shifted_cases, gp_noise, backcalc_total_days)
    infections = vcat(rt_past, renewed, backcalculated)
    past       = infections[past_idx]
    I          = infections[active_idx]
    convolved  = delay(reporting_pmf, I, past)
    sampled_gen_pmf = epinow2_sampled_generation_pmf(
        delay_components, n_np_values, delay_params_sample, delay_max,
        delay_dist, delay_params_groups, delay_shift, delay_np_pmf_groups,
        delay_types_groups, delay_types_id, delay_types_p,
        backcalc_delay_id)
    R_adj      = epinow2_cori_rt(infections, seeding_time, generation_pmf, 0, rt_days)
    gen_R      = epinow2_cori_rt(
        infections, seeding_time, sampled_gen_pmf, rt_half_window, backcalc_days)
    rate_pmf   = vcat(generation_pmf, sampled_gen_pmf)
    r          = epinow2_growth_rates(infections, seeding_time, rate_pmf, growth_method)
end

const _EPINOW2_MODE_RENEWAL = @brm begin
    I          = renewal(generation_pmf, R, rt_past)
    infections = vcat(rt_past, I)
    convolved  = delay(reporting_pmf, I, rt_past)
    R_adj      = epinow2_cori_rt(infections, seeding_time, generation_pmf, 0, n_time)
    r          = epinow2_growth_rates(infections, seeding_time, generation_pmf, growth_method)
end

const _EPINOW2_MODE_DEPLETION = @brm begin
    I          = renewed
    infections = vcat(rt_past, I)
    convolved  = delay(reporting_pmf, I, rt_past)
    R_adj      = epinow2_cori_rt(infections, seeding_time, generation_pmf, 0, n_time)
    r          = epinow2_growth_rates(infections, seeding_time, generation_pmf, growth_method)
end

const _EPINOW2_MODE_BACKCALC = @brm begin
    infections = epinow2_backcalc_infections(
        gp_on, backcalc_prior, shifted_cases, gp_noise, total_days)
    past       = infections[past_idx]
    I          = infections[active_idx]
    convolved  = delay(reporting_pmf, I, past)
    sampled_gen_pmf = epinow2_sampled_generation_pmf(
        delay_components, n_np_values, delay_params_sample, delay_max,
        delay_dist, delay_params_groups, delay_shift, delay_np_pmf_groups,
        delay_types_groups, delay_types_id, delay_types_p,
        delay_id_generation_time)
    gen_R      = epinow2_cori_rt(
        infections, seeding_time, sampled_gen_pmf, rt_half_window, n_time)
    r          = epinow2_growth_rates(infections, seeding_time, sampled_gen_pmf, growth_method)
end

const _EPINOW2_REPORTING_FRAG = @brm begin
    day_of_week_simplex ~ Dirichlet(week_effect, 1.0)
    weekly      = convolved .* (week_effect .* day_of_week_simplex[day_of_week])
    reports     = epinow2_scale_reports(weekly, obs_scale, fraction)
    obs_reports = epinow2_observed_reports(
        reports, n_centre, truncation_cmf, any_accumulate, accumulate)
    expected_cases = obs_reports[case_times]
end

function _epinow2_obs_fragment(obs_family::Symbol)
    obs_family === :data ? _EPINOW2_OBS_DATA :
    obs_family === :negbin ? _EPINOW2_OBS_NEGBIN :
    obs_family === :poisson ? _EPINOW2_OBS_POISSON :
    throw(ArgumentError("unsupported obs_family: $obs_family (expected :data, :negbin, or :poisson)"))
end

function _epinow2_params_fragment(prior_dispatch::Symbol)
    prior_dispatch === :family_by ? _EPINOW2_PARAMS_FAMILY_BY :
    prior_dispatch === :split ? _EPINOW2_PARAMS_SPLIT :
    throw(ArgumentError("unsupported prior_dispatch: $prior_dispatch (expected :family_by or :split)"))
end

# ── Public data-free @brm builders ──

"""
    epinow2_secondary_model(; obs_family = :data, prior_dispatch = :family_by) -> BRMBuilder

Data-free `@brm` builder for EpiNow2's `estimate_secondary` model.

- `obs_family = :data` (default): selects Poisson (`observation_family == 0`) or
  NegativeBinomial2 (`observation_family == 1`) at runtime via BRM's `family_by`,
  serving all 20 upstream Stan reference groups from one declaration.
  Pass `:negbin` or `:poisson` to fix the observation family statically.
- `prior_dispatch = :family_by` (default): declares `params` through `family_by`.
  Pass `:split` to group parameters by prior family.

BRM 0.2.549 added `jax_source` and `cpp_entry` support for both uses of
`family_by` in the default declaration.
"""
function epinow2_secondary_model(; obs_family::Symbol = :data,
                                   prior_dispatch::Symbol = :family_by)
    merge(_EPINOW2_DELAYS_FRAG,
          _EPINOW2_REPORTING_PMF,
          _epinow2_params_fragment(prior_dispatch),
          _EPINOW2_SEC_BODY,
          _epinow2_obs_fragment(obs_family))
end

"""
    epinow2_truncation_model(; obs_family = :data, prior_dispatch = :family_by) -> BRMBuilder

Data-free `@brm` builder for EpiNow2's `estimate_truncation` model, with the
keywords of [`epinow2_secondary_model`](@ref).
"""
function epinow2_truncation_model(; obs_family::Symbol = :data,
                                    prior_dispatch::Symbol = :family_by)
    merge(_EPINOW2_DELAYS_FRAG,
          _epinow2_params_fragment(prior_dispatch),
          _EPINOW2_TRUNC_BODY,
          _epinow2_obs_fragment(obs_family))
end

"""
    epinow2_infections_model(; gp = :data, mode = :data, domain = false,
                               obs_family = :data, prior_dispatch = :family_by,
                               rt_family = :auto) -> BRMBuilder

Data-free `@brm` builder for EpiNow2's `estimate_infections` model.

By default one declaration, and so one compiled program, serves every data set:
the data choose the Gaussian process and its kernel (`gp_on`, `gp_type`, `nu`,
`gp_M`) and the infections model (`estimate_r`, `use_pop`), as in upstream's Stan
model. The other values of `gp` and `mode` fix a choice in the declaration.

- `gp = :data` (default): BRM's `hsgp(...)` with `cov_by`, whose kernel
  `gp_type` and `nu` select; `gp_on = 0` gives it no basis functions.
  `gp ∈ (:none, :exp_quad, :matern12, :matern32, :matern52, :periodic)` fixes
  the kernel (or omits the GP when `:none`).
- `mode ∈ (:data, :renewal, :depletion, :backcalc)`:
  - `:data` (default): the renewal path, depleted where `use_pop` says, and the
    back-calculated path, of which `estimate_r` leaves one empty. The initial
    Rt `R0` and `initial_infections` are vectors of length `estimate_r`.
  - `:renewal` (`estimate_r = 1, use_pop = 0`): delegates the renewal
    equation directly to `EpiRenewal.renewal(generation_pmf, R, past)` and
    reporting convolution to `EpiRenewal.delay(reporting_pmf, I, past)`.
  - `:depletion` (`estimate_r = 1, use_pop ∈ {1, 2}`): passes EpiNow2's
    susceptible depletion to `EpiRenewal.renewal` as `infect`.
  - `:backcalc` (`estimate_r = 0`): uses EpiNow2's back-calculation path and
    `EpiRenewal.delay`.
- `domain = false` (default): fits the HSGP boundary with `c = gp_L` (Stan
  convention). Pass `domain = true` (paired with `epinow2_infections_brm_data(d; domain = (lo, hi))`)
  to fix the physical approximation interval for next-day IS carry.
- `obs_family ∈ (:data, :negbin, :poisson)`, `prior_dispatch ∈ (:family_by, :split)`,
  and `rt_family ∈ (:auto, :data, :lognormal, :gamma, :normal)`:
  the defaults use `family_by` to select the observation, parameter and initial
  Rt distributions from the data. BRM 0.2.549 added `jax_source` and `cpp_entry`
  support for these selections. For C++ export of the weekly random walk use
  ReactiveKernels 0.1.672 or later.
"""
function epinow2_infections_model(; gp::Symbol = :data,
                                    mode::Symbol = :data,
                                    domain::Bool = false,
                                    obs_family::Symbol = :data,
                                    prior_dispatch::Symbol = :family_by,
                                    rt_family::Symbol = :auto)
    gp_table = domain ? _EPINOW2_GP_DOMAIN : _EPINOW2_GP_C
    haskey(gp_table, gp) || throw(ArgumentError(
        "unsupported gp: $gp (expected one of $(collect(keys(gp_table))))"))
    mode in (:data, :renewal, :depletion, :backcalc) || throw(ArgumentError(
        "unsupported mode: $mode (expected :data, :renewal, :depletion, or :backcalc)"))
    rt_fam = rt_family === :auto ?
        (prior_dispatch === :family_by || mode === :data ? :data : :lognormal) :
        rt_family
    mode === :data && rt_fam !== :data && throw(ArgumentError(
        "rt_family = :$rt_fam fixes the initial Rt prior, which mode = :data reads from the data"))
    haskey(_EPINOW2_RT_PRIOR, rt_fam) || throw(ArgumentError(
        "unsupported rt_family: $rt_fam (expected :auto, :data, :lognormal, :gamma, or :normal)"))

    frags = Any[
        _EPINOW2_DELAYS_FRAG,
        _EPINOW2_REPORTING_PMF,
        _epinow2_params_fragment(prior_dispatch),
        _EPINOW2_INF_EXTRACT,
        gp_table[gp],
    ]
    if mode === :data
        push!(frags, _EPINOW2_RT_START_DATA, _EPINOW2_RT_PATH, _EPINOW2_RENEWED,
            _EPINOW2_MODE_DATA)
    elseif mode === :renewal
        push!(frags, _EPINOW2_RT_PRIOR[rt_fam], _EPINOW2_RT_START, _EPINOW2_RT_PATH,
            _EPINOW2_MODE_RENEWAL)
    elseif mode === :depletion
        push!(frags, _EPINOW2_RT_PRIOR[rt_fam], _EPINOW2_RT_START, _EPINOW2_RT_PATH,
            _EPINOW2_RENEWED, _EPINOW2_MODE_DEPLETION)
    else
        push!(frags, _EPINOW2_MODE_BACKCALC)
    end
    push!(frags, _EPINOW2_REPORTING_FRAG, _epinow2_obs_fragment(obs_family))
    merge(frags...)
end
