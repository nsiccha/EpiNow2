#ifndef RK_CPP_C_HEADER_epinow2_lp_INCLUDED
#define RK_CPP_C_HEADER_epinow2_lp_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_lp_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_unconstrained;
typedef struct epinow2_lp_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_accumulate;
typedef struct epinow2_lp_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_breakpoints;
typedef struct epinow2_lp_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_case_times;
typedef struct epinow2_lp_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_cases;
typedef struct epinow2_lp_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_day_of_week;
typedef struct epinow2_lp_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_dist;
typedef struct epinow2_lp_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_max;
typedef struct epinow2_lp_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_lp_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_np_est_groups;
typedef struct epinow2_lp_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_np_est_pos;
typedef struct epinow2_lp_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_np_pmf;
typedef struct epinow2_lp_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_lp_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_params_groups;
typedef struct epinow2_lp_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_params_lower;
typedef struct epinow2_lp_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_params_mean;
typedef struct epinow2_lp_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_params_sample;
typedef struct epinow2_lp_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_params_sd;
typedef struct epinow2_lp_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_prior_corr;
typedef struct epinow2_lp_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_prior_log;
typedef struct epinow2_lp_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_shift;
typedef struct epinow2_lp_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_types_groups;
typedef struct epinow2_lp_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_types_id;
typedef struct epinow2_lp_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_types_p;
typedef struct epinow2_lp_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_weight;
typedef struct epinow2_lp_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_lower;
typedef struct epinow2_lp_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_upper;
typedef struct epinow2_lp_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_dist;
typedef struct epinow2_lp_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_dist_params;
typedef struct epinow2_lp_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_shifted_cases;
typedef struct epinow2_lp_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk__rkppl_index_1;
typedef struct epinow2_lp_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk__rkppl_index_2;
typedef struct epinow2_lp_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk__rkppl_index_3;
typedef struct epinow2_lp_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delays_delay_rows;
typedef struct epinow2_lp_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_lp_inputs_rk_gp_basis;
typedef struct epinow2_lp_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_harmonics;
typedef struct epinow2_lp_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_lp_inputs_rk_gp_lambda;
typedef struct epinow2_lp_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_observations_negbin_cases;
typedef struct epinow2_lp_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_observations_negbin_times;
typedef struct epinow2_lp_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_observations_negbin_weights;
typedef struct epinow2_lp_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_observations_poisson_cases;
typedef struct epinow2_lp_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_observations_poisson_times;
typedef struct epinow2_lp_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_observations_poisson_weights;
typedef struct epinow2_lp_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_gamma_rows;
typedef struct epinow2_lp_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_lognormal_rows;
typedef struct epinow2_lp_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_normal_rows;
typedef struct epinow2_lp_inputs {
  epinow2_lp_inputs_rk_unconstrained rk_unconstrained;
  epinow2_lp_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_lp_inputs_rk_breakpoints rk_breakpoints;
  epinow2_lp_inputs_rk_case_times rk_case_times;
  epinow2_lp_inputs_rk_cases rk_cases;
  epinow2_lp_inputs_rk_day_of_week rk_day_of_week;
  epinow2_lp_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_lp_inputs_rk_delay_max rk_delay_max;
  epinow2_lp_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_lp_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_lp_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_lp_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_lp_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_lp_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_lp_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_lp_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_lp_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_lp_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_lp_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_lp_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_lp_inputs_rk_delay_shift rk_delay_shift;
  epinow2_lp_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_lp_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_lp_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_lp_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_lp_inputs_rk_params_lower rk_params_lower;
  epinow2_lp_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_lp_inputs_rk_prior_dist rk_prior_dist;
  epinow2_lp_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_lp_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_lp_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_lp_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_lp_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_lp_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_lp_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_lp_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_lp_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_lp_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_lp_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_lp_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_lp_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_lp_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_lp_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_lp_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_lp_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_lp_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_lp_inputs;
typedef struct epinow2_lp_outputs {
  double rk_sampler;
} epinow2_lp_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_lp(const epinow2_lp_inputs* rk_inputs, epinow2_lp_outputs* rk_outputs);
int epinow2_lp_ws(rk_cpp_workspace* rk_workspace, const epinow2_lp_inputs* rk_inputs, epinow2_lp_outputs* rk_outputs);
rk_cpp_workspace* epinow2_lp_workspace_new(void);
void epinow2_lp_workspace_free(rk_cpp_workspace* rk_workspace);
int epinow2_lp_gradient(const epinow2_lp_inputs* rk_inputs, double* rk_result_data, double* rk_unconstrained_gradient);
int epinow2_lp_gradient_ws(rk_cpp_workspace* rk_workspace, const epinow2_lp_inputs* rk_inputs, double* rk_result_data, double* rk_unconstrained_gradient);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_data_INCLUDED
#define RK_CPP_C_HEADER_epinow2_data_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_data_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_accumulate;
typedef struct epinow2_data_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_breakpoints;
typedef struct epinow2_data_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_case_times;
typedef struct epinow2_data_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_cases;
typedef struct epinow2_data_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_day_of_week;
typedef struct epinow2_data_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_dist;
typedef struct epinow2_data_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_max;
typedef struct epinow2_data_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_data_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_np_est_groups;
typedef struct epinow2_data_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_np_est_pos;
typedef struct epinow2_data_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_np_pmf;
typedef struct epinow2_data_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_data_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_params_groups;
typedef struct epinow2_data_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_params_lower;
typedef struct epinow2_data_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_params_mean;
typedef struct epinow2_data_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_params_sample;
typedef struct epinow2_data_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_params_sd;
typedef struct epinow2_data_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_prior_corr;
typedef struct epinow2_data_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_prior_log;
typedef struct epinow2_data_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_shift;
typedef struct epinow2_data_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_types_groups;
typedef struct epinow2_data_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_types_id;
typedef struct epinow2_data_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_types_p;
typedef struct epinow2_data_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_weight;
typedef struct epinow2_data_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_params_lower;
typedef struct epinow2_data_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_params_upper;
typedef struct epinow2_data_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_prior_dist;
typedef struct epinow2_data_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_prior_dist_params;
typedef struct epinow2_data_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_shifted_cases;
typedef struct epinow2_data_inputs {
  epinow2_data_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_data_inputs_rk_breakpoints rk_breakpoints;
  epinow2_data_inputs_rk_case_times rk_case_times;
  epinow2_data_inputs_rk_cases rk_cases;
  epinow2_data_inputs_rk_day_of_week rk_day_of_week;
  epinow2_data_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_data_inputs_rk_delay_max rk_delay_max;
  epinow2_data_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_data_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_data_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_data_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_data_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_data_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_data_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_data_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_data_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_data_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_data_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_data_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_data_inputs_rk_delay_shift rk_delay_shift;
  epinow2_data_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_data_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_data_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_data_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_data_inputs_rk_params_lower rk_params_lower;
  epinow2_data_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_data_inputs_rk_prior_dist rk_prior_dist;
  epinow2_data_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_data_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
} epinow2_data_inputs;
typedef struct epinow2_data_outputs_rk__rkppl_index_1 {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk__rkppl_index_1;
typedef struct epinow2_data_outputs_rk__rkppl_index_2 {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk__rkppl_index_2;
typedef struct epinow2_data_outputs_rk__rkppl_index_3 {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk__rkppl_index_3;
typedef struct epinow2_data_outputs_rk_delays_delay_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_delays_delay_rows;
typedef struct epinow2_data_outputs_rk_gp_basis {
  double* data;
  int64_t capacity;
  int64_t rows;
  int64_t cols;
} epinow2_data_outputs_rk_gp_basis;
typedef struct epinow2_data_outputs_rk_gp_harmonics {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_harmonics;
typedef struct epinow2_data_outputs_rk_gp_lambda {
  double* data;
  int64_t capacity;
  int64_t rows;
  int64_t cols;
} epinow2_data_outputs_rk_gp_lambda;
typedef struct epinow2_data_outputs_rk_observations_negbin_cases {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_observations_negbin_cases;
typedef struct epinow2_data_outputs_rk_observations_negbin_times {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_observations_negbin_times;
typedef struct epinow2_data_outputs_rk_observations_negbin_weights {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_observations_negbin_weights;
typedef struct epinow2_data_outputs_rk_observations_poisson_cases {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_observations_poisson_cases;
typedef struct epinow2_data_outputs_rk_observations_poisson_times {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_observations_poisson_times;
typedef struct epinow2_data_outputs_rk_observations_poisson_weights {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_observations_poisson_weights;
typedef struct epinow2_data_outputs_rk_params_gamma_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_params_gamma_rows;
typedef struct epinow2_data_outputs_rk_params_lognormal_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_params_lognormal_rows;
typedef struct epinow2_data_outputs_rk_params_normal_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_params_normal_rows;
typedef struct epinow2_data_outputs {
  epinow2_data_outputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_data_outputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_data_outputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_data_outputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_data_outputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_data_outputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_data_outputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_data_outputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_data_outputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_data_outputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_data_outputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_data_outputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_data_outputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_data_outputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_data_outputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_data_outputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_data_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_data(const epinow2_data_inputs* rk_inputs, epinow2_data_outputs* rk_outputs);
int epinow2_data_ws(rk_cpp_workspace* rk_workspace, const epinow2_data_inputs* rk_inputs, epinow2_data_outputs* rk_outputs);
rk_cpp_workspace* epinow2_data_workspace_new(void);
void epinow2_data_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_R_INCLUDED
#define RK_CPP_C_HEADER_epinow2_R_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_R_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_unconstrained;
typedef struct epinow2_R_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_accumulate;
typedef struct epinow2_R_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_breakpoints;
typedef struct epinow2_R_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_case_times;
typedef struct epinow2_R_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_cases;
typedef struct epinow2_R_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_day_of_week;
typedef struct epinow2_R_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_dist;
typedef struct epinow2_R_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_max;
typedef struct epinow2_R_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_R_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_np_est_groups;
typedef struct epinow2_R_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_np_est_pos;
typedef struct epinow2_R_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_np_pmf;
typedef struct epinow2_R_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_R_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_params_groups;
typedef struct epinow2_R_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_params_lower;
typedef struct epinow2_R_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_params_mean;
typedef struct epinow2_R_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_params_sample;
typedef struct epinow2_R_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_params_sd;
typedef struct epinow2_R_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_prior_corr;
typedef struct epinow2_R_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_prior_log;
typedef struct epinow2_R_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_shift;
typedef struct epinow2_R_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_types_groups;
typedef struct epinow2_R_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_types_id;
typedef struct epinow2_R_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_types_p;
typedef struct epinow2_R_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delay_weight;
typedef struct epinow2_R_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_params_lower;
typedef struct epinow2_R_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_params_upper;
typedef struct epinow2_R_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_prior_dist;
typedef struct epinow2_R_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_prior_dist_params;
typedef struct epinow2_R_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_shifted_cases;
typedef struct epinow2_R_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk__rkppl_index_1;
typedef struct epinow2_R_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk__rkppl_index_2;
typedef struct epinow2_R_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk__rkppl_index_3;
typedef struct epinow2_R_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_delays_delay_rows;
typedef struct epinow2_R_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_R_inputs_rk_gp_basis;
typedef struct epinow2_R_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_gp_harmonics;
typedef struct epinow2_R_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_R_inputs_rk_gp_lambda;
typedef struct epinow2_R_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_observations_negbin_cases;
typedef struct epinow2_R_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_observations_negbin_times;
typedef struct epinow2_R_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_observations_negbin_weights;
typedef struct epinow2_R_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_observations_poisson_cases;
typedef struct epinow2_R_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_observations_poisson_times;
typedef struct epinow2_R_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_R_inputs_rk_observations_poisson_weights;
typedef struct epinow2_R_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_params_gamma_rows;
typedef struct epinow2_R_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_params_lognormal_rows;
typedef struct epinow2_R_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_inputs_rk_params_normal_rows;
typedef struct epinow2_R_inputs {
  epinow2_R_inputs_rk_unconstrained rk_unconstrained;
  epinow2_R_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_R_inputs_rk_breakpoints rk_breakpoints;
  epinow2_R_inputs_rk_case_times rk_case_times;
  epinow2_R_inputs_rk_cases rk_cases;
  epinow2_R_inputs_rk_day_of_week rk_day_of_week;
  epinow2_R_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_R_inputs_rk_delay_max rk_delay_max;
  epinow2_R_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_R_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_R_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_R_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_R_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_R_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_R_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_R_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_R_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_R_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_R_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_R_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_R_inputs_rk_delay_shift rk_delay_shift;
  epinow2_R_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_R_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_R_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_R_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_R_inputs_rk_params_lower rk_params_lower;
  epinow2_R_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_R_inputs_rk_prior_dist rk_prior_dist;
  epinow2_R_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_R_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_R_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_R_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_R_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_R_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_R_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_R_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_R_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_R_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_R_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_R_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_R_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_R_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_R_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_R_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_R_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_R_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_R_inputs;
typedef struct epinow2_R_outputs_rk_R {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_R_outputs_rk_R;
typedef struct epinow2_R_outputs {
  epinow2_R_outputs_rk_R rk_R;
} epinow2_R_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_R(const epinow2_R_inputs* rk_inputs, epinow2_R_outputs* rk_outputs);
int epinow2_R_ws(rk_cpp_workspace* rk_workspace, const epinow2_R_inputs* rk_inputs, epinow2_R_outputs* rk_outputs);
rk_cpp_workspace* epinow2_R_workspace_new(void);
void epinow2_R_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_infections_INCLUDED
#define RK_CPP_C_HEADER_epinow2_infections_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_infections_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_unconstrained;
typedef struct epinow2_infections_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_accumulate;
typedef struct epinow2_infections_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_breakpoints;
typedef struct epinow2_infections_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_case_times;
typedef struct epinow2_infections_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_cases;
typedef struct epinow2_infections_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_day_of_week;
typedef struct epinow2_infections_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_dist;
typedef struct epinow2_infections_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_max;
typedef struct epinow2_infections_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_infections_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_np_est_groups;
typedef struct epinow2_infections_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_np_est_pos;
typedef struct epinow2_infections_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_np_pmf;
typedef struct epinow2_infections_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_infections_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_params_groups;
typedef struct epinow2_infections_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_params_lower;
typedef struct epinow2_infections_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_params_mean;
typedef struct epinow2_infections_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_params_sample;
typedef struct epinow2_infections_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_params_sd;
typedef struct epinow2_infections_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_prior_corr;
typedef struct epinow2_infections_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_prior_log;
typedef struct epinow2_infections_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_shift;
typedef struct epinow2_infections_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_types_groups;
typedef struct epinow2_infections_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_types_id;
typedef struct epinow2_infections_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_types_p;
typedef struct epinow2_infections_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delay_weight;
typedef struct epinow2_infections_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_params_lower;
typedef struct epinow2_infections_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_params_upper;
typedef struct epinow2_infections_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_prior_dist;
typedef struct epinow2_infections_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_prior_dist_params;
typedef struct epinow2_infections_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_shifted_cases;
typedef struct epinow2_infections_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk__rkppl_index_1;
typedef struct epinow2_infections_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk__rkppl_index_2;
typedef struct epinow2_infections_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk__rkppl_index_3;
typedef struct epinow2_infections_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_delays_delay_rows;
typedef struct epinow2_infections_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_infections_inputs_rk_gp_basis;
typedef struct epinow2_infections_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_gp_harmonics;
typedef struct epinow2_infections_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_infections_inputs_rk_gp_lambda;
typedef struct epinow2_infections_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_observations_negbin_cases;
typedef struct epinow2_infections_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_observations_negbin_times;
typedef struct epinow2_infections_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_observations_negbin_weights;
typedef struct epinow2_infections_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_observations_poisson_cases;
typedef struct epinow2_infections_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_observations_poisson_times;
typedef struct epinow2_infections_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_infections_inputs_rk_observations_poisson_weights;
typedef struct epinow2_infections_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_params_gamma_rows;
typedef struct epinow2_infections_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_params_lognormal_rows;
typedef struct epinow2_infections_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_infections_inputs_rk_params_normal_rows;
typedef struct epinow2_infections_inputs {
  epinow2_infections_inputs_rk_unconstrained rk_unconstrained;
  epinow2_infections_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_infections_inputs_rk_breakpoints rk_breakpoints;
  epinow2_infections_inputs_rk_case_times rk_case_times;
  epinow2_infections_inputs_rk_cases rk_cases;
  epinow2_infections_inputs_rk_day_of_week rk_day_of_week;
  epinow2_infections_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_infections_inputs_rk_delay_max rk_delay_max;
  epinow2_infections_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_infections_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_infections_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_infections_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_infections_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_infections_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_infections_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_infections_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_infections_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_infections_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_infections_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_infections_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_infections_inputs_rk_delay_shift rk_delay_shift;
  epinow2_infections_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_infections_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_infections_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_infections_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_infections_inputs_rk_params_lower rk_params_lower;
  epinow2_infections_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_infections_inputs_rk_prior_dist rk_prior_dist;
  epinow2_infections_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_infections_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_infections_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_infections_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_infections_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_infections_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_infections_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_infections_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_infections_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_infections_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_infections_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_infections_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_infections_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_infections_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_infections_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_infections_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_infections_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_infections_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_infections_inputs;
typedef struct epinow2_infections_outputs_rk_infections {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_infections_outputs_rk_infections;
typedef struct epinow2_infections_outputs {
  epinow2_infections_outputs_rk_infections rk_infections;
} epinow2_infections_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_infections(const epinow2_infections_inputs* rk_inputs, epinow2_infections_outputs* rk_outputs);
int epinow2_infections_ws(rk_cpp_workspace* rk_workspace, const epinow2_infections_inputs* rk_inputs, epinow2_infections_outputs* rk_outputs);
rk_cpp_workspace* epinow2_infections_workspace_new(void);
void epinow2_infections_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_reports_INCLUDED
#define RK_CPP_C_HEADER_epinow2_reports_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_reports_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_unconstrained;
typedef struct epinow2_reports_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_accumulate;
typedef struct epinow2_reports_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_breakpoints;
typedef struct epinow2_reports_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_case_times;
typedef struct epinow2_reports_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_cases;
typedef struct epinow2_reports_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_day_of_week;
typedef struct epinow2_reports_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_dist;
typedef struct epinow2_reports_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_max;
typedef struct epinow2_reports_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_reports_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_np_est_groups;
typedef struct epinow2_reports_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_np_est_pos;
typedef struct epinow2_reports_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_np_pmf;
typedef struct epinow2_reports_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_reports_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_params_groups;
typedef struct epinow2_reports_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_params_lower;
typedef struct epinow2_reports_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_params_mean;
typedef struct epinow2_reports_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_params_sample;
typedef struct epinow2_reports_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_params_sd;
typedef struct epinow2_reports_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_prior_corr;
typedef struct epinow2_reports_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_prior_log;
typedef struct epinow2_reports_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_shift;
typedef struct epinow2_reports_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_types_groups;
typedef struct epinow2_reports_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_types_id;
typedef struct epinow2_reports_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_types_p;
typedef struct epinow2_reports_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delay_weight;
typedef struct epinow2_reports_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_params_lower;
typedef struct epinow2_reports_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_params_upper;
typedef struct epinow2_reports_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_prior_dist;
typedef struct epinow2_reports_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_prior_dist_params;
typedef struct epinow2_reports_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_shifted_cases;
typedef struct epinow2_reports_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk__rkppl_index_1;
typedef struct epinow2_reports_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk__rkppl_index_2;
typedef struct epinow2_reports_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk__rkppl_index_3;
typedef struct epinow2_reports_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_delays_delay_rows;
typedef struct epinow2_reports_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_reports_inputs_rk_gp_basis;
typedef struct epinow2_reports_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_gp_harmonics;
typedef struct epinow2_reports_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_reports_inputs_rk_gp_lambda;
typedef struct epinow2_reports_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_observations_negbin_cases;
typedef struct epinow2_reports_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_observations_negbin_times;
typedef struct epinow2_reports_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_observations_negbin_weights;
typedef struct epinow2_reports_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_observations_poisson_cases;
typedef struct epinow2_reports_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_observations_poisson_times;
typedef struct epinow2_reports_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_reports_inputs_rk_observations_poisson_weights;
typedef struct epinow2_reports_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_params_gamma_rows;
typedef struct epinow2_reports_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_params_lognormal_rows;
typedef struct epinow2_reports_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_reports_inputs_rk_params_normal_rows;
typedef struct epinow2_reports_inputs {
  epinow2_reports_inputs_rk_unconstrained rk_unconstrained;
  epinow2_reports_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_reports_inputs_rk_breakpoints rk_breakpoints;
  epinow2_reports_inputs_rk_case_times rk_case_times;
  epinow2_reports_inputs_rk_cases rk_cases;
  epinow2_reports_inputs_rk_day_of_week rk_day_of_week;
  epinow2_reports_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_reports_inputs_rk_delay_max rk_delay_max;
  epinow2_reports_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_reports_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_reports_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_reports_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_reports_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_reports_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_reports_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_reports_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_reports_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_reports_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_reports_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_reports_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_reports_inputs_rk_delay_shift rk_delay_shift;
  epinow2_reports_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_reports_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_reports_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_reports_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_reports_inputs_rk_params_lower rk_params_lower;
  epinow2_reports_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_reports_inputs_rk_prior_dist rk_prior_dist;
  epinow2_reports_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_reports_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_reports_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_reports_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_reports_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_reports_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_reports_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_reports_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_reports_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_reports_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_reports_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_reports_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_reports_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_reports_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_reports_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_reports_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_reports_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_reports_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_reports_inputs;
typedef struct epinow2_reports_outputs_rk_reports {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_reports_outputs_rk_reports;
typedef struct epinow2_reports_outputs {
  epinow2_reports_outputs_rk_reports rk_reports;
} epinow2_reports_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_reports(const epinow2_reports_inputs* rk_inputs, epinow2_reports_outputs* rk_outputs);
int epinow2_reports_ws(rk_cpp_workspace* rk_workspace, const epinow2_reports_inputs* rk_inputs, epinow2_reports_outputs* rk_outputs);
rk_cpp_workspace* epinow2_reports_workspace_new(void);
void epinow2_reports_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_obs_reports_INCLUDED
#define RK_CPP_C_HEADER_epinow2_obs_reports_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_obs_reports_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_unconstrained;
typedef struct epinow2_obs_reports_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_accumulate;
typedef struct epinow2_obs_reports_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_breakpoints;
typedef struct epinow2_obs_reports_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_case_times;
typedef struct epinow2_obs_reports_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_cases;
typedef struct epinow2_obs_reports_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_day_of_week;
typedef struct epinow2_obs_reports_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_dist;
typedef struct epinow2_obs_reports_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_max;
typedef struct epinow2_obs_reports_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_obs_reports_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_np_est_groups;
typedef struct epinow2_obs_reports_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_np_est_pos;
typedef struct epinow2_obs_reports_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_np_pmf;
typedef struct epinow2_obs_reports_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_obs_reports_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_params_groups;
typedef struct epinow2_obs_reports_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_params_lower;
typedef struct epinow2_obs_reports_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_params_mean;
typedef struct epinow2_obs_reports_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_params_sample;
typedef struct epinow2_obs_reports_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_params_sd;
typedef struct epinow2_obs_reports_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_prior_corr;
typedef struct epinow2_obs_reports_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_prior_log;
typedef struct epinow2_obs_reports_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_shift;
typedef struct epinow2_obs_reports_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_types_groups;
typedef struct epinow2_obs_reports_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_types_id;
typedef struct epinow2_obs_reports_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_types_p;
typedef struct epinow2_obs_reports_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delay_weight;
typedef struct epinow2_obs_reports_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_params_lower;
typedef struct epinow2_obs_reports_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_params_upper;
typedef struct epinow2_obs_reports_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_prior_dist;
typedef struct epinow2_obs_reports_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_prior_dist_params;
typedef struct epinow2_obs_reports_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_shifted_cases;
typedef struct epinow2_obs_reports_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk__rkppl_index_1;
typedef struct epinow2_obs_reports_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk__rkppl_index_2;
typedef struct epinow2_obs_reports_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk__rkppl_index_3;
typedef struct epinow2_obs_reports_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_delays_delay_rows;
typedef struct epinow2_obs_reports_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_obs_reports_inputs_rk_gp_basis;
typedef struct epinow2_obs_reports_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_gp_harmonics;
typedef struct epinow2_obs_reports_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_obs_reports_inputs_rk_gp_lambda;
typedef struct epinow2_obs_reports_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_observations_negbin_cases;
typedef struct epinow2_obs_reports_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_observations_negbin_times;
typedef struct epinow2_obs_reports_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_observations_negbin_weights;
typedef struct epinow2_obs_reports_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_observations_poisson_cases;
typedef struct epinow2_obs_reports_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_observations_poisson_times;
typedef struct epinow2_obs_reports_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_observations_poisson_weights;
typedef struct epinow2_obs_reports_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_params_gamma_rows;
typedef struct epinow2_obs_reports_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_params_lognormal_rows;
typedef struct epinow2_obs_reports_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_obs_reports_inputs_rk_params_normal_rows;
typedef struct epinow2_obs_reports_inputs {
  epinow2_obs_reports_inputs_rk_unconstrained rk_unconstrained;
  epinow2_obs_reports_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_obs_reports_inputs_rk_breakpoints rk_breakpoints;
  epinow2_obs_reports_inputs_rk_case_times rk_case_times;
  epinow2_obs_reports_inputs_rk_cases rk_cases;
  epinow2_obs_reports_inputs_rk_day_of_week rk_day_of_week;
  epinow2_obs_reports_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_obs_reports_inputs_rk_delay_max rk_delay_max;
  epinow2_obs_reports_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_obs_reports_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_obs_reports_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_obs_reports_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_obs_reports_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_obs_reports_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_obs_reports_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_obs_reports_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_obs_reports_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_obs_reports_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_obs_reports_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_obs_reports_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_obs_reports_inputs_rk_delay_shift rk_delay_shift;
  epinow2_obs_reports_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_obs_reports_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_obs_reports_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_obs_reports_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_obs_reports_inputs_rk_params_lower rk_params_lower;
  epinow2_obs_reports_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_obs_reports_inputs_rk_prior_dist rk_prior_dist;
  epinow2_obs_reports_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_obs_reports_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_obs_reports_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_obs_reports_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_obs_reports_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_obs_reports_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_obs_reports_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_obs_reports_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_obs_reports_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_obs_reports_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_obs_reports_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_obs_reports_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_obs_reports_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_obs_reports_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_obs_reports_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_obs_reports_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_obs_reports_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_obs_reports_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_obs_reports_inputs;
typedef struct epinow2_obs_reports_outputs_rk_obs_reports {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_obs_reports_outputs_rk_obs_reports;
typedef struct epinow2_obs_reports_outputs {
  epinow2_obs_reports_outputs_rk_obs_reports rk_obs_reports;
} epinow2_obs_reports_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_obs_reports(const epinow2_obs_reports_inputs* rk_inputs, epinow2_obs_reports_outputs* rk_outputs);
int epinow2_obs_reports_ws(rk_cpp_workspace* rk_workspace, const epinow2_obs_reports_inputs* rk_inputs, epinow2_obs_reports_outputs* rk_outputs);
rk_cpp_workspace* epinow2_obs_reports_workspace_new(void);
void epinow2_obs_reports_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_R_adj_INCLUDED
#define RK_CPP_C_HEADER_epinow2_R_adj_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_R_adj_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_unconstrained;
typedef struct epinow2_R_adj_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_accumulate;
typedef struct epinow2_R_adj_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_breakpoints;
typedef struct epinow2_R_adj_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_case_times;
typedef struct epinow2_R_adj_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_cases;
typedef struct epinow2_R_adj_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_day_of_week;
typedef struct epinow2_R_adj_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_dist;
typedef struct epinow2_R_adj_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_max;
typedef struct epinow2_R_adj_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_R_adj_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_np_est_groups;
typedef struct epinow2_R_adj_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_np_est_pos;
typedef struct epinow2_R_adj_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_np_pmf;
typedef struct epinow2_R_adj_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_R_adj_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_params_groups;
typedef struct epinow2_R_adj_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_params_lower;
typedef struct epinow2_R_adj_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_params_mean;
typedef struct epinow2_R_adj_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_params_sample;
typedef struct epinow2_R_adj_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_params_sd;
typedef struct epinow2_R_adj_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_prior_corr;
typedef struct epinow2_R_adj_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_prior_log;
typedef struct epinow2_R_adj_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_shift;
typedef struct epinow2_R_adj_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_types_groups;
typedef struct epinow2_R_adj_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_types_id;
typedef struct epinow2_R_adj_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_types_p;
typedef struct epinow2_R_adj_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delay_weight;
typedef struct epinow2_R_adj_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_params_lower;
typedef struct epinow2_R_adj_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_params_upper;
typedef struct epinow2_R_adj_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_prior_dist;
typedef struct epinow2_R_adj_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_prior_dist_params;
typedef struct epinow2_R_adj_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_shifted_cases;
typedef struct epinow2_R_adj_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk__rkppl_index_1;
typedef struct epinow2_R_adj_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk__rkppl_index_2;
typedef struct epinow2_R_adj_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk__rkppl_index_3;
typedef struct epinow2_R_adj_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_delays_delay_rows;
typedef struct epinow2_R_adj_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_R_adj_inputs_rk_gp_basis;
typedef struct epinow2_R_adj_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_gp_harmonics;
typedef struct epinow2_R_adj_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_R_adj_inputs_rk_gp_lambda;
typedef struct epinow2_R_adj_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_observations_negbin_cases;
typedef struct epinow2_R_adj_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_observations_negbin_times;
typedef struct epinow2_R_adj_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_observations_negbin_weights;
typedef struct epinow2_R_adj_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_observations_poisson_cases;
typedef struct epinow2_R_adj_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_observations_poisson_times;
typedef struct epinow2_R_adj_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_observations_poisson_weights;
typedef struct epinow2_R_adj_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_params_gamma_rows;
typedef struct epinow2_R_adj_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_params_lognormal_rows;
typedef struct epinow2_R_adj_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_R_adj_inputs_rk_params_normal_rows;
typedef struct epinow2_R_adj_inputs {
  epinow2_R_adj_inputs_rk_unconstrained rk_unconstrained;
  epinow2_R_adj_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_R_adj_inputs_rk_breakpoints rk_breakpoints;
  epinow2_R_adj_inputs_rk_case_times rk_case_times;
  epinow2_R_adj_inputs_rk_cases rk_cases;
  epinow2_R_adj_inputs_rk_day_of_week rk_day_of_week;
  epinow2_R_adj_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_R_adj_inputs_rk_delay_max rk_delay_max;
  epinow2_R_adj_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_R_adj_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_R_adj_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_R_adj_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_R_adj_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_R_adj_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_R_adj_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_R_adj_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_R_adj_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_R_adj_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_R_adj_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_R_adj_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_R_adj_inputs_rk_delay_shift rk_delay_shift;
  epinow2_R_adj_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_R_adj_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_R_adj_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_R_adj_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_R_adj_inputs_rk_params_lower rk_params_lower;
  epinow2_R_adj_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_R_adj_inputs_rk_prior_dist rk_prior_dist;
  epinow2_R_adj_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_R_adj_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_R_adj_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_R_adj_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_R_adj_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_R_adj_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_R_adj_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_R_adj_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_R_adj_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_R_adj_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_R_adj_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_R_adj_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_R_adj_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_R_adj_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_R_adj_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_R_adj_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_R_adj_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_R_adj_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_R_adj_inputs;
typedef struct epinow2_R_adj_outputs_rk_R_adj {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_R_adj_outputs_rk_R_adj;
typedef struct epinow2_R_adj_outputs {
  epinow2_R_adj_outputs_rk_R_adj rk_R_adj;
} epinow2_R_adj_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_R_adj(const epinow2_R_adj_inputs* rk_inputs, epinow2_R_adj_outputs* rk_outputs);
int epinow2_R_adj_ws(rk_cpp_workspace* rk_workspace, const epinow2_R_adj_inputs* rk_inputs, epinow2_R_adj_outputs* rk_outputs);
rk_cpp_workspace* epinow2_R_adj_workspace_new(void);
void epinow2_R_adj_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_gen_R_INCLUDED
#define RK_CPP_C_HEADER_epinow2_gen_R_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_gen_R_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_unconstrained;
typedef struct epinow2_gen_R_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_accumulate;
typedef struct epinow2_gen_R_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_breakpoints;
typedef struct epinow2_gen_R_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_case_times;
typedef struct epinow2_gen_R_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_cases;
typedef struct epinow2_gen_R_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_day_of_week;
typedef struct epinow2_gen_R_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_dist;
typedef struct epinow2_gen_R_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_max;
typedef struct epinow2_gen_R_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_gen_R_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_np_est_groups;
typedef struct epinow2_gen_R_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_np_est_pos;
typedef struct epinow2_gen_R_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_np_pmf;
typedef struct epinow2_gen_R_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_gen_R_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_params_groups;
typedef struct epinow2_gen_R_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_params_lower;
typedef struct epinow2_gen_R_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_params_mean;
typedef struct epinow2_gen_R_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_params_sample;
typedef struct epinow2_gen_R_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_params_sd;
typedef struct epinow2_gen_R_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_prior_corr;
typedef struct epinow2_gen_R_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_prior_log;
typedef struct epinow2_gen_R_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_shift;
typedef struct epinow2_gen_R_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_types_groups;
typedef struct epinow2_gen_R_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_types_id;
typedef struct epinow2_gen_R_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_types_p;
typedef struct epinow2_gen_R_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delay_weight;
typedef struct epinow2_gen_R_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_params_lower;
typedef struct epinow2_gen_R_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_params_upper;
typedef struct epinow2_gen_R_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_prior_dist;
typedef struct epinow2_gen_R_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_prior_dist_params;
typedef struct epinow2_gen_R_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_shifted_cases;
typedef struct epinow2_gen_R_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk__rkppl_index_1;
typedef struct epinow2_gen_R_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk__rkppl_index_2;
typedef struct epinow2_gen_R_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk__rkppl_index_3;
typedef struct epinow2_gen_R_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_delays_delay_rows;
typedef struct epinow2_gen_R_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_gen_R_inputs_rk_gp_basis;
typedef struct epinow2_gen_R_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_gp_harmonics;
typedef struct epinow2_gen_R_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_gen_R_inputs_rk_gp_lambda;
typedef struct epinow2_gen_R_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_observations_negbin_cases;
typedef struct epinow2_gen_R_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_observations_negbin_times;
typedef struct epinow2_gen_R_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_observations_negbin_weights;
typedef struct epinow2_gen_R_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_observations_poisson_cases;
typedef struct epinow2_gen_R_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_observations_poisson_times;
typedef struct epinow2_gen_R_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_observations_poisson_weights;
typedef struct epinow2_gen_R_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_params_gamma_rows;
typedef struct epinow2_gen_R_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_params_lognormal_rows;
typedef struct epinow2_gen_R_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_gen_R_inputs_rk_params_normal_rows;
typedef struct epinow2_gen_R_inputs {
  epinow2_gen_R_inputs_rk_unconstrained rk_unconstrained;
  epinow2_gen_R_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_gen_R_inputs_rk_breakpoints rk_breakpoints;
  epinow2_gen_R_inputs_rk_case_times rk_case_times;
  epinow2_gen_R_inputs_rk_cases rk_cases;
  epinow2_gen_R_inputs_rk_day_of_week rk_day_of_week;
  epinow2_gen_R_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_gen_R_inputs_rk_delay_max rk_delay_max;
  epinow2_gen_R_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_gen_R_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_gen_R_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_gen_R_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_gen_R_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_gen_R_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_gen_R_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_gen_R_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_gen_R_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_gen_R_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_gen_R_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_gen_R_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_gen_R_inputs_rk_delay_shift rk_delay_shift;
  epinow2_gen_R_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_gen_R_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_gen_R_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_gen_R_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_gen_R_inputs_rk_params_lower rk_params_lower;
  epinow2_gen_R_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_gen_R_inputs_rk_prior_dist rk_prior_dist;
  epinow2_gen_R_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_gen_R_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_gen_R_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_gen_R_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_gen_R_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_gen_R_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_gen_R_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_gen_R_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_gen_R_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_gen_R_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_gen_R_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_gen_R_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_gen_R_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_gen_R_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_gen_R_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_gen_R_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_gen_R_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_gen_R_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_gen_R_inputs;
typedef struct epinow2_gen_R_outputs_rk_gen_R {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_gen_R_outputs_rk_gen_R;
typedef struct epinow2_gen_R_outputs {
  epinow2_gen_R_outputs_rk_gen_R rk_gen_R;
} epinow2_gen_R_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_gen_R(const epinow2_gen_R_inputs* rk_inputs, epinow2_gen_R_outputs* rk_outputs);
int epinow2_gen_R_ws(rk_cpp_workspace* rk_workspace, const epinow2_gen_R_inputs* rk_inputs, epinow2_gen_R_outputs* rk_outputs);
rk_cpp_workspace* epinow2_gen_R_workspace_new(void);
void epinow2_gen_R_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_r_INCLUDED
#define RK_CPP_C_HEADER_epinow2_r_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_r_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_unconstrained;
typedef struct epinow2_r_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_accumulate;
typedef struct epinow2_r_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_breakpoints;
typedef struct epinow2_r_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_case_times;
typedef struct epinow2_r_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_cases;
typedef struct epinow2_r_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_day_of_week;
typedef struct epinow2_r_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_dist;
typedef struct epinow2_r_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_max;
typedef struct epinow2_r_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_r_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_np_est_groups;
typedef struct epinow2_r_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_np_est_pos;
typedef struct epinow2_r_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_np_pmf;
typedef struct epinow2_r_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_r_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_params_groups;
typedef struct epinow2_r_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_params_lower;
typedef struct epinow2_r_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_params_mean;
typedef struct epinow2_r_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_params_sample;
typedef struct epinow2_r_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_params_sd;
typedef struct epinow2_r_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_prior_corr;
typedef struct epinow2_r_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_prior_log;
typedef struct epinow2_r_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_shift;
typedef struct epinow2_r_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_types_groups;
typedef struct epinow2_r_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_types_id;
typedef struct epinow2_r_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_types_p;
typedef struct epinow2_r_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delay_weight;
typedef struct epinow2_r_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_params_lower;
typedef struct epinow2_r_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_params_upper;
typedef struct epinow2_r_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_prior_dist;
typedef struct epinow2_r_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_prior_dist_params;
typedef struct epinow2_r_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_shifted_cases;
typedef struct epinow2_r_inputs_rk__rkppl_index_1 {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk__rkppl_index_1;
typedef struct epinow2_r_inputs_rk__rkppl_index_2 {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk__rkppl_index_2;
typedef struct epinow2_r_inputs_rk__rkppl_index_3 {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk__rkppl_index_3;
typedef struct epinow2_r_inputs_rk_delays_delay_rows {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_delays_delay_rows;
typedef struct epinow2_r_inputs_rk_gp_basis {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_r_inputs_rk_gp_basis;
typedef struct epinow2_r_inputs_rk_gp_harmonics {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_gp_harmonics;
typedef struct epinow2_r_inputs_rk_gp_lambda {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_r_inputs_rk_gp_lambda;
typedef struct epinow2_r_inputs_rk_observations_negbin_cases {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_observations_negbin_cases;
typedef struct epinow2_r_inputs_rk_observations_negbin_times {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_observations_negbin_times;
typedef struct epinow2_r_inputs_rk_observations_negbin_weights {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_observations_negbin_weights;
typedef struct epinow2_r_inputs_rk_observations_poisson_cases {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_observations_poisson_cases;
typedef struct epinow2_r_inputs_rk_observations_poisson_times {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_observations_poisson_times;
typedef struct epinow2_r_inputs_rk_observations_poisson_weights {
  const double* data;
  int64_t length;
} epinow2_r_inputs_rk_observations_poisson_weights;
typedef struct epinow2_r_inputs_rk_params_gamma_rows {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_params_gamma_rows;
typedef struct epinow2_r_inputs_rk_params_lognormal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_params_lognormal_rows;
typedef struct epinow2_r_inputs_rk_params_normal_rows {
  const int64_t* data;
  int64_t length;
} epinow2_r_inputs_rk_params_normal_rows;
typedef struct epinow2_r_inputs {
  epinow2_r_inputs_rk_unconstrained rk_unconstrained;
  epinow2_r_inputs_rk_accumulate rk_accumulate;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_prior;
  int64_t rk_bp_n;
  double rk_bp_prior_sd;
  epinow2_r_inputs_rk_breakpoints rk_breakpoints;
  epinow2_r_inputs_rk_case_times rk_case_times;
  epinow2_r_inputs_rk_cases rk_cases;
  epinow2_r_inputs_rk_day_of_week rk_day_of_week;
  epinow2_r_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_generation_time;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_r_inputs_rk_delay_max rk_delay_max;
  epinow2_r_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_r_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_r_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_r_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_r_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_r_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_r_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_r_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_r_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_r_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_r_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_r_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_r_inputs_rk_delay_shift rk_delay_shift;
  epinow2_r_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_r_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_r_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_r_inputs_rk_delay_weight rk_delay_weight;
  int64_t rk_estimate_r;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_M;
  int64_t rk_gp_fixed_from;
  bool rk_gp_future_fixed;
  bool rk_gp_on;
  bool rk_gp_stationary;
  int64_t rk_gp_type;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_sd;
  int64_t rk_initial_window;
  int64_t rk_n_centre;
  int64_t rk_n_time;
  double rk_nu;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_r_inputs_rk_params_lower rk_params_lower;
  epinow2_r_inputs_rk_params_upper rk_params_upper;
  double rk_pop;
  double rk_pop_floor;
  epinow2_r_inputs_rk_prior_dist rk_prior_dist;
  epinow2_r_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  int64_t rk_rt_prior_dist;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_seeding_time;
  epinow2_r_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  double rk_w0;
  int64_t rk_week_effect;
  epinow2_r_inputs_rk__rkppl_index_1 rk__rkppl_index_1;
  epinow2_r_inputs_rk__rkppl_index_2 rk__rkppl_index_2;
  epinow2_r_inputs_rk__rkppl_index_3 rk__rkppl_index_3;
  epinow2_r_inputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  epinow2_r_inputs_rk_gp_basis rk_gp_basis;
  int64_t rk_gp_dimension;
  epinow2_r_inputs_rk_gp_harmonics rk_gp_harmonics;
  epinow2_r_inputs_rk_gp_lambda rk_gp_lambda;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_eta;
  int64_t rk_n_np_values;
  bool rk_observations_negbin;
  epinow2_r_inputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_r_inputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_r_inputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_r_inputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_r_inputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_r_inputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_r_inputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_r_inputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_r_inputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_r_inputs;
typedef struct epinow2_r_outputs_rk_r {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_r_outputs_rk_r;
typedef struct epinow2_r_outputs {
  epinow2_r_outputs_rk_r rk_r;
} epinow2_r_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_r(const epinow2_r_inputs* rk_inputs, epinow2_r_outputs* rk_outputs);
int epinow2_r_ws(rk_cpp_workspace* rk_workspace, const epinow2_r_inputs* rk_inputs, epinow2_r_outputs* rk_outputs);
rk_cpp_workspace* epinow2_r_workspace_new(void);
void epinow2_r_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_secondary_lp_INCLUDED
#define RK_CPP_C_HEADER_epinow2_secondary_lp_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif

#ifdef __cplusplus
extern "C" {
#endif
int epinow2_secondary_lp(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, const double* rk_delay_params_lower_data, int64_t rk_delay_params_lower_size, const double* rk_delay_params_mean_data, int64_t rk_delay_params_mean_size, const double* rk_delay_params_sd_data, int64_t rk_delay_params_sd_size, const double* rk_delay_prior_corr_data, int64_t rk_delay_prior_corr_size, const int64_t* rk_delay_prior_log_data, int64_t rk_delay_prior_log_size, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const int64_t* rk_delay_weight_data, int64_t rk_delay_weight_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, bool rk_obs_scale, double rk_obs_weight, int64_t rk_observation_family, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_params_upper_data, int64_t rk_params_upper_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_dist_data, int64_t rk_prior_dist_size, const double* rk_prior_dist_params_data, int64_t rk_prior_dist_params_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const int64_t* rk_delays_delay_rows_data, int64_t rk_delays_delay_rows_size, int64_t rk_delays_n_np_values, bool rk_observations_negbin, const int64_t* rk_observations_negbin_cases_data, int64_t rk_observations_negbin_cases_size, const int64_t* rk_observations_negbin_times_data, int64_t rk_observations_negbin_times_size, const double* rk_observations_negbin_weights_data, int64_t rk_observations_negbin_weights_size, const int64_t* rk_observations_poisson_cases_data, int64_t rk_observations_poisson_cases_size, const int64_t* rk_observations_poisson_times_data, int64_t rk_observations_poisson_times_size, const double* rk_observations_poisson_weights_data, int64_t rk_observations_poisson_weights_size, const int64_t* rk_params_gamma_rows_data, int64_t rk_params_gamma_rows_size, const int64_t* rk_params_lognormal_rows_data, int64_t rk_params_lognormal_rows_size, const int64_t* rk_params_normal_rows_data, int64_t rk_params_normal_rows_size, double rk__ppl_lnorm_observations_negbin_cases_resp, double rk__ppl_lnorm_observations_poisson_cases_resp, double* rk_result_data);
int epinow2_secondary_lp_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, const double* rk_delay_params_lower_data, int64_t rk_delay_params_lower_size, const double* rk_delay_params_mean_data, int64_t rk_delay_params_mean_size, const double* rk_delay_params_sd_data, int64_t rk_delay_params_sd_size, const double* rk_delay_prior_corr_data, int64_t rk_delay_prior_corr_size, const int64_t* rk_delay_prior_log_data, int64_t rk_delay_prior_log_size, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const int64_t* rk_delay_weight_data, int64_t rk_delay_weight_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, bool rk_obs_scale, double rk_obs_weight, int64_t rk_observation_family, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_params_upper_data, int64_t rk_params_upper_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_dist_data, int64_t rk_prior_dist_size, const double* rk_prior_dist_params_data, int64_t rk_prior_dist_params_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const int64_t* rk_delays_delay_rows_data, int64_t rk_delays_delay_rows_size, int64_t rk_delays_n_np_values, bool rk_observations_negbin, const int64_t* rk_observations_negbin_cases_data, int64_t rk_observations_negbin_cases_size, const int64_t* rk_observations_negbin_times_data, int64_t rk_observations_negbin_times_size, const double* rk_observations_negbin_weights_data, int64_t rk_observations_negbin_weights_size, const int64_t* rk_observations_poisson_cases_data, int64_t rk_observations_poisson_cases_size, const int64_t* rk_observations_poisson_times_data, int64_t rk_observations_poisson_times_size, const double* rk_observations_poisson_weights_data, int64_t rk_observations_poisson_weights_size, const int64_t* rk_params_gamma_rows_data, int64_t rk_params_gamma_rows_size, const int64_t* rk_params_lognormal_rows_data, int64_t rk_params_lognormal_rows_size, const int64_t* rk_params_normal_rows_data, int64_t rk_params_normal_rows_size, double rk__ppl_lnorm_observations_negbin_cases_resp, double rk__ppl_lnorm_observations_poisson_cases_resp, double* rk_result_data);
rk_cpp_workspace* epinow2_secondary_lp_workspace_new(void);
void epinow2_secondary_lp_workspace_free(rk_cpp_workspace* rk_workspace);
int epinow2_secondary_lp_gradient(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, const double* rk_delay_params_lower_data, int64_t rk_delay_params_lower_size, const double* rk_delay_params_mean_data, int64_t rk_delay_params_mean_size, const double* rk_delay_params_sd_data, int64_t rk_delay_params_sd_size, const double* rk_delay_prior_corr_data, int64_t rk_delay_prior_corr_size, const int64_t* rk_delay_prior_log_data, int64_t rk_delay_prior_log_size, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const int64_t* rk_delay_weight_data, int64_t rk_delay_weight_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, bool rk_obs_scale, double rk_obs_weight, int64_t rk_observation_family, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_params_upper_data, int64_t rk_params_upper_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_dist_data, int64_t rk_prior_dist_size, const double* rk_prior_dist_params_data, int64_t rk_prior_dist_params_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const int64_t* rk_delays_delay_rows_data, int64_t rk_delays_delay_rows_size, int64_t rk_delays_n_np_values, bool rk_observations_negbin, const int64_t* rk_observations_negbin_cases_data, int64_t rk_observations_negbin_cases_size, const int64_t* rk_observations_negbin_times_data, int64_t rk_observations_negbin_times_size, const double* rk_observations_negbin_weights_data, int64_t rk_observations_negbin_weights_size, const int64_t* rk_observations_poisson_cases_data, int64_t rk_observations_poisson_cases_size, const int64_t* rk_observations_poisson_times_data, int64_t rk_observations_poisson_times_size, const double* rk_observations_poisson_weights_data, int64_t rk_observations_poisson_weights_size, const int64_t* rk_params_gamma_rows_data, int64_t rk_params_gamma_rows_size, const int64_t* rk_params_lognormal_rows_data, int64_t rk_params_lognormal_rows_size, const int64_t* rk_params_normal_rows_data, int64_t rk_params_normal_rows_size, double rk__ppl_lnorm_observations_negbin_cases_resp, double rk__ppl_lnorm_observations_poisson_cases_resp, double* rk_result_data, double* rk_unconstrained_gradient);
int epinow2_secondary_lp_gradient_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, const double* rk_delay_params_lower_data, int64_t rk_delay_params_lower_size, const double* rk_delay_params_mean_data, int64_t rk_delay_params_mean_size, const double* rk_delay_params_sd_data, int64_t rk_delay_params_sd_size, const double* rk_delay_prior_corr_data, int64_t rk_delay_prior_corr_size, const int64_t* rk_delay_prior_log_data, int64_t rk_delay_prior_log_size, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const int64_t* rk_delay_weight_data, int64_t rk_delay_weight_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, bool rk_obs_scale, double rk_obs_weight, int64_t rk_observation_family, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_params_upper_data, int64_t rk_params_upper_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_dist_data, int64_t rk_prior_dist_size, const double* rk_prior_dist_params_data, int64_t rk_prior_dist_params_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const int64_t* rk_delays_delay_rows_data, int64_t rk_delays_delay_rows_size, int64_t rk_delays_n_np_values, bool rk_observations_negbin, const int64_t* rk_observations_negbin_cases_data, int64_t rk_observations_negbin_cases_size, const int64_t* rk_observations_negbin_times_data, int64_t rk_observations_negbin_times_size, const double* rk_observations_negbin_weights_data, int64_t rk_observations_negbin_weights_size, const int64_t* rk_observations_poisson_cases_data, int64_t rk_observations_poisson_cases_size, const int64_t* rk_observations_poisson_times_data, int64_t rk_observations_poisson_times_size, const double* rk_observations_poisson_weights_data, int64_t rk_observations_poisson_weights_size, const int64_t* rk_params_gamma_rows_data, int64_t rk_params_gamma_rows_size, const int64_t* rk_params_lognormal_rows_data, int64_t rk_params_lognormal_rows_size, const int64_t* rk_params_normal_rows_data, int64_t rk_params_normal_rows_size, double rk__ppl_lnorm_observations_negbin_cases_resp, double rk__ppl_lnorm_observations_poisson_cases_resp, double* rk_result_data, double* rk_unconstrained_gradient);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_secondary_data_INCLUDED
#define RK_CPP_C_HEADER_epinow2_secondary_data_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_secondary_data_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_accumulate;
typedef struct epinow2_secondary_data_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_case_times;
typedef struct epinow2_secondary_data_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_cases;
typedef struct epinow2_secondary_data_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_day_of_week;
typedef struct epinow2_secondary_data_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_dist;
typedef struct epinow2_secondary_data_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_max;
typedef struct epinow2_secondary_data_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_secondary_data_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_np_est_groups;
typedef struct epinow2_secondary_data_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_np_est_pos;
typedef struct epinow2_secondary_data_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_np_pmf;
typedef struct epinow2_secondary_data_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_secondary_data_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_params_groups;
typedef struct epinow2_secondary_data_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_params_lower;
typedef struct epinow2_secondary_data_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_params_mean;
typedef struct epinow2_secondary_data_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_params_sd;
typedef struct epinow2_secondary_data_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_prior_corr;
typedef struct epinow2_secondary_data_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_prior_log;
typedef struct epinow2_secondary_data_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_shift;
typedef struct epinow2_secondary_data_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_types_groups;
typedef struct epinow2_secondary_data_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_types_id;
typedef struct epinow2_secondary_data_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_types_p;
typedef struct epinow2_secondary_data_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_delay_weight;
typedef struct epinow2_secondary_data_inputs_rk_obs {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_obs;
typedef struct epinow2_secondary_data_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_params_lower;
typedef struct epinow2_secondary_data_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_params_upper;
typedef struct epinow2_secondary_data_inputs_rk_primary {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_primary;
typedef struct epinow2_secondary_data_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_prior_dist;
typedef struct epinow2_secondary_data_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_prior_dist_params;
typedef struct epinow2_secondary_data_inputs {
  epinow2_secondary_data_inputs_rk_accumulate rk_accumulate;
  bool rk_any_accumulate;
  epinow2_secondary_data_inputs_rk_case_times rk_case_times;
  epinow2_secondary_data_inputs_rk_cases rk_cases;
  bool rk_cumulative;
  bool rk_current;
  epinow2_secondary_data_inputs_rk_day_of_week rk_day_of_week;
  epinow2_secondary_data_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_secondary_data_inputs_rk_delay_max rk_delay_max;
  epinow2_secondary_data_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_secondary_data_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_secondary_data_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_secondary_data_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_secondary_data_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_secondary_data_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_secondary_data_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_secondary_data_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_secondary_data_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_secondary_data_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_secondary_data_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_secondary_data_inputs_rk_delay_shift rk_delay_shift;
  epinow2_secondary_data_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_secondary_data_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_secondary_data_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_secondary_data_inputs_rk_delay_weight rk_delay_weight;
  double rk_fraction_observed;
  bool rk_historic;
  int64_t rk_n_time;
  epinow2_secondary_data_inputs_rk_obs rk_obs;
  bool rk_obs_scale;
  double rk_obs_weight;
  int64_t rk_observation_family;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  epinow2_secondary_data_inputs_rk_params_lower rk_params_lower;
  epinow2_secondary_data_inputs_rk_params_upper rk_params_upper;
  int64_t rk_predict;
  epinow2_secondary_data_inputs_rk_primary rk_primary;
  bool rk_primary_current_additive;
  bool rk_primary_hist_additive;
  epinow2_secondary_data_inputs_rk_prior_dist rk_prior_dist;
  epinow2_secondary_data_inputs_rk_prior_dist_params rk_prior_dist_params;
  double rk_reporting_overdispersion;
  int64_t rk_week_effect;
} epinow2_secondary_data_inputs;
typedef struct epinow2_secondary_data_outputs_rk_delays_delay_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_delays_delay_rows;
typedef struct epinow2_secondary_data_outputs_rk_observations_negbin_cases {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_observations_negbin_cases;
typedef struct epinow2_secondary_data_outputs_rk_observations_negbin_times {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_observations_negbin_times;
typedef struct epinow2_secondary_data_outputs_rk_observations_negbin_weights {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_observations_negbin_weights;
typedef struct epinow2_secondary_data_outputs_rk_observations_poisson_cases {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_observations_poisson_cases;
typedef struct epinow2_secondary_data_outputs_rk_observations_poisson_times {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_observations_poisson_times;
typedef struct epinow2_secondary_data_outputs_rk_observations_poisson_weights {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_observations_poisson_weights;
typedef struct epinow2_secondary_data_outputs_rk_params_gamma_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_params_gamma_rows;
typedef struct epinow2_secondary_data_outputs_rk_params_lognormal_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_params_lognormal_rows;
typedef struct epinow2_secondary_data_outputs_rk_params_normal_rows {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_params_normal_rows;
typedef struct epinow2_secondary_data_outputs {
  epinow2_secondary_data_outputs_rk_delays_delay_rows rk_delays_delay_rows;
  int64_t rk_delays_n_np_values;
  bool rk_observations_negbin;
  epinow2_secondary_data_outputs_rk_observations_negbin_cases rk_observations_negbin_cases;
  epinow2_secondary_data_outputs_rk_observations_negbin_times rk_observations_negbin_times;
  epinow2_secondary_data_outputs_rk_observations_negbin_weights rk_observations_negbin_weights;
  epinow2_secondary_data_outputs_rk_observations_poisson_cases rk_observations_poisson_cases;
  epinow2_secondary_data_outputs_rk_observations_poisson_times rk_observations_poisson_times;
  epinow2_secondary_data_outputs_rk_observations_poisson_weights rk_observations_poisson_weights;
  epinow2_secondary_data_outputs_rk_params_gamma_rows rk_params_gamma_rows;
  epinow2_secondary_data_outputs_rk_params_lognormal_rows rk_params_lognormal_rows;
  epinow2_secondary_data_outputs_rk_params_normal_rows rk_params_normal_rows;
  double rk__ppl_lnorm_observations_negbin_cases_resp;
  double rk__ppl_lnorm_observations_poisson_cases_resp;
} epinow2_secondary_data_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_secondary_data(const epinow2_secondary_data_inputs* rk_inputs, epinow2_secondary_data_outputs* rk_outputs);
int epinow2_secondary_data_ws(rk_cpp_workspace* rk_workspace, const epinow2_secondary_data_inputs* rk_inputs, epinow2_secondary_data_outputs* rk_outputs);
rk_cpp_workspace* epinow2_secondary_data_workspace_new(void);
void epinow2_secondary_data_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_secondary_INCLUDED
#define RK_CPP_C_HEADER_epinow2_secondary_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif

#ifdef __cplusplus
extern "C" {
#endif
int epinow2_secondary(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, const double* rk_delay_params_lower_data, int64_t rk_delay_params_lower_size, const double* rk_delay_params_mean_data, int64_t rk_delay_params_mean_size, const double* rk_delay_params_sd_data, int64_t rk_delay_params_sd_size, const double* rk_delay_prior_corr_data, int64_t rk_delay_prior_corr_size, const int64_t* rk_delay_prior_log_data, int64_t rk_delay_prior_log_size, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const int64_t* rk_delay_weight_data, int64_t rk_delay_weight_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, bool rk_obs_scale, double rk_obs_weight, int64_t rk_observation_family, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_params_upper_data, int64_t rk_params_upper_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_dist_data, int64_t rk_prior_dist_size, const double* rk_prior_dist_params_data, int64_t rk_prior_dist_params_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const int64_t* rk_delays_delay_rows_data, int64_t rk_delays_delay_rows_size, int64_t rk_delays_n_np_values, bool rk_observations_negbin, const int64_t* rk_observations_negbin_cases_data, int64_t rk_observations_negbin_cases_size, const int64_t* rk_observations_negbin_times_data, int64_t rk_observations_negbin_times_size, const double* rk_observations_negbin_weights_data, int64_t rk_observations_negbin_weights_size, const int64_t* rk_observations_poisson_cases_data, int64_t rk_observations_poisson_cases_size, const int64_t* rk_observations_poisson_times_data, int64_t rk_observations_poisson_times_size, const double* rk_observations_poisson_weights_data, int64_t rk_observations_poisson_weights_size, const int64_t* rk_params_gamma_rows_data, int64_t rk_params_gamma_rows_size, const int64_t* rk_params_lognormal_rows_data, int64_t rk_params_lognormal_rows_size, const int64_t* rk_params_normal_rows_data, int64_t rk_params_normal_rows_size, double rk__ppl_lnorm_observations_negbin_cases_resp, double rk__ppl_lnorm_observations_poisson_cases_resp, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
int epinow2_secondary_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, const double* rk_delay_params_lower_data, int64_t rk_delay_params_lower_size, const double* rk_delay_params_mean_data, int64_t rk_delay_params_mean_size, const double* rk_delay_params_sd_data, int64_t rk_delay_params_sd_size, const double* rk_delay_prior_corr_data, int64_t rk_delay_prior_corr_size, const int64_t* rk_delay_prior_log_data, int64_t rk_delay_prior_log_size, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const int64_t* rk_delay_weight_data, int64_t rk_delay_weight_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, bool rk_obs_scale, double rk_obs_weight, int64_t rk_observation_family, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_params_upper_data, int64_t rk_params_upper_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_dist_data, int64_t rk_prior_dist_size, const double* rk_prior_dist_params_data, int64_t rk_prior_dist_params_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const int64_t* rk_delays_delay_rows_data, int64_t rk_delays_delay_rows_size, int64_t rk_delays_n_np_values, bool rk_observations_negbin, const int64_t* rk_observations_negbin_cases_data, int64_t rk_observations_negbin_cases_size, const int64_t* rk_observations_negbin_times_data, int64_t rk_observations_negbin_times_size, const double* rk_observations_negbin_weights_data, int64_t rk_observations_negbin_weights_size, const int64_t* rk_observations_poisson_cases_data, int64_t rk_observations_poisson_cases_size, const int64_t* rk_observations_poisson_times_data, int64_t rk_observations_poisson_times_size, const double* rk_observations_poisson_weights_data, int64_t rk_observations_poisson_weights_size, const int64_t* rk_params_gamma_rows_data, int64_t rk_params_gamma_rows_size, const int64_t* rk_params_lognormal_rows_data, int64_t rk_params_lognormal_rows_size, const int64_t* rk_params_normal_rows_data, int64_t rk_params_normal_rows_size, double rk__ppl_lnorm_observations_negbin_cases_resp, double rk__ppl_lnorm_observations_poisson_cases_resp, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
rk_cpp_workspace* epinow2_secondary_workspace_new(void);
void epinow2_secondary_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif
