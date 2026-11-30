#ifndef EPINOW2_TRAJECTORIES_H
#define EPINOW2_TRAJECTORIES_H
#include <stdint.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_reports(const double* rk_q_data, int64_t rk_q_size, const double* rk_generation_pmf_data, int64_t rk_generation_pmf_size, int64_t rk_n_time, int64_t rk_seeding_time, double rk_growth_tolerance, int64_t rk_growth_max_steps, int64_t rk_bp_n, const int64_t* rk_breakpoints_data, int64_t rk_breakpoints_size, int64_t rk_n_centre, const double* rk_reporting_pmf_data, int64_t rk_reporting_pmf_size, bool rk_gp_on, int64_t rk_gp_M, double rk_gp_L, bool rk_gp_future_fixed, int64_t rk_gp_fixed_from, bool rk_gp_stationary, double rk_rho_lower, double rk_rho_upper, bool rk_gp_squared_exponential, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
int epinow2_R(const double* rk_q_data, int64_t rk_q_size, const double* rk_generation_pmf_data, int64_t rk_generation_pmf_size, int64_t rk_n_time, int64_t rk_seeding_time, double rk_growth_tolerance, int64_t rk_growth_max_steps, int64_t rk_bp_n, const int64_t* rk_breakpoints_data, int64_t rk_breakpoints_size, int64_t rk_n_centre, const double* rk_reporting_pmf_data, int64_t rk_reporting_pmf_size, bool rk_gp_on, int64_t rk_gp_M, double rk_gp_L, bool rk_gp_future_fixed, int64_t rk_gp_fixed_from, bool rk_gp_stationary, double rk_rho_lower, double rk_rho_upper, bool rk_gp_squared_exponential, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
int epinow2_infections(const double* rk_q_data, int64_t rk_q_size, const double* rk_generation_pmf_data, int64_t rk_generation_pmf_size, int64_t rk_n_time, int64_t rk_seeding_time, double rk_growth_tolerance, int64_t rk_growth_max_steps, int64_t rk_bp_n, const int64_t* rk_breakpoints_data, int64_t rk_breakpoints_size, int64_t rk_n_centre, const double* rk_reporting_pmf_data, int64_t rk_reporting_pmf_size, bool rk_gp_on, int64_t rk_gp_M, double rk_gp_L, bool rk_gp_future_fixed, int64_t rk_gp_fixed_from, bool rk_gp_stationary, double rk_rho_lower, double rk_rho_upper, bool rk_gp_squared_exponential, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
#ifdef __cplusplus
}
#endif
#endif
