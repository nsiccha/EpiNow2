#include "epinow2_gp.cpp"
#include "epinow2_gp_R.cpp"
#include "epinow2_gp_infections.cpp"
#include "epinow2_gp_reports.cpp"
#include "epinow2_gp_noise.cpp"
#include "epinow2_gp_path.cpp"
#include "epinow2_gp_rho.cpp"
extern "C" {
extern int enzyme_dup;
extern int enzyme_const;
extern int enzyme_runtime_activity;
void __enzyme_autodiff(void*, ...);
double gp_value(const double* rk_q_data, int64_t rk_q_size, const int64_t* rk_cases_data, int64_t rk_cases_size, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const double* rk_generation_pmf_data, int64_t rk_generation_pmf_size, int64_t rk_n_time, int64_t rk_seeding_time, double rk_rt_meanlog, double rk_rt_sdlog, double rk_initial_sd, int64_t rk_initial_window, double rk_growth_tolerance, int64_t rk_growth_max_steps, double rk_obs_weight, int64_t rk_bp_n, const int64_t* rk_breakpoints_data, int64_t rk_breakpoints_size, int64_t rk_n_centre, const double* rk_reporting_pmf_data, int64_t rk_reporting_pmf_size, double rk_bp_prior_sd, bool rk_gp_on, int64_t rk_gp_M, double rk_gp_L, bool rk_gp_future_fixed, int64_t rk_gp_fixed_from, double rk_alpha_prior_mean, double rk_alpha_prior_sd, double rk_rho_prior_meanlog, double rk_rho_prior_sdlog, bool rk_gp_stationary, double rk_rho_lower, double rk_rho_upper, bool rk_gp_squared_exponential) {
 double result=0;
 int status=epinow2_gp(rk_q_data,rk_q_size,rk_cases_data,rk_cases_size,rk_case_times_data,rk_case_times_size,rk_generation_pmf_data,rk_generation_pmf_size,rk_n_time,rk_seeding_time,rk_rt_meanlog,rk_rt_sdlog,rk_initial_sd,rk_initial_window,rk_growth_tolerance,rk_growth_max_steps,rk_obs_weight,rk_bp_n,rk_breakpoints_data,rk_breakpoints_size,rk_n_centre,rk_reporting_pmf_data,rk_reporting_pmf_size,rk_bp_prior_sd,rk_gp_on,rk_gp_M,rk_gp_L,rk_gp_future_fixed,rk_gp_fixed_from,rk_alpha_prior_mean,rk_alpha_prior_sd,rk_rho_prior_meanlog,rk_rho_prior_sdlog,rk_gp_stationary,rk_rho_lower,rk_rho_upper,rk_gp_squared_exponential, &result);
 return status ? NAN : result;
}
void gp_gradient(const double* rk_q_data, int64_t rk_q_size, const int64_t* rk_cases_data, int64_t rk_cases_size, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const double* rk_generation_pmf_data, int64_t rk_generation_pmf_size, int64_t rk_n_time, int64_t rk_seeding_time, double rk_rt_meanlog, double rk_rt_sdlog, double rk_initial_sd, int64_t rk_initial_window, double rk_growth_tolerance, int64_t rk_growth_max_steps, double rk_obs_weight, int64_t rk_bp_n, const int64_t* rk_breakpoints_data, int64_t rk_breakpoints_size, int64_t rk_n_centre, const double* rk_reporting_pmf_data, int64_t rk_reporting_pmf_size, double rk_bp_prior_sd, bool rk_gp_on, int64_t rk_gp_M, double rk_gp_L, bool rk_gp_future_fixed, int64_t rk_gp_fixed_from, double rk_alpha_prior_mean, double rk_alpha_prior_sd, double rk_rho_prior_meanlog, double rk_rho_prior_sdlog, bool rk_gp_stationary, double rk_rho_lower, double rk_rho_upper, bool rk_gp_squared_exponential, double* dq) {
 for(int64_t i=0;i<rk_q_size;++i)dq[i]=0;
 __enzyme_autodiff((void*)gp_value, enzyme_runtime_activity, enzyme_dup, rk_q_data, dq, enzyme_const, rk_q_size, enzyme_const, rk_cases_data, enzyme_const, rk_cases_size, enzyme_const, rk_case_times_data, enzyme_const, rk_case_times_size, enzyme_const, rk_generation_pmf_data, enzyme_const, rk_generation_pmf_size, enzyme_const, rk_n_time, enzyme_const, rk_seeding_time, enzyme_const, rk_rt_meanlog, enzyme_const, rk_rt_sdlog, enzyme_const, rk_initial_sd, enzyme_const, rk_initial_window, enzyme_const, rk_growth_tolerance, enzyme_const, rk_growth_max_steps, enzyme_const, rk_obs_weight, enzyme_const, rk_bp_n, enzyme_const, rk_breakpoints_data, enzyme_const, rk_breakpoints_size, enzyme_const, rk_n_centre, enzyme_const, rk_reporting_pmf_data, enzyme_const, rk_reporting_pmf_size, enzyme_const, rk_bp_prior_sd, enzyme_const, rk_gp_on, enzyme_const, rk_gp_M, enzyme_const, rk_gp_L, enzyme_const, rk_gp_future_fixed, enzyme_const, rk_gp_fixed_from, enzyme_const, rk_alpha_prior_mean, enzyme_const, rk_alpha_prior_sd, enzyme_const, rk_rho_prior_meanlog, enzyme_const, rk_rho_prior_sdlog, enzyme_const, rk_gp_stationary, enzyme_const, rk_rho_lower, enzyme_const, rk_rho_upper, enzyme_const, rk_gp_squared_exponential);
}
}
