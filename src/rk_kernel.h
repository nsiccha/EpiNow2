#ifndef RK_CPP_C_HEADER_epinow2_inputs_INCLUDED
#define RK_CPP_C_HEADER_epinow2_inputs_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_inputs_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_params_lower;
typedef struct epinow2_inputs_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_params_mean;
typedef struct epinow2_inputs_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_params_sd;
typedef struct epinow2_inputs_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_params_groups;
typedef struct epinow2_inputs_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_weight;
typedef struct epinow2_inputs_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_prior_log;
typedef struct epinow2_inputs_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_prior_corr;
typedef struct epinow2_inputs_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_inputs_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_inputs_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_params_lower;
typedef struct epinow2_inputs_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_params_upper;
typedef struct epinow2_inputs_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_inputs_inputs_rk_prior_dist;
typedef struct epinow2_inputs_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_inputs_inputs_rk_prior_dist_params;
typedef struct epinow2_inputs_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_inputs_inputs_rk_cases;
typedef struct epinow2_inputs_inputs_rk_breakpoints {
  const int64_t* data;
  int64_t length;
} epinow2_inputs_inputs_rk_breakpoints;
typedef struct epinow2_inputs_inputs {
  epinow2_inputs_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_inputs_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_inputs_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_inputs_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_inputs_inputs_rk_delay_weight rk_delay_weight;
  epinow2_inputs_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_inputs_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_inputs_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_inputs_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_inputs_inputs_rk_params_lower rk_params_lower;
  epinow2_inputs_inputs_rk_params_upper rk_params_upper;
  epinow2_inputs_inputs_rk_prior_dist rk_prior_dist;
  epinow2_inputs_inputs_rk_prior_dist_params rk_prior_dist_params;
  int64_t rk_observation_family;
  double rk_obs_weight;
  epinow2_inputs_inputs_rk_cases rk_cases;
  int64_t rk_n_time;
  int64_t rk_n_centre;
  int64_t rk_seeding_time;
  int64_t rk_estimate_r;
  bool rk_gp_on;
  int64_t rk_gp_type;
  double rk_nu;
  int64_t rk_gp_M;
  double rk_w0;
  bool rk_gp_stationary;
  bool rk_gp_future_fixed;
  int64_t rk_gp_fixed_from;
  int64_t rk_bp_n;
  epinow2_inputs_inputs_rk_breakpoints rk_breakpoints;
  int64_t rk_rt_prior_dist;
  double rk_rt_sdlog;
  int64_t rk_initial_window;
  int64_t rk_delay_id_generation_time;
} epinow2_inputs_inputs;
typedef struct epinow2_inputs_outputs_rk_active_idx {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_active_idx;
typedef struct epinow2_inputs_outputs_rk_bp_week {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_bp_week;
typedef struct epinow2_inputs_outputs_rk_dp_bvn_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_bvn_mean;
typedef struct epinow2_inputs_outputs_rk_dp_bvn_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_bvn_pos;
typedef struct epinow2_inputs_outputs_rk_dp_bvn_rho {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_bvn_rho;
typedef struct epinow2_inputs_outputs_rk_dp_bvn_s1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_bvn_s1;
typedef struct epinow2_inputs_outputs_rk_dp_bvn_s2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_bvn_s2;
typedef struct epinow2_inputs_outputs_rk_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_flat_lo;
typedef struct epinow2_inputs_outputs_rk_dp_flat_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_flat_pos;
typedef struct epinow2_inputs_outputs_rk_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_free_mean;
typedef struct epinow2_inputs_outputs_rk_dp_free_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_free_pos;
typedef struct epinow2_inputs_outputs_rk_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_free_sd;
typedef struct epinow2_inputs_outputs_rk_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_pos_mean;
typedef struct epinow2_inputs_outputs_rk_dp_pos_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_pos_pos;
typedef struct epinow2_inputs_outputs_rk_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_dp_pos_sd;
typedef struct epinow2_inputs_outputs_rk_gp_step {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_gp_step;
typedef struct epinow2_inputs_outputs_rk_obs_weights {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_obs_weights;
typedef struct epinow2_inputs_outputs_rk_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_params_hi;
typedef struct epinow2_inputs_outputs_rk_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_params_lo;
typedef struct epinow2_inputs_outputs_rk_past_idx {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_past_idx;
typedef struct epinow2_inputs_outputs_rk_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_prior_code;
typedef struct epinow2_inputs_outputs_rk_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_prior_gamma_scale;
typedef struct epinow2_inputs_outputs_rk_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_prior_p1;
typedef struct epinow2_inputs_outputs_rk_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_prior_p2;
typedef struct epinow2_inputs_outputs_rk_rt_prior_codes {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_inputs_outputs_rk_rt_prior_codes;
typedef struct epinow2_inputs_outputs {
  epinow2_inputs_outputs_rk_active_idx rk_active_idx;
  int64_t rk_backcalc_days;
  int64_t rk_backcalc_delay_id;
  int64_t rk_backcalc_total_days;
  epinow2_inputs_outputs_rk_bp_week rk_bp_week;
  epinow2_inputs_outputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_inputs_outputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_inputs_outputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_inputs_outputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_inputs_outputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_inputs_outputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_inputs_outputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_inputs_outputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_inputs_outputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_inputs_outputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_inputs_outputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_inputs_outputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_inputs_outputs_rk_dp_pos_sd rk_dp_pos_sd;
  int64_t rk_gp_code;
  int64_t rk_gp_k;
  double rk_gp_period;
  double rk_gp_rho_scale;
  epinow2_inputs_outputs_rk_gp_step rk_gp_step;
  double rk_initial_guess;
  int64_t rk_n_bp_sd;
  int64_t rk_n_dp;
  int64_t rk_n_dp_bvn;
  int64_t rk_n_dp_flat;
  int64_t rk_n_dp_free;
  int64_t rk_n_dp_pos;
  int64_t rk_n_np_est;
  int64_t rk_n_np_values;
  int64_t rk_n_params;
  int64_t rk_n_rt;
  int64_t rk_obs_family_code;
  epinow2_inputs_outputs_rk_obs_weights rk_obs_weights;
  epinow2_inputs_outputs_rk_params_hi rk_params_hi;
  epinow2_inputs_outputs_rk_params_lo rk_params_lo;
  epinow2_inputs_outputs_rk_past_idx rk_past_idx;
  epinow2_inputs_outputs_rk_prior_code rk_prior_code;
  epinow2_inputs_outputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_inputs_outputs_rk_prior_p1 rk_prior_p1;
  epinow2_inputs_outputs_rk_prior_p2 rk_prior_p2;
  int64_t rk_rt_centre;
  int64_t rk_rt_days;
  int64_t rk_rt_delay_id;
  double rk_rt_gamma_scale;
  epinow2_inputs_outputs_rk_rt_prior_codes rk_rt_prior_codes;
  int64_t rk_rt_seeding;
  int64_t rk_gp_dim;
} epinow2_inputs_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_inputs(const epinow2_inputs_inputs* rk_inputs, epinow2_inputs_outputs* rk_outputs);
int epinow2_inputs_ws(rk_cpp_workspace* rk_workspace, const epinow2_inputs_inputs* rk_inputs, epinow2_inputs_outputs* rk_outputs);
rk_cpp_workspace* epinow2_inputs_workspace_new(void);
void epinow2_inputs_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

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
typedef struct epinow2_lp_inputs_rk_active_idx {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_active_idx;
typedef struct epinow2_lp_inputs_rk_bp_week {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_bp_week;
typedef struct epinow2_lp_inputs_rk_bp_week_fit {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_bp_week_fit;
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
typedef struct epinow2_lp_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_params_sample;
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
typedef struct epinow2_lp_inputs_rk_dp_bvn_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_bvn_mean;
typedef struct epinow2_lp_inputs_rk_dp_bvn_pos {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_bvn_pos;
typedef struct epinow2_lp_inputs_rk_dp_bvn_rho {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_bvn_rho;
typedef struct epinow2_lp_inputs_rk_dp_bvn_s1 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_bvn_s1;
typedef struct epinow2_lp_inputs_rk_dp_bvn_s2 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_bvn_s2;
typedef struct epinow2_lp_inputs_rk_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_flat_lo;
typedef struct epinow2_lp_inputs_rk_dp_flat_pos {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_flat_pos;
typedef struct epinow2_lp_inputs_rk_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_free_mean;
typedef struct epinow2_lp_inputs_rk_dp_free_pos {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_free_pos;
typedef struct epinow2_lp_inputs_rk_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_free_sd;
typedef struct epinow2_lp_inputs_rk_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_pos_mean;
typedef struct epinow2_lp_inputs_rk_dp_pos_pos {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_pos_pos;
typedef struct epinow2_lp_inputs_rk_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_dp_pos_sd;
typedef struct epinow2_lp_inputs_rk_gp_noise_boundary_fit {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_boundary_fit;
typedef struct epinow2_lp_inputs_rk_gp_noise_kernel_fit {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_kernel_fit;
typedef struct epinow2_lp_inputs_rk_gp_noise_kernels {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_lp_inputs_rk_gp_noise_kernels;
typedef struct epinow2_lp_inputs_rk_gp_noise_modes_fit {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_modes_fit;
typedef struct epinow2_lp_inputs_rk_gp_noise_period_fit {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_period_fit;
typedef struct epinow2_lp_inputs_rk_gp_step {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_step;
typedef struct epinow2_lp_inputs_rk_gp_step_fit {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_step_fit;
typedef struct epinow2_lp_inputs_rk_obs_weights {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_obs_weights;
typedef struct epinow2_lp_inputs_rk_params_hi {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_hi;
typedef struct epinow2_lp_inputs_rk_params_lo {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_lo;
typedef struct epinow2_lp_inputs_rk_past_idx {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_past_idx;
typedef struct epinow2_lp_inputs_rk_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_code;
typedef struct epinow2_lp_inputs_rk_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_gamma_scale;
typedef struct epinow2_lp_inputs_rk_prior_input_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_delay_np_est_alpha;
typedef struct epinow2_lp_inputs_rk_prior_input_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_dp_flat_lo;
typedef struct epinow2_lp_inputs_rk_prior_input_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_dp_free_mean;
typedef struct epinow2_lp_inputs_rk_prior_input_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_dp_free_sd;
typedef struct epinow2_lp_inputs_rk_prior_input_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_dp_pos_mean;
typedef struct epinow2_lp_inputs_rk_prior_input_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_dp_pos_sd;
typedef struct epinow2_lp_inputs_rk_prior_input_params_hi {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_params_hi;
typedef struct epinow2_lp_inputs_rk_prior_input_params_lo {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_params_lo;
typedef struct epinow2_lp_inputs_rk_prior_input_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_prior_code;
typedef struct epinow2_lp_inputs_rk_prior_input_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_prior_gamma_scale;
typedef struct epinow2_lp_inputs_rk_prior_input_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_prior_p1;
typedef struct epinow2_lp_inputs_rk_prior_input_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_prior_p2;
typedef struct epinow2_lp_inputs_rk_prior_input_rt_prior_codes {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_input_rt_prior_codes;
typedef struct epinow2_lp_inputs_rk_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_p1;
typedef struct epinow2_lp_inputs_rk_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_p2;
typedef struct epinow2_lp_inputs_rk_rt_prior_codes {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_rt_prior_codes;
typedef struct epinow2_lp_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_shifted_cases;
typedef struct epinow2_lp_inputs_rk_R0_lower {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_R0_lower;
typedef struct epinow2_lp_inputs_rk_bp_week_fit_levels {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_bp_week_fit_levels;
typedef struct epinow2_lp_inputs_rk_gp_noise_modes {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_modes;
typedef struct epinow2_lp_inputs_rk_gp_noise_spectrum {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_spectrum;
typedef struct epinow2_lp_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_params_lower;
typedef struct epinow2_lp_inputs_rk_prior_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_delay_np_est_alpha;
typedef struct epinow2_lp_inputs_rk_prior_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_dp_flat_lo;
typedef struct epinow2_lp_inputs_rk_prior_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_dp_free_mean;
typedef struct epinow2_lp_inputs_rk_prior_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_dp_free_sd;
typedef struct epinow2_lp_inputs_rk_prior_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_dp_pos_mean;
typedef struct epinow2_lp_inputs_rk_prior_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_dp_pos_sd;
typedef struct epinow2_lp_inputs_rk_prior_params_hi {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_params_hi;
typedef struct epinow2_lp_inputs_rk_prior_params_lo {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_params_lo;
typedef struct epinow2_lp_inputs_rk_prior_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_prior_code;
typedef struct epinow2_lp_inputs_rk_prior_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_prior_gamma_scale;
typedef struct epinow2_lp_inputs_rk_prior_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_prior_p1;
typedef struct epinow2_lp_inputs_rk_prior_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_prior_p2;
typedef struct epinow2_lp_inputs_rk_prior_rt_prior_codes {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_prior_rt_prior_codes;
typedef struct epinow2_lp_inputs_rk_rw_bp_raw_bp_week_rows_element {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_rw_bp_raw_bp_week_rows_element;
typedef struct epinow2_lp_inputs_rk_rw_bp_raw_bp_week_rows {
  const epinow2_lp_inputs_rk_rw_bp_raw_bp_week_rows_element* data;
  int64_t length;
} epinow2_lp_inputs_rk_rw_bp_raw_bp_week_rows;
typedef struct epinow2_lp_inputs_rk_rw_bp_raw_bp_week_bp_week {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_rw_bp_raw_bp_week_bp_week;
typedef struct epinow2_lp_inputs_rk_gp_noise_spectral_scale_omega2 {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_lp_inputs_rk_gp_noise_spectral_scale_omega2;
typedef struct epinow2_lp_inputs_rk_gp_noise_PHI {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_lp_inputs_rk_gp_noise_PHI;
typedef struct epinow2_lp_inputs_rk_delay_components_np_est_starts {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_components_np_est_starts;
typedef struct epinow2_lp_inputs_rk_delay_components_np_est_stops {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_components_np_est_stops;
typedef struct epinow2_lp_inputs_rk_delay_components_p_offsets {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_delay_components_p_offsets;
typedef struct epinow2_lp_inputs_rk_reporting_pmf_comp_lens {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_reporting_pmf_comp_lens;
typedef struct epinow2_lp_inputs_rk_truncation_cmf_comp_lens {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_truncation_cmf_comp_lens;
typedef struct epinow2_lp_inputs_rk_truncation_cmf_comp_starts {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_truncation_cmf_comp_starts;
typedef struct epinow2_lp_inputs_rk_reporting_pmf_comp_starts {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_reporting_pmf_comp_starts;
typedef struct epinow2_lp_inputs_rk_generation_pmf_comp_starts {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_generation_pmf_comp_starts;
typedef struct epinow2_lp_inputs_rk_generation_pmf_comp_lens {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_generation_pmf_comp_lens;
typedef struct epinow2_lp_inputs_rk__ppl_dirichlet_powers_day_of_week_simplex {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk__ppl_dirichlet_powers_day_of_week_simplex;
typedef struct epinow2_lp_inputs_rk_gp_noise_spectral_scale_frequencies {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_spectral_scale_frequencies;
typedef struct epinow2_lp_inputs_rk_truncation_cmf_comp_prev_n {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_truncation_cmf_comp_prev_n;
typedef struct epinow2_lp_inputs_rk_reporting_pmf_comp_prev_n {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_reporting_pmf_comp_prev_n;
typedef struct epinow2_lp_inputs_rk_generation_pmf_comp_prev_n {
  const int64_t* data;
  int64_t length;
} epinow2_lp_inputs_rk_generation_pmf_comp_prev_n;
typedef struct epinow2_lp_inputs_rk_gp_noise_spectral_scale_orders {
  const double* data;
  int64_t length;
} epinow2_lp_inputs_rk_gp_noise_spectral_scale_orders;
typedef struct epinow2_lp_inputs {
  epinow2_lp_inputs_rk_unconstrained rk_unconstrained;
  int64_t rk_R0_length;
  epinow2_lp_inputs_rk_accumulate rk_accumulate;
  epinow2_lp_inputs_rk_active_idx rk_active_idx;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_days;
  int64_t rk_backcalc_delay_id;
  int64_t rk_backcalc_prior;
  int64_t rk_backcalc_total_days;
  double rk_bp_prior_sd;
  int64_t rk_bp_sd_length;
  epinow2_lp_inputs_rk_bp_week rk_bp_week;
  epinow2_lp_inputs_rk_bp_week_fit rk_bp_week_fit;
  epinow2_lp_inputs_rk_case_times rk_case_times;
  epinow2_lp_inputs_rk_cases rk_cases;
  epinow2_lp_inputs_rk_day_of_week rk_day_of_week;
  epinow2_lp_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_lp_inputs_rk_delay_max rk_delay_max;
  epinow2_lp_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_lp_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_lp_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  int64_t rk_delay_np_est_raw_length;
  epinow2_lp_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_lp_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  int64_t rk_delay_params_bvn_z_length;
  int64_t rk_delay_params_flat_length;
  int64_t rk_delay_params_free_length;
  epinow2_lp_inputs_rk_delay_params_groups rk_delay_params_groups;
  int64_t rk_delay_params_pos_length;
  epinow2_lp_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_lp_inputs_rk_delay_shift rk_delay_shift;
  epinow2_lp_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_lp_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_lp_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_lp_inputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_lp_inputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_lp_inputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_lp_inputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_lp_inputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_lp_inputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_lp_inputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_lp_inputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_lp_inputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_lp_inputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_lp_inputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_lp_inputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_lp_inputs_rk_dp_pos_sd rk_dp_pos_sd;
  double rk_fraction_observed;
  int64_t rk_future_time;
  epinow2_lp_inputs_rk_gp_noise_boundary_fit rk_gp_noise_boundary_fit;
  epinow2_lp_inputs_rk_gp_noise_kernel_fit rk_gp_noise_kernel_fit;
  epinow2_lp_inputs_rk_gp_noise_kernels rk_gp_noise_kernels;
  epinow2_lp_inputs_rk_gp_noise_modes_fit rk_gp_noise_modes_fit;
  epinow2_lp_inputs_rk_gp_noise_period_fit rk_gp_noise_period_fit;
  bool rk_gp_on;
  double rk_gp_rho_scale;
  bool rk_gp_stationary;
  epinow2_lp_inputs_rk_gp_step rk_gp_step;
  epinow2_lp_inputs_rk_gp_step_fit rk_gp_step_fit;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_guess;
  int64_t rk_initial_infections_length;
  double rk_initial_sd;
  int64_t rk_n_bp_sd;
  int64_t rk_n_centre;
  int64_t rk_n_dp;
  int64_t rk_n_np_values;
  int64_t rk_n_rt;
  int64_t rk_obs_family_code;
  bool rk_obs_scale;
  epinow2_lp_inputs_rk_obs_weights rk_obs_weights;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_lp_inputs_rk_params_hi rk_params_hi;
  int64_t rk_params_length;
  epinow2_lp_inputs_rk_params_lo rk_params_lo;
  epinow2_lp_inputs_rk_past_idx rk_past_idx;
  double rk_pop;
  double rk_pop_floor;
  epinow2_lp_inputs_rk_prior_code rk_prior_code;
  epinow2_lp_inputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_lp_inputs_rk_prior_input_delay_np_est_alpha rk_prior_input_delay_np_est_alpha;
  epinow2_lp_inputs_rk_prior_input_dp_flat_lo rk_prior_input_dp_flat_lo;
  epinow2_lp_inputs_rk_prior_input_dp_free_mean rk_prior_input_dp_free_mean;
  epinow2_lp_inputs_rk_prior_input_dp_free_sd rk_prior_input_dp_free_sd;
  epinow2_lp_inputs_rk_prior_input_dp_pos_mean rk_prior_input_dp_pos_mean;
  epinow2_lp_inputs_rk_prior_input_dp_pos_sd rk_prior_input_dp_pos_sd;
  epinow2_lp_inputs_rk_prior_input_params_hi rk_prior_input_params_hi;
  epinow2_lp_inputs_rk_prior_input_params_lo rk_prior_input_params_lo;
  epinow2_lp_inputs_rk_prior_input_prior_code rk_prior_input_prior_code;
  epinow2_lp_inputs_rk_prior_input_prior_gamma_scale rk_prior_input_prior_gamma_scale;
  epinow2_lp_inputs_rk_prior_input_prior_p1 rk_prior_input_prior_p1;
  epinow2_lp_inputs_rk_prior_input_prior_p2 rk_prior_input_prior_p2;
  epinow2_lp_inputs_rk_prior_input_rt_prior_codes rk_prior_input_rt_prior_codes;
  epinow2_lp_inputs_rk_prior_p1 rk_prior_p1;
  epinow2_lp_inputs_rk_prior_p2 rk_prior_p2;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_centre;
  int64_t rk_rt_days;
  int64_t rk_rt_delay_id;
  double rk_rt_gamma_scale;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  epinow2_lp_inputs_rk_rt_prior_codes rk_rt_prior_codes;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_rt_seeding;
  int64_t rk_seeding_time;
  epinow2_lp_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  int64_t rk_week_effect;
  epinow2_lp_inputs_rk_R0_lower rk_R0_lower;
  epinow2_lp_inputs_rk_bp_week_fit_levels rk_bp_week_fit_levels;
  epinow2_lp_inputs_rk_gp_noise_modes rk_gp_noise_modes;
  epinow2_lp_inputs_rk_gp_noise_spectrum rk_gp_noise_spectrum;
  int64_t rk_gp_noise_weights;
  epinow2_lp_inputs_rk_params_lower rk_params_lower;
  epinow2_lp_inputs_rk_prior_delay_np_est_alpha rk_prior_delay_np_est_alpha;
  epinow2_lp_inputs_rk_prior_dp_flat_lo rk_prior_dp_flat_lo;
  epinow2_lp_inputs_rk_prior_dp_free_mean rk_prior_dp_free_mean;
  epinow2_lp_inputs_rk_prior_dp_free_sd rk_prior_dp_free_sd;
  epinow2_lp_inputs_rk_prior_dp_pos_mean rk_prior_dp_pos_mean;
  epinow2_lp_inputs_rk_prior_dp_pos_sd rk_prior_dp_pos_sd;
  epinow2_lp_inputs_rk_prior_params_hi rk_prior_params_hi;
  epinow2_lp_inputs_rk_prior_params_lo rk_prior_params_lo;
  epinow2_lp_inputs_rk_prior_prior_code rk_prior_prior_code;
  epinow2_lp_inputs_rk_prior_prior_gamma_scale rk_prior_prior_gamma_scale;
  epinow2_lp_inputs_rk_prior_prior_p1 rk_prior_prior_p1;
  epinow2_lp_inputs_rk_prior_prior_p2 rk_prior_prior_p2;
  epinow2_lp_inputs_rk_prior_rt_prior_codes rk_prior_rt_prior_codes;
  int64_t rk_rw_bp_raw_bp_week_n;
  epinow2_lp_inputs_rk_rw_bp_raw_bp_week_rows rk_rw_bp_raw_bp_week_rows;
  epinow2_lp_inputs_rk_rw_bp_raw_bp_week_bp_week rk_rw_bp_raw_bp_week_bp_week;
  epinow2_lp_inputs_rk_gp_noise_spectral_scale_omega2 rk_gp_noise_spectral_scale_omega2;
  epinow2_lp_inputs_rk_gp_noise_PHI rk_gp_noise_PHI;
  int64_t rk__ppl_last_day_of_week_simplex;
  epinow2_lp_inputs_rk_delay_components_np_est_starts rk_delay_components_np_est_starts;
  epinow2_lp_inputs_rk_delay_components_np_est_stops rk_delay_components_np_est_stops;
  int64_t rk_delay_components_n_comp;
  epinow2_lp_inputs_rk_delay_components_p_offsets rk_delay_components_p_offsets;
  int64_t rk_reporting_pmf_out_len;
  epinow2_lp_inputs_rk_reporting_pmf_comp_lens rk_reporting_pmf_comp_lens;
  int64_t rk_truncation_cmf_out_len;
  epinow2_lp_inputs_rk_truncation_cmf_comp_lens rk_truncation_cmf_comp_lens;
  epinow2_lp_inputs_rk_truncation_cmf_comp_starts rk_truncation_cmf_comp_starts;
  epinow2_lp_inputs_rk_reporting_pmf_comp_starts rk_reporting_pmf_comp_starts;
  int64_t rk_generation_pmf_out_len;
  epinow2_lp_inputs_rk_generation_pmf_comp_starts rk_generation_pmf_comp_starts;
  epinow2_lp_inputs_rk_generation_pmf_comp_lens rk_generation_pmf_comp_lens;
  bool rk__ppl_dirichlet_valid_day_of_week_simplex;
  epinow2_lp_inputs_rk__ppl_dirichlet_powers_day_of_week_simplex rk__ppl_dirichlet_powers_day_of_week_simplex;
  epinow2_lp_inputs_rk_gp_noise_spectral_scale_frequencies rk_gp_noise_spectral_scale_frequencies;
  epinow2_lp_inputs_rk_truncation_cmf_comp_prev_n rk_truncation_cmf_comp_prev_n;
  epinow2_lp_inputs_rk_reporting_pmf_comp_prev_n rk_reporting_pmf_comp_prev_n;
  epinow2_lp_inputs_rk_generation_pmf_comp_prev_n rk_generation_pmf_comp_prev_n;
  double rk__ppl_dirichlet_normalizer_day_of_week_simplex;
  epinow2_lp_inputs_rk_gp_noise_spectral_scale_orders rk_gp_noise_spectral_scale_orders;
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
typedef struct epinow2_data_inputs_rk_active_idx {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_active_idx;
typedef struct epinow2_data_inputs_rk_bp_week {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_bp_week;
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
typedef struct epinow2_data_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_delay_params_sample;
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
typedef struct epinow2_data_inputs_rk_dp_bvn_mean {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_bvn_mean;
typedef struct epinow2_data_inputs_rk_dp_bvn_pos {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_bvn_pos;
typedef struct epinow2_data_inputs_rk_dp_bvn_rho {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_bvn_rho;
typedef struct epinow2_data_inputs_rk_dp_bvn_s1 {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_bvn_s1;
typedef struct epinow2_data_inputs_rk_dp_bvn_s2 {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_bvn_s2;
typedef struct epinow2_data_inputs_rk_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_flat_lo;
typedef struct epinow2_data_inputs_rk_dp_flat_pos {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_flat_pos;
typedef struct epinow2_data_inputs_rk_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_free_mean;
typedef struct epinow2_data_inputs_rk_dp_free_pos {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_free_pos;
typedef struct epinow2_data_inputs_rk_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_free_sd;
typedef struct epinow2_data_inputs_rk_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_pos_mean;
typedef struct epinow2_data_inputs_rk_dp_pos_pos {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_pos_pos;
typedef struct epinow2_data_inputs_rk_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_dp_pos_sd;
typedef struct epinow2_data_inputs_rk_gp_step {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_gp_step;
typedef struct epinow2_data_inputs_rk_obs_weights {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_obs_weights;
typedef struct epinow2_data_inputs_rk_params_hi {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_params_hi;
typedef struct epinow2_data_inputs_rk_params_lo {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_params_lo;
typedef struct epinow2_data_inputs_rk_past_idx {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_past_idx;
typedef struct epinow2_data_inputs_rk_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_prior_code;
typedef struct epinow2_data_inputs_rk_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_prior_gamma_scale;
typedef struct epinow2_data_inputs_rk_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_prior_p1;
typedef struct epinow2_data_inputs_rk_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_prior_p2;
typedef struct epinow2_data_inputs_rk_rt_prior_codes {
  const int64_t* data;
  int64_t length;
} epinow2_data_inputs_rk_rt_prior_codes;
typedef struct epinow2_data_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_data_inputs_rk_shifted_cases;
typedef struct epinow2_data_inputs {
  epinow2_data_inputs_rk_accumulate rk_accumulate;
  epinow2_data_inputs_rk_active_idx rk_active_idx;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_days;
  int64_t rk_backcalc_delay_id;
  int64_t rk_backcalc_prior;
  int64_t rk_backcalc_total_days;
  double rk_bp_prior_sd;
  epinow2_data_inputs_rk_bp_week rk_bp_week;
  epinow2_data_inputs_rk_case_times rk_case_times;
  epinow2_data_inputs_rk_cases rk_cases;
  epinow2_data_inputs_rk_day_of_week rk_day_of_week;
  epinow2_data_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_data_inputs_rk_delay_max rk_delay_max;
  epinow2_data_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_data_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_data_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_data_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_data_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_data_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_data_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_data_inputs_rk_delay_shift rk_delay_shift;
  epinow2_data_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_data_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_data_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_data_inputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_data_inputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_data_inputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_data_inputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_data_inputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_data_inputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_data_inputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_data_inputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_data_inputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_data_inputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_data_inputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_data_inputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_data_inputs_rk_dp_pos_sd rk_dp_pos_sd;
  double rk_fraction_observed;
  int64_t rk_future_time;
  double rk_gp_L;
  int64_t rk_gp_code;
  int64_t rk_gp_k;
  bool rk_gp_on;
  double rk_gp_period;
  double rk_gp_rho_scale;
  bool rk_gp_stationary;
  epinow2_data_inputs_rk_gp_step rk_gp_step;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_guess;
  double rk_initial_sd;
  int64_t rk_n_bp_sd;
  int64_t rk_n_centre;
  int64_t rk_n_dp;
  int64_t rk_n_dp_bvn;
  int64_t rk_n_dp_flat;
  int64_t rk_n_dp_free;
  int64_t rk_n_dp_pos;
  int64_t rk_n_np_est;
  int64_t rk_n_np_values;
  int64_t rk_n_params;
  int64_t rk_n_rt;
  int64_t rk_obs_family_code;
  bool rk_obs_scale;
  epinow2_data_inputs_rk_obs_weights rk_obs_weights;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_data_inputs_rk_params_hi rk_params_hi;
  epinow2_data_inputs_rk_params_lo rk_params_lo;
  epinow2_data_inputs_rk_past_idx rk_past_idx;
  double rk_pop;
  double rk_pop_floor;
  epinow2_data_inputs_rk_prior_code rk_prior_code;
  epinow2_data_inputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_data_inputs_rk_prior_p1 rk_prior_p1;
  epinow2_data_inputs_rk_prior_p2 rk_prior_p2;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_centre;
  int64_t rk_rt_days;
  int64_t rk_rt_delay_id;
  double rk_rt_gamma_scale;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  epinow2_data_inputs_rk_rt_prior_codes rk_rt_prior_codes;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_rt_seeding;
  int64_t rk_seeding_time;
  epinow2_data_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  int64_t rk_week_effect;
} epinow2_data_inputs;
typedef struct epinow2_data_outputs_rk_bp_week_fit {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_bp_week_fit;
typedef struct epinow2_data_outputs_rk_gp_noise_boundary_fit {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_boundary_fit;
typedef struct epinow2_data_outputs_rk_gp_noise_kernel_fit {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_kernel_fit;
typedef struct epinow2_data_outputs_rk_gp_noise_kernels {
  double* data;
  int64_t capacity;
  int64_t rows;
  int64_t cols;
} epinow2_data_outputs_rk_gp_noise_kernels;
typedef struct epinow2_data_outputs_rk_gp_noise_modes_fit {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_modes_fit;
typedef struct epinow2_data_outputs_rk_gp_noise_period_fit {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_period_fit;
typedef struct epinow2_data_outputs_rk_gp_step_fit {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_step_fit;
typedef struct epinow2_data_outputs_rk_prior_input_delay_np_est_alpha {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_delay_np_est_alpha;
typedef struct epinow2_data_outputs_rk_prior_input_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_dp_flat_lo;
typedef struct epinow2_data_outputs_rk_prior_input_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_dp_free_mean;
typedef struct epinow2_data_outputs_rk_prior_input_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_dp_free_sd;
typedef struct epinow2_data_outputs_rk_prior_input_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_dp_pos_mean;
typedef struct epinow2_data_outputs_rk_prior_input_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_dp_pos_sd;
typedef struct epinow2_data_outputs_rk_prior_input_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_params_hi;
typedef struct epinow2_data_outputs_rk_prior_input_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_params_lo;
typedef struct epinow2_data_outputs_rk_prior_input_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_prior_code;
typedef struct epinow2_data_outputs_rk_prior_input_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_prior_gamma_scale;
typedef struct epinow2_data_outputs_rk_prior_input_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_prior_p1;
typedef struct epinow2_data_outputs_rk_prior_input_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_prior_p2;
typedef struct epinow2_data_outputs_rk_prior_input_rt_prior_codes {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_input_rt_prior_codes;
typedef struct epinow2_data_outputs_rk_R0_lower {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_R0_lower;
typedef struct epinow2_data_outputs_rk_bp_week_fit_levels {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_bp_week_fit_levels;
typedef struct epinow2_data_outputs_rk_gp_noise_modes {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_modes;
typedef struct epinow2_data_outputs_rk_gp_noise_spectrum {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_spectrum;
typedef struct epinow2_data_outputs_rk_params_lower {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_params_lower;
typedef struct epinow2_data_outputs_rk_prior_delay_np_est_alpha {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_delay_np_est_alpha;
typedef struct epinow2_data_outputs_rk_prior_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_dp_flat_lo;
typedef struct epinow2_data_outputs_rk_prior_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_dp_free_mean;
typedef struct epinow2_data_outputs_rk_prior_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_dp_free_sd;
typedef struct epinow2_data_outputs_rk_prior_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_dp_pos_mean;
typedef struct epinow2_data_outputs_rk_prior_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_dp_pos_sd;
typedef struct epinow2_data_outputs_rk_prior_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_params_hi;
typedef struct epinow2_data_outputs_rk_prior_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_params_lo;
typedef struct epinow2_data_outputs_rk_prior_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_prior_code;
typedef struct epinow2_data_outputs_rk_prior_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_prior_gamma_scale;
typedef struct epinow2_data_outputs_rk_prior_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_prior_p1;
typedef struct epinow2_data_outputs_rk_prior_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_prior_p2;
typedef struct epinow2_data_outputs_rk_prior_rt_prior_codes {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_prior_rt_prior_codes;
typedef struct epinow2_data_outputs_rk_rw_bp_raw_bp_week_rows_element {
  const int64_t* data;
  int64_t length;
} epinow2_data_outputs_rk_rw_bp_raw_bp_week_rows_element;
typedef struct epinow2_data_outputs_rk_rw_bp_raw_bp_week_rows {
  epinow2_data_outputs_rk_rw_bp_raw_bp_week_rows_element* data;
  int64_t capacity;
  int64_t length;
  struct { int64_t* data; int64_t capacity; int64_t length; } values;
} epinow2_data_outputs_rk_rw_bp_raw_bp_week_rows;
typedef struct epinow2_data_outputs_rk_rw_bp_raw_bp_week_bp_week {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_rw_bp_raw_bp_week_bp_week;
typedef struct epinow2_data_outputs_rk_gp_noise_spectral_scale_omega2 {
  double* data;
  int64_t capacity;
  int64_t rows;
  int64_t cols;
} epinow2_data_outputs_rk_gp_noise_spectral_scale_omega2;
typedef struct epinow2_data_outputs_rk_gp_noise_PHI {
  double* data;
  int64_t capacity;
  int64_t rows;
  int64_t cols;
} epinow2_data_outputs_rk_gp_noise_PHI;
typedef struct epinow2_data_outputs_rk_delay_components_np_est_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_delay_components_np_est_starts;
typedef struct epinow2_data_outputs_rk_delay_components_np_est_stops {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_delay_components_np_est_stops;
typedef struct epinow2_data_outputs_rk_delay_components_p_offsets {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_delay_components_p_offsets;
typedef struct epinow2_data_outputs_rk_reporting_pmf_comp_lens {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_reporting_pmf_comp_lens;
typedef struct epinow2_data_outputs_rk_truncation_cmf_comp_lens {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_truncation_cmf_comp_lens;
typedef struct epinow2_data_outputs_rk_truncation_cmf_comp_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_truncation_cmf_comp_starts;
typedef struct epinow2_data_outputs_rk_reporting_pmf_comp_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_reporting_pmf_comp_starts;
typedef struct epinow2_data_outputs_rk_generation_pmf_comp_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_generation_pmf_comp_starts;
typedef struct epinow2_data_outputs_rk_generation_pmf_comp_lens {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_generation_pmf_comp_lens;
typedef struct epinow2_data_outputs_rk__ppl_dirichlet_powers_day_of_week_simplex {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk__ppl_dirichlet_powers_day_of_week_simplex;
typedef struct epinow2_data_outputs_rk_gp_noise_spectral_scale_frequencies {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_spectral_scale_frequencies;
typedef struct epinow2_data_outputs_rk_truncation_cmf_comp_prev_n {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_truncation_cmf_comp_prev_n;
typedef struct epinow2_data_outputs_rk_reporting_pmf_comp_prev_n {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_reporting_pmf_comp_prev_n;
typedef struct epinow2_data_outputs_rk_generation_pmf_comp_prev_n {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_generation_pmf_comp_prev_n;
typedef struct epinow2_data_outputs_rk_gp_noise_spectral_scale_orders {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_data_outputs_rk_gp_noise_spectral_scale_orders;
typedef struct epinow2_data_outputs {
  int64_t rk_R0_length;
  int64_t rk_bp_sd_length;
  epinow2_data_outputs_rk_bp_week_fit rk_bp_week_fit;
  int64_t rk_delay_np_est_raw_length;
  int64_t rk_delay_params_bvn_z_length;
  int64_t rk_delay_params_flat_length;
  int64_t rk_delay_params_free_length;
  int64_t rk_delay_params_pos_length;
  epinow2_data_outputs_rk_gp_noise_boundary_fit rk_gp_noise_boundary_fit;
  epinow2_data_outputs_rk_gp_noise_kernel_fit rk_gp_noise_kernel_fit;
  epinow2_data_outputs_rk_gp_noise_kernels rk_gp_noise_kernels;
  epinow2_data_outputs_rk_gp_noise_modes_fit rk_gp_noise_modes_fit;
  epinow2_data_outputs_rk_gp_noise_period_fit rk_gp_noise_period_fit;
  epinow2_data_outputs_rk_gp_step_fit rk_gp_step_fit;
  int64_t rk_initial_infections_length;
  int64_t rk_params_length;
  epinow2_data_outputs_rk_prior_input_delay_np_est_alpha rk_prior_input_delay_np_est_alpha;
  epinow2_data_outputs_rk_prior_input_dp_flat_lo rk_prior_input_dp_flat_lo;
  epinow2_data_outputs_rk_prior_input_dp_free_mean rk_prior_input_dp_free_mean;
  epinow2_data_outputs_rk_prior_input_dp_free_sd rk_prior_input_dp_free_sd;
  epinow2_data_outputs_rk_prior_input_dp_pos_mean rk_prior_input_dp_pos_mean;
  epinow2_data_outputs_rk_prior_input_dp_pos_sd rk_prior_input_dp_pos_sd;
  epinow2_data_outputs_rk_prior_input_params_hi rk_prior_input_params_hi;
  epinow2_data_outputs_rk_prior_input_params_lo rk_prior_input_params_lo;
  epinow2_data_outputs_rk_prior_input_prior_code rk_prior_input_prior_code;
  epinow2_data_outputs_rk_prior_input_prior_gamma_scale rk_prior_input_prior_gamma_scale;
  epinow2_data_outputs_rk_prior_input_prior_p1 rk_prior_input_prior_p1;
  epinow2_data_outputs_rk_prior_input_prior_p2 rk_prior_input_prior_p2;
  epinow2_data_outputs_rk_prior_input_rt_prior_codes rk_prior_input_rt_prior_codes;
  epinow2_data_outputs_rk_R0_lower rk_R0_lower;
  epinow2_data_outputs_rk_bp_week_fit_levels rk_bp_week_fit_levels;
  epinow2_data_outputs_rk_gp_noise_modes rk_gp_noise_modes;
  epinow2_data_outputs_rk_gp_noise_spectrum rk_gp_noise_spectrum;
  int64_t rk_gp_noise_weights;
  epinow2_data_outputs_rk_params_lower rk_params_lower;
  epinow2_data_outputs_rk_prior_delay_np_est_alpha rk_prior_delay_np_est_alpha;
  epinow2_data_outputs_rk_prior_dp_flat_lo rk_prior_dp_flat_lo;
  epinow2_data_outputs_rk_prior_dp_free_mean rk_prior_dp_free_mean;
  epinow2_data_outputs_rk_prior_dp_free_sd rk_prior_dp_free_sd;
  epinow2_data_outputs_rk_prior_dp_pos_mean rk_prior_dp_pos_mean;
  epinow2_data_outputs_rk_prior_dp_pos_sd rk_prior_dp_pos_sd;
  epinow2_data_outputs_rk_prior_params_hi rk_prior_params_hi;
  epinow2_data_outputs_rk_prior_params_lo rk_prior_params_lo;
  epinow2_data_outputs_rk_prior_prior_code rk_prior_prior_code;
  epinow2_data_outputs_rk_prior_prior_gamma_scale rk_prior_prior_gamma_scale;
  epinow2_data_outputs_rk_prior_prior_p1 rk_prior_prior_p1;
  epinow2_data_outputs_rk_prior_prior_p2 rk_prior_prior_p2;
  epinow2_data_outputs_rk_prior_rt_prior_codes rk_prior_rt_prior_codes;
  int64_t rk_rw_bp_raw_bp_week_n;
  epinow2_data_outputs_rk_rw_bp_raw_bp_week_rows rk_rw_bp_raw_bp_week_rows;
  epinow2_data_outputs_rk_rw_bp_raw_bp_week_bp_week rk_rw_bp_raw_bp_week_bp_week;
  epinow2_data_outputs_rk_gp_noise_spectral_scale_omega2 rk_gp_noise_spectral_scale_omega2;
  epinow2_data_outputs_rk_gp_noise_PHI rk_gp_noise_PHI;
  int64_t rk__ppl_last_day_of_week_simplex;
  epinow2_data_outputs_rk_delay_components_np_est_starts rk_delay_components_np_est_starts;
  epinow2_data_outputs_rk_delay_components_np_est_stops rk_delay_components_np_est_stops;
  int64_t rk_delay_components_n_comp;
  epinow2_data_outputs_rk_delay_components_p_offsets rk_delay_components_p_offsets;
  int64_t rk_reporting_pmf_out_len;
  epinow2_data_outputs_rk_reporting_pmf_comp_lens rk_reporting_pmf_comp_lens;
  int64_t rk_truncation_cmf_out_len;
  epinow2_data_outputs_rk_truncation_cmf_comp_lens rk_truncation_cmf_comp_lens;
  epinow2_data_outputs_rk_truncation_cmf_comp_starts rk_truncation_cmf_comp_starts;
  epinow2_data_outputs_rk_reporting_pmf_comp_starts rk_reporting_pmf_comp_starts;
  int64_t rk_generation_pmf_out_len;
  epinow2_data_outputs_rk_generation_pmf_comp_starts rk_generation_pmf_comp_starts;
  epinow2_data_outputs_rk_generation_pmf_comp_lens rk_generation_pmf_comp_lens;
  bool rk__ppl_dirichlet_valid_day_of_week_simplex;
  epinow2_data_outputs_rk__ppl_dirichlet_powers_day_of_week_simplex rk__ppl_dirichlet_powers_day_of_week_simplex;
  epinow2_data_outputs_rk_gp_noise_spectral_scale_frequencies rk_gp_noise_spectral_scale_frequencies;
  epinow2_data_outputs_rk_truncation_cmf_comp_prev_n rk_truncation_cmf_comp_prev_n;
  epinow2_data_outputs_rk_reporting_pmf_comp_prev_n rk_reporting_pmf_comp_prev_n;
  epinow2_data_outputs_rk_generation_pmf_comp_prev_n rk_generation_pmf_comp_prev_n;
  double rk__ppl_dirichlet_normalizer_day_of_week_simplex;
  epinow2_data_outputs_rk_gp_noise_spectral_scale_orders rk_gp_noise_spectral_scale_orders;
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

#ifndef RK_CPP_C_HEADER_epinow2_paths_INCLUDED
#define RK_CPP_C_HEADER_epinow2_paths_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_paths_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_unconstrained;
typedef struct epinow2_paths_inputs_rk_accumulate {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_accumulate;
typedef struct epinow2_paths_inputs_rk_active_idx {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_active_idx;
typedef struct epinow2_paths_inputs_rk_bp_week {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_bp_week;
typedef struct epinow2_paths_inputs_rk_bp_week_fit {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_bp_week_fit;
typedef struct epinow2_paths_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_case_times;
typedef struct epinow2_paths_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_cases;
typedef struct epinow2_paths_inputs_rk_day_of_week {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_day_of_week;
typedef struct epinow2_paths_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_dist;
typedef struct epinow2_paths_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_max;
typedef struct epinow2_paths_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_paths_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_np_est_groups;
typedef struct epinow2_paths_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_np_est_pos;
typedef struct epinow2_paths_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_np_pmf;
typedef struct epinow2_paths_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_paths_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_params_groups;
typedef struct epinow2_paths_inputs_rk_delay_params_sample {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_params_sample;
typedef struct epinow2_paths_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_shift;
typedef struct epinow2_paths_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_types_groups;
typedef struct epinow2_paths_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_types_id;
typedef struct epinow2_paths_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_types_p;
typedef struct epinow2_paths_inputs_rk_dp_bvn_mean {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_bvn_mean;
typedef struct epinow2_paths_inputs_rk_dp_bvn_pos {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_bvn_pos;
typedef struct epinow2_paths_inputs_rk_dp_bvn_rho {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_bvn_rho;
typedef struct epinow2_paths_inputs_rk_dp_bvn_s1 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_bvn_s1;
typedef struct epinow2_paths_inputs_rk_dp_bvn_s2 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_bvn_s2;
typedef struct epinow2_paths_inputs_rk_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_flat_lo;
typedef struct epinow2_paths_inputs_rk_dp_flat_pos {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_flat_pos;
typedef struct epinow2_paths_inputs_rk_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_free_mean;
typedef struct epinow2_paths_inputs_rk_dp_free_pos {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_free_pos;
typedef struct epinow2_paths_inputs_rk_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_free_sd;
typedef struct epinow2_paths_inputs_rk_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_pos_mean;
typedef struct epinow2_paths_inputs_rk_dp_pos_pos {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_pos_pos;
typedef struct epinow2_paths_inputs_rk_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_dp_pos_sd;
typedef struct epinow2_paths_inputs_rk_gp_noise_boundary_fit {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_boundary_fit;
typedef struct epinow2_paths_inputs_rk_gp_noise_kernel_fit {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_kernel_fit;
typedef struct epinow2_paths_inputs_rk_gp_noise_kernels {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_paths_inputs_rk_gp_noise_kernels;
typedef struct epinow2_paths_inputs_rk_gp_noise_modes_fit {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_modes_fit;
typedef struct epinow2_paths_inputs_rk_gp_noise_period_fit {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_period_fit;
typedef struct epinow2_paths_inputs_rk_gp_step {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_step;
typedef struct epinow2_paths_inputs_rk_gp_step_fit {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_step_fit;
typedef struct epinow2_paths_inputs_rk_obs_weights {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_obs_weights;
typedef struct epinow2_paths_inputs_rk_params_hi {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_params_hi;
typedef struct epinow2_paths_inputs_rk_params_lo {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_params_lo;
typedef struct epinow2_paths_inputs_rk_past_idx {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_past_idx;
typedef struct epinow2_paths_inputs_rk_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_code;
typedef struct epinow2_paths_inputs_rk_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_gamma_scale;
typedef struct epinow2_paths_inputs_rk_prior_input_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_delay_np_est_alpha;
typedef struct epinow2_paths_inputs_rk_prior_input_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_dp_flat_lo;
typedef struct epinow2_paths_inputs_rk_prior_input_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_dp_free_mean;
typedef struct epinow2_paths_inputs_rk_prior_input_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_dp_free_sd;
typedef struct epinow2_paths_inputs_rk_prior_input_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_dp_pos_mean;
typedef struct epinow2_paths_inputs_rk_prior_input_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_dp_pos_sd;
typedef struct epinow2_paths_inputs_rk_prior_input_params_hi {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_params_hi;
typedef struct epinow2_paths_inputs_rk_prior_input_params_lo {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_params_lo;
typedef struct epinow2_paths_inputs_rk_prior_input_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_prior_code;
typedef struct epinow2_paths_inputs_rk_prior_input_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_prior_gamma_scale;
typedef struct epinow2_paths_inputs_rk_prior_input_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_prior_p1;
typedef struct epinow2_paths_inputs_rk_prior_input_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_prior_p2;
typedef struct epinow2_paths_inputs_rk_prior_input_rt_prior_codes {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_input_rt_prior_codes;
typedef struct epinow2_paths_inputs_rk_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_p1;
typedef struct epinow2_paths_inputs_rk_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_p2;
typedef struct epinow2_paths_inputs_rk_rt_prior_codes {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_rt_prior_codes;
typedef struct epinow2_paths_inputs_rk_shifted_cases {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_shifted_cases;
typedef struct epinow2_paths_inputs_rk_R0_lower {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_R0_lower;
typedef struct epinow2_paths_inputs_rk_bp_week_fit_levels {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_bp_week_fit_levels;
typedef struct epinow2_paths_inputs_rk_gp_noise_modes {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_modes;
typedef struct epinow2_paths_inputs_rk_gp_noise_spectrum {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_spectrum;
typedef struct epinow2_paths_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_params_lower;
typedef struct epinow2_paths_inputs_rk_prior_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_delay_np_est_alpha;
typedef struct epinow2_paths_inputs_rk_prior_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_dp_flat_lo;
typedef struct epinow2_paths_inputs_rk_prior_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_dp_free_mean;
typedef struct epinow2_paths_inputs_rk_prior_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_dp_free_sd;
typedef struct epinow2_paths_inputs_rk_prior_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_dp_pos_mean;
typedef struct epinow2_paths_inputs_rk_prior_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_dp_pos_sd;
typedef struct epinow2_paths_inputs_rk_prior_params_hi {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_params_hi;
typedef struct epinow2_paths_inputs_rk_prior_params_lo {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_params_lo;
typedef struct epinow2_paths_inputs_rk_prior_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_prior_code;
typedef struct epinow2_paths_inputs_rk_prior_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_prior_gamma_scale;
typedef struct epinow2_paths_inputs_rk_prior_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_prior_p1;
typedef struct epinow2_paths_inputs_rk_prior_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_prior_p2;
typedef struct epinow2_paths_inputs_rk_prior_rt_prior_codes {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_prior_rt_prior_codes;
typedef struct epinow2_paths_inputs_rk_rw_bp_raw_bp_week_rows_element {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_rw_bp_raw_bp_week_rows_element;
typedef struct epinow2_paths_inputs_rk_rw_bp_raw_bp_week_rows {
  const epinow2_paths_inputs_rk_rw_bp_raw_bp_week_rows_element* data;
  int64_t length;
} epinow2_paths_inputs_rk_rw_bp_raw_bp_week_rows;
typedef struct epinow2_paths_inputs_rk_rw_bp_raw_bp_week_bp_week {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_rw_bp_raw_bp_week_bp_week;
typedef struct epinow2_paths_inputs_rk_gp_noise_spectral_scale_omega2 {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_paths_inputs_rk_gp_noise_spectral_scale_omega2;
typedef struct epinow2_paths_inputs_rk_gp_noise_PHI {
  const double* data;
  int64_t rows;
  int64_t cols;
} epinow2_paths_inputs_rk_gp_noise_PHI;
typedef struct epinow2_paths_inputs_rk_delay_components_np_est_starts {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_components_np_est_starts;
typedef struct epinow2_paths_inputs_rk_delay_components_np_est_stops {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_components_np_est_stops;
typedef struct epinow2_paths_inputs_rk_delay_components_p_offsets {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_delay_components_p_offsets;
typedef struct epinow2_paths_inputs_rk_reporting_pmf_comp_lens {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_reporting_pmf_comp_lens;
typedef struct epinow2_paths_inputs_rk_truncation_cmf_comp_lens {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_truncation_cmf_comp_lens;
typedef struct epinow2_paths_inputs_rk_truncation_cmf_comp_starts {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_truncation_cmf_comp_starts;
typedef struct epinow2_paths_inputs_rk_reporting_pmf_comp_starts {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_reporting_pmf_comp_starts;
typedef struct epinow2_paths_inputs_rk_generation_pmf_comp_starts {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_generation_pmf_comp_starts;
typedef struct epinow2_paths_inputs_rk_generation_pmf_comp_lens {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_generation_pmf_comp_lens;
typedef struct epinow2_paths_inputs_rk__ppl_dirichlet_powers_day_of_week_simplex {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk__ppl_dirichlet_powers_day_of_week_simplex;
typedef struct epinow2_paths_inputs_rk_gp_noise_spectral_scale_frequencies {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_spectral_scale_frequencies;
typedef struct epinow2_paths_inputs_rk_truncation_cmf_comp_prev_n {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_truncation_cmf_comp_prev_n;
typedef struct epinow2_paths_inputs_rk_reporting_pmf_comp_prev_n {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_reporting_pmf_comp_prev_n;
typedef struct epinow2_paths_inputs_rk_generation_pmf_comp_prev_n {
  const int64_t* data;
  int64_t length;
} epinow2_paths_inputs_rk_generation_pmf_comp_prev_n;
typedef struct epinow2_paths_inputs_rk_gp_noise_spectral_scale_orders {
  const double* data;
  int64_t length;
} epinow2_paths_inputs_rk_gp_noise_spectral_scale_orders;
typedef struct epinow2_paths_inputs {
  epinow2_paths_inputs_rk_unconstrained rk_unconstrained;
  int64_t rk_R0_length;
  epinow2_paths_inputs_rk_accumulate rk_accumulate;
  epinow2_paths_inputs_rk_active_idx rk_active_idx;
  double rk_alpha_value;
  bool rk_any_accumulate;
  int64_t rk_backcalc_days;
  int64_t rk_backcalc_delay_id;
  int64_t rk_backcalc_prior;
  int64_t rk_backcalc_total_days;
  double rk_bp_prior_sd;
  int64_t rk_bp_sd_length;
  epinow2_paths_inputs_rk_bp_week rk_bp_week;
  epinow2_paths_inputs_rk_bp_week_fit rk_bp_week_fit;
  epinow2_paths_inputs_rk_case_times rk_case_times;
  epinow2_paths_inputs_rk_cases rk_cases;
  epinow2_paths_inputs_rk_day_of_week rk_day_of_week;
  epinow2_paths_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_reporting;
  int64_t rk_delay_id_truncation;
  epinow2_paths_inputs_rk_delay_max rk_delay_max;
  epinow2_paths_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_paths_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_paths_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  int64_t rk_delay_np_est_raw_length;
  epinow2_paths_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_paths_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  int64_t rk_delay_params_bvn_z_length;
  int64_t rk_delay_params_flat_length;
  int64_t rk_delay_params_free_length;
  epinow2_paths_inputs_rk_delay_params_groups rk_delay_params_groups;
  int64_t rk_delay_params_pos_length;
  epinow2_paths_inputs_rk_delay_params_sample rk_delay_params_sample;
  epinow2_paths_inputs_rk_delay_shift rk_delay_shift;
  epinow2_paths_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_paths_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_paths_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_paths_inputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_paths_inputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_paths_inputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_paths_inputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_paths_inputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_paths_inputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_paths_inputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_paths_inputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_paths_inputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_paths_inputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_paths_inputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_paths_inputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_paths_inputs_rk_dp_pos_sd rk_dp_pos_sd;
  double rk_fraction_observed;
  int64_t rk_future_time;
  epinow2_paths_inputs_rk_gp_noise_boundary_fit rk_gp_noise_boundary_fit;
  epinow2_paths_inputs_rk_gp_noise_kernel_fit rk_gp_noise_kernel_fit;
  epinow2_paths_inputs_rk_gp_noise_kernels rk_gp_noise_kernels;
  epinow2_paths_inputs_rk_gp_noise_modes_fit rk_gp_noise_modes_fit;
  epinow2_paths_inputs_rk_gp_noise_period_fit rk_gp_noise_period_fit;
  bool rk_gp_on;
  double rk_gp_rho_scale;
  bool rk_gp_stationary;
  epinow2_paths_inputs_rk_gp_step rk_gp_step;
  epinow2_paths_inputs_rk_gp_step_fit rk_gp_step_fit;
  int64_t rk_growth_max_steps;
  int64_t rk_growth_method;
  double rk_growth_tolerance;
  bool rk_initial_as_scale;
  double rk_initial_guess;
  int64_t rk_initial_infections_length;
  double rk_initial_sd;
  int64_t rk_n_bp_sd;
  int64_t rk_n_centre;
  int64_t rk_n_dp;
  int64_t rk_n_np_values;
  int64_t rk_n_rt;
  int64_t rk_obs_family_code;
  bool rk_obs_scale;
  epinow2_paths_inputs_rk_obs_weights rk_obs_weights;
  int64_t rk_param_id_alpha;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  int64_t rk_param_id_pop;
  int64_t rk_param_id_rho;
  epinow2_paths_inputs_rk_params_hi rk_params_hi;
  int64_t rk_params_length;
  epinow2_paths_inputs_rk_params_lo rk_params_lo;
  epinow2_paths_inputs_rk_past_idx rk_past_idx;
  double rk_pop;
  double rk_pop_floor;
  epinow2_paths_inputs_rk_prior_code rk_prior_code;
  epinow2_paths_inputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_paths_inputs_rk_prior_input_delay_np_est_alpha rk_prior_input_delay_np_est_alpha;
  epinow2_paths_inputs_rk_prior_input_dp_flat_lo rk_prior_input_dp_flat_lo;
  epinow2_paths_inputs_rk_prior_input_dp_free_mean rk_prior_input_dp_free_mean;
  epinow2_paths_inputs_rk_prior_input_dp_free_sd rk_prior_input_dp_free_sd;
  epinow2_paths_inputs_rk_prior_input_dp_pos_mean rk_prior_input_dp_pos_mean;
  epinow2_paths_inputs_rk_prior_input_dp_pos_sd rk_prior_input_dp_pos_sd;
  epinow2_paths_inputs_rk_prior_input_params_hi rk_prior_input_params_hi;
  epinow2_paths_inputs_rk_prior_input_params_lo rk_prior_input_params_lo;
  epinow2_paths_inputs_rk_prior_input_prior_code rk_prior_input_prior_code;
  epinow2_paths_inputs_rk_prior_input_prior_gamma_scale rk_prior_input_prior_gamma_scale;
  epinow2_paths_inputs_rk_prior_input_prior_p1 rk_prior_input_prior_p1;
  epinow2_paths_inputs_rk_prior_input_prior_p2 rk_prior_input_prior_p2;
  epinow2_paths_inputs_rk_prior_input_rt_prior_codes rk_prior_input_rt_prior_codes;
  epinow2_paths_inputs_rk_prior_p1 rk_prior_p1;
  epinow2_paths_inputs_rk_prior_p2 rk_prior_p2;
  double rk_reporting_overdispersion;
  double rk_rho_value;
  int64_t rk_rt_centre;
  int64_t rk_rt_days;
  int64_t rk_rt_delay_id;
  double rk_rt_gamma_scale;
  int64_t rk_rt_half_window;
  double rk_rt_meanlog;
  epinow2_paths_inputs_rk_rt_prior_codes rk_rt_prior_codes;
  double rk_rt_prior_lower;
  double rk_rt_prior_upper;
  double rk_rt_sdlog;
  int64_t rk_rt_seeding;
  int64_t rk_seeding_time;
  epinow2_paths_inputs_rk_shifted_cases rk_shifted_cases;
  int64_t rk_use_pop;
  int64_t rk_week_effect;
  epinow2_paths_inputs_rk_R0_lower rk_R0_lower;
  epinow2_paths_inputs_rk_bp_week_fit_levels rk_bp_week_fit_levels;
  epinow2_paths_inputs_rk_gp_noise_modes rk_gp_noise_modes;
  epinow2_paths_inputs_rk_gp_noise_spectrum rk_gp_noise_spectrum;
  int64_t rk_gp_noise_weights;
  epinow2_paths_inputs_rk_params_lower rk_params_lower;
  epinow2_paths_inputs_rk_prior_delay_np_est_alpha rk_prior_delay_np_est_alpha;
  epinow2_paths_inputs_rk_prior_dp_flat_lo rk_prior_dp_flat_lo;
  epinow2_paths_inputs_rk_prior_dp_free_mean rk_prior_dp_free_mean;
  epinow2_paths_inputs_rk_prior_dp_free_sd rk_prior_dp_free_sd;
  epinow2_paths_inputs_rk_prior_dp_pos_mean rk_prior_dp_pos_mean;
  epinow2_paths_inputs_rk_prior_dp_pos_sd rk_prior_dp_pos_sd;
  epinow2_paths_inputs_rk_prior_params_hi rk_prior_params_hi;
  epinow2_paths_inputs_rk_prior_params_lo rk_prior_params_lo;
  epinow2_paths_inputs_rk_prior_prior_code rk_prior_prior_code;
  epinow2_paths_inputs_rk_prior_prior_gamma_scale rk_prior_prior_gamma_scale;
  epinow2_paths_inputs_rk_prior_prior_p1 rk_prior_prior_p1;
  epinow2_paths_inputs_rk_prior_prior_p2 rk_prior_prior_p2;
  epinow2_paths_inputs_rk_prior_rt_prior_codes rk_prior_rt_prior_codes;
  int64_t rk_rw_bp_raw_bp_week_n;
  epinow2_paths_inputs_rk_rw_bp_raw_bp_week_rows rk_rw_bp_raw_bp_week_rows;
  epinow2_paths_inputs_rk_rw_bp_raw_bp_week_bp_week rk_rw_bp_raw_bp_week_bp_week;
  epinow2_paths_inputs_rk_gp_noise_spectral_scale_omega2 rk_gp_noise_spectral_scale_omega2;
  epinow2_paths_inputs_rk_gp_noise_PHI rk_gp_noise_PHI;
  int64_t rk__ppl_last_day_of_week_simplex;
  epinow2_paths_inputs_rk_delay_components_np_est_starts rk_delay_components_np_est_starts;
  epinow2_paths_inputs_rk_delay_components_np_est_stops rk_delay_components_np_est_stops;
  int64_t rk_delay_components_n_comp;
  epinow2_paths_inputs_rk_delay_components_p_offsets rk_delay_components_p_offsets;
  int64_t rk_reporting_pmf_out_len;
  epinow2_paths_inputs_rk_reporting_pmf_comp_lens rk_reporting_pmf_comp_lens;
  int64_t rk_truncation_cmf_out_len;
  epinow2_paths_inputs_rk_truncation_cmf_comp_lens rk_truncation_cmf_comp_lens;
  epinow2_paths_inputs_rk_truncation_cmf_comp_starts rk_truncation_cmf_comp_starts;
  epinow2_paths_inputs_rk_reporting_pmf_comp_starts rk_reporting_pmf_comp_starts;
  int64_t rk_generation_pmf_out_len;
  epinow2_paths_inputs_rk_generation_pmf_comp_starts rk_generation_pmf_comp_starts;
  epinow2_paths_inputs_rk_generation_pmf_comp_lens rk_generation_pmf_comp_lens;
  bool rk__ppl_dirichlet_valid_day_of_week_simplex;
  epinow2_paths_inputs_rk__ppl_dirichlet_powers_day_of_week_simplex rk__ppl_dirichlet_powers_day_of_week_simplex;
  epinow2_paths_inputs_rk_gp_noise_spectral_scale_frequencies rk_gp_noise_spectral_scale_frequencies;
  epinow2_paths_inputs_rk_truncation_cmf_comp_prev_n rk_truncation_cmf_comp_prev_n;
  epinow2_paths_inputs_rk_reporting_pmf_comp_prev_n rk_reporting_pmf_comp_prev_n;
  epinow2_paths_inputs_rk_generation_pmf_comp_prev_n rk_generation_pmf_comp_prev_n;
  double rk__ppl_dirichlet_normalizer_day_of_week_simplex;
  epinow2_paths_inputs_rk_gp_noise_spectral_scale_orders rk_gp_noise_spectral_scale_orders;
} epinow2_paths_inputs;
typedef struct epinow2_paths_outputs_rk_R {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_paths_outputs_rk_R;
typedef struct epinow2_paths_outputs_rk_infections {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_paths_outputs_rk_infections;
typedef struct epinow2_paths_outputs_rk_reports {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_paths_outputs_rk_reports;
typedef struct epinow2_paths_outputs_rk_obs_reports {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_paths_outputs_rk_obs_reports;
typedef struct epinow2_paths_outputs_rk_R_adj {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_paths_outputs_rk_R_adj;
typedef struct epinow2_paths_outputs_rk_gen_R {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_paths_outputs_rk_gen_R;
typedef struct epinow2_paths_outputs_rk_r {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_paths_outputs_rk_r;
typedef struct epinow2_paths_outputs {
  epinow2_paths_outputs_rk_R rk_R;
  epinow2_paths_outputs_rk_infections rk_infections;
  epinow2_paths_outputs_rk_reports rk_reports;
  epinow2_paths_outputs_rk_obs_reports rk_obs_reports;
  epinow2_paths_outputs_rk_R_adj rk_R_adj;
  epinow2_paths_outputs_rk_gen_R rk_gen_R;
  epinow2_paths_outputs_rk_r rk_r;
} epinow2_paths_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_paths(const epinow2_paths_inputs* rk_inputs, epinow2_paths_outputs* rk_outputs);
int epinow2_paths_ws(rk_cpp_workspace* rk_workspace, const epinow2_paths_inputs* rk_inputs, epinow2_paths_outputs* rk_outputs);
rk_cpp_workspace* epinow2_paths_workspace_new(void);
void epinow2_paths_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_secondary_inputs_INCLUDED
#define RK_CPP_C_HEADER_epinow2_secondary_inputs_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_secondary_inputs_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_params_lower;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_params_mean;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_params_sd;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_params_groups;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_weight;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_prior_log;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_prior_corr;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_secondary_inputs_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_secondary_inputs_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_params_lower;
typedef struct epinow2_secondary_inputs_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_params_upper;
typedef struct epinow2_secondary_inputs_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_prior_dist;
typedef struct epinow2_secondary_inputs_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_prior_dist_params;
typedef struct epinow2_secondary_inputs_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_inputs_inputs_rk_cases;
typedef struct epinow2_secondary_inputs_inputs {
  epinow2_secondary_inputs_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_secondary_inputs_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_secondary_inputs_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_secondary_inputs_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_secondary_inputs_inputs_rk_delay_weight rk_delay_weight;
  epinow2_secondary_inputs_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_secondary_inputs_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_secondary_inputs_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_secondary_inputs_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_secondary_inputs_inputs_rk_params_lower rk_params_lower;
  epinow2_secondary_inputs_inputs_rk_params_upper rk_params_upper;
  epinow2_secondary_inputs_inputs_rk_prior_dist rk_prior_dist;
  epinow2_secondary_inputs_inputs_rk_prior_dist_params rk_prior_dist_params;
  int64_t rk_observation_family;
  double rk_obs_weight;
  epinow2_secondary_inputs_inputs_rk_cases rk_cases;
} epinow2_secondary_inputs_inputs;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_bvn_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_bvn_mean;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_bvn_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_bvn_pos;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_bvn_rho {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_bvn_rho;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_bvn_s1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_bvn_s1;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_bvn_s2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_bvn_s2;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_flat_lo;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_flat_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_flat_pos;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_free_mean;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_free_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_free_pos;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_free_sd;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_pos_mean;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_pos_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_pos_pos;
typedef struct epinow2_secondary_inputs_outputs_rk_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_dp_pos_sd;
typedef struct epinow2_secondary_inputs_outputs_rk_empty_past {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_empty_past;
typedef struct epinow2_secondary_inputs_outputs_rk_obs_weights {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_obs_weights;
typedef struct epinow2_secondary_inputs_outputs_rk_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_params_hi;
typedef struct epinow2_secondary_inputs_outputs_rk_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_params_lo;
typedef struct epinow2_secondary_inputs_outputs_rk_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_prior_code;
typedef struct epinow2_secondary_inputs_outputs_rk_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_prior_gamma_scale;
typedef struct epinow2_secondary_inputs_outputs_rk_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_prior_p1;
typedef struct epinow2_secondary_inputs_outputs_rk_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_inputs_outputs_rk_prior_p2;
typedef struct epinow2_secondary_inputs_outputs {
  epinow2_secondary_inputs_outputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_secondary_inputs_outputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_secondary_inputs_outputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_secondary_inputs_outputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_secondary_inputs_outputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_secondary_inputs_outputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_secondary_inputs_outputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_secondary_inputs_outputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_secondary_inputs_outputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_secondary_inputs_outputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_secondary_inputs_outputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_secondary_inputs_outputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_secondary_inputs_outputs_rk_dp_pos_sd rk_dp_pos_sd;
  epinow2_secondary_inputs_outputs_rk_empty_past rk_empty_past;
  int64_t rk_n_dp;
  int64_t rk_n_dp_bvn;
  int64_t rk_n_dp_flat;
  int64_t rk_n_dp_free;
  int64_t rk_n_dp_pos;
  int64_t rk_n_np_est;
  int64_t rk_n_np_values;
  int64_t rk_n_params;
  int64_t rk_obs_family_code;
  epinow2_secondary_inputs_outputs_rk_obs_weights rk_obs_weights;
  epinow2_secondary_inputs_outputs_rk_params_hi rk_params_hi;
  epinow2_secondary_inputs_outputs_rk_params_lo rk_params_lo;
  epinow2_secondary_inputs_outputs_rk_prior_code rk_prior_code;
  epinow2_secondary_inputs_outputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_secondary_inputs_outputs_rk_prior_p1 rk_prior_p1;
  epinow2_secondary_inputs_outputs_rk_prior_p2 rk_prior_p2;
} epinow2_secondary_inputs_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_secondary_inputs(const epinow2_secondary_inputs_inputs* rk_inputs, epinow2_secondary_inputs_outputs* rk_outputs);
int epinow2_secondary_inputs_ws(rk_cpp_workspace* rk_workspace, const epinow2_secondary_inputs_inputs* rk_inputs, epinow2_secondary_inputs_outputs* rk_outputs);
rk_cpp_workspace* epinow2_secondary_inputs_workspace_new(void);
void epinow2_secondary_inputs_workspace_free(rk_cpp_workspace* rk_workspace);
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
int epinow2_secondary_lp(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_empty_past_data, int64_t rk_empty_past_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, int64_t rk_obs_family_code, bool rk_obs_scale, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, int64_t rk__ppl_last_day_of_week_simplex, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_reporting_pmf_out_len, const int64_t* rk_reporting_pmf_comp_lens_data, int64_t rk_reporting_pmf_comp_lens_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_reporting_pmf_comp_starts_data, int64_t rk_reporting_pmf_comp_starts_size, bool rk__ppl_dirichlet_valid_day_of_week_simplex, const double* rk__ppl_dirichlet_powers_day_of_week_simplex_data, int64_t rk__ppl_dirichlet_powers_day_of_week_simplex_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, const int64_t* rk_reporting_pmf_comp_prev_n_data, int64_t rk_reporting_pmf_comp_prev_n_size, double rk__ppl_dirichlet_normalizer_day_of_week_simplex, double* rk_result_data);
int epinow2_secondary_lp_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_empty_past_data, int64_t rk_empty_past_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, int64_t rk_obs_family_code, bool rk_obs_scale, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, int64_t rk__ppl_last_day_of_week_simplex, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_reporting_pmf_out_len, const int64_t* rk_reporting_pmf_comp_lens_data, int64_t rk_reporting_pmf_comp_lens_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_reporting_pmf_comp_starts_data, int64_t rk_reporting_pmf_comp_starts_size, bool rk__ppl_dirichlet_valid_day_of_week_simplex, const double* rk__ppl_dirichlet_powers_day_of_week_simplex_data, int64_t rk__ppl_dirichlet_powers_day_of_week_simplex_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, const int64_t* rk_reporting_pmf_comp_prev_n_data, int64_t rk_reporting_pmf_comp_prev_n_size, double rk__ppl_dirichlet_normalizer_day_of_week_simplex, double* rk_result_data);
rk_cpp_workspace* epinow2_secondary_lp_workspace_new(void);
void epinow2_secondary_lp_workspace_free(rk_cpp_workspace* rk_workspace);
int epinow2_secondary_lp_gradient(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_empty_past_data, int64_t rk_empty_past_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, int64_t rk_obs_family_code, bool rk_obs_scale, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, int64_t rk__ppl_last_day_of_week_simplex, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_reporting_pmf_out_len, const int64_t* rk_reporting_pmf_comp_lens_data, int64_t rk_reporting_pmf_comp_lens_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_reporting_pmf_comp_starts_data, int64_t rk_reporting_pmf_comp_starts_size, bool rk__ppl_dirichlet_valid_day_of_week_simplex, const double* rk__ppl_dirichlet_powers_day_of_week_simplex_data, int64_t rk__ppl_dirichlet_powers_day_of_week_simplex_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, const int64_t* rk_reporting_pmf_comp_prev_n_data, int64_t rk_reporting_pmf_comp_prev_n_size, double rk__ppl_dirichlet_normalizer_day_of_week_simplex, double* rk_result_data, double* rk_unconstrained_gradient);
int epinow2_secondary_lp_gradient_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_empty_past_data, int64_t rk_empty_past_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, int64_t rk_obs_family_code, bool rk_obs_scale, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, int64_t rk__ppl_last_day_of_week_simplex, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_reporting_pmf_out_len, const int64_t* rk_reporting_pmf_comp_lens_data, int64_t rk_reporting_pmf_comp_lens_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_reporting_pmf_comp_starts_data, int64_t rk_reporting_pmf_comp_starts_size, bool rk__ppl_dirichlet_valid_day_of_week_simplex, const double* rk__ppl_dirichlet_powers_day_of_week_simplex_data, int64_t rk__ppl_dirichlet_powers_day_of_week_simplex_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, const int64_t* rk_reporting_pmf_comp_prev_n_data, int64_t rk_reporting_pmf_comp_prev_n_size, double rk__ppl_dirichlet_normalizer_day_of_week_simplex, double* rk_result_data, double* rk_unconstrained_gradient);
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
typedef struct epinow2_secondary_data_inputs_rk_dp_bvn_mean {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_bvn_mean;
typedef struct epinow2_secondary_data_inputs_rk_dp_bvn_pos {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_bvn_pos;
typedef struct epinow2_secondary_data_inputs_rk_dp_bvn_rho {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_bvn_rho;
typedef struct epinow2_secondary_data_inputs_rk_dp_bvn_s1 {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_bvn_s1;
typedef struct epinow2_secondary_data_inputs_rk_dp_bvn_s2 {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_bvn_s2;
typedef struct epinow2_secondary_data_inputs_rk_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_flat_lo;
typedef struct epinow2_secondary_data_inputs_rk_dp_flat_pos {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_flat_pos;
typedef struct epinow2_secondary_data_inputs_rk_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_free_mean;
typedef struct epinow2_secondary_data_inputs_rk_dp_free_pos {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_free_pos;
typedef struct epinow2_secondary_data_inputs_rk_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_free_sd;
typedef struct epinow2_secondary_data_inputs_rk_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_pos_mean;
typedef struct epinow2_secondary_data_inputs_rk_dp_pos_pos {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_pos_pos;
typedef struct epinow2_secondary_data_inputs_rk_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_dp_pos_sd;
typedef struct epinow2_secondary_data_inputs_rk_empty_past {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_empty_past;
typedef struct epinow2_secondary_data_inputs_rk_obs {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_obs;
typedef struct epinow2_secondary_data_inputs_rk_obs_weights {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_obs_weights;
typedef struct epinow2_secondary_data_inputs_rk_params_hi {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_params_hi;
typedef struct epinow2_secondary_data_inputs_rk_params_lo {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_params_lo;
typedef struct epinow2_secondary_data_inputs_rk_primary {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_primary;
typedef struct epinow2_secondary_data_inputs_rk_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_prior_code;
typedef struct epinow2_secondary_data_inputs_rk_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_prior_gamma_scale;
typedef struct epinow2_secondary_data_inputs_rk_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_prior_p1;
typedef struct epinow2_secondary_data_inputs_rk_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_secondary_data_inputs_rk_prior_p2;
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
  epinow2_secondary_data_inputs_rk_delay_shift rk_delay_shift;
  epinow2_secondary_data_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_secondary_data_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_secondary_data_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_secondary_data_inputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_secondary_data_inputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_secondary_data_inputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_secondary_data_inputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_secondary_data_inputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_secondary_data_inputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_secondary_data_inputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_secondary_data_inputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_secondary_data_inputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_secondary_data_inputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_secondary_data_inputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_secondary_data_inputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_secondary_data_inputs_rk_dp_pos_sd rk_dp_pos_sd;
  epinow2_secondary_data_inputs_rk_empty_past rk_empty_past;
  double rk_fraction_observed;
  bool rk_historic;
  int64_t rk_n_dp;
  int64_t rk_n_dp_bvn;
  int64_t rk_n_dp_flat;
  int64_t rk_n_dp_free;
  int64_t rk_n_dp_pos;
  int64_t rk_n_np_est;
  int64_t rk_n_np_values;
  int64_t rk_n_params;
  int64_t rk_n_time;
  epinow2_secondary_data_inputs_rk_obs rk_obs;
  int64_t rk_obs_family_code;
  bool rk_obs_scale;
  epinow2_secondary_data_inputs_rk_obs_weights rk_obs_weights;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_fraction;
  epinow2_secondary_data_inputs_rk_params_hi rk_params_hi;
  epinow2_secondary_data_inputs_rk_params_lo rk_params_lo;
  int64_t rk_predict;
  epinow2_secondary_data_inputs_rk_primary rk_primary;
  bool rk_primary_current_additive;
  bool rk_primary_hist_additive;
  epinow2_secondary_data_inputs_rk_prior_code rk_prior_code;
  epinow2_secondary_data_inputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_secondary_data_inputs_rk_prior_p1 rk_prior_p1;
  epinow2_secondary_data_inputs_rk_prior_p2 rk_prior_p2;
  double rk_reporting_overdispersion;
  int64_t rk_week_effect;
} epinow2_secondary_data_inputs;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_delay_np_est_alpha {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_delay_np_est_alpha;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_dp_flat_lo;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_dp_free_mean;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_dp_free_sd;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_dp_pos_mean;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_dp_pos_sd;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_params_hi;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_params_lo;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_prior_code;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_prior_gamma_scale;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_prior_p1;
typedef struct epinow2_secondary_data_outputs_rk_prior_input_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_input_prior_p2;
typedef struct epinow2_secondary_data_outputs_rk_params_lower {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_params_lower;
typedef struct epinow2_secondary_data_outputs_rk_prior_delay_np_est_alpha {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_delay_np_est_alpha;
typedef struct epinow2_secondary_data_outputs_rk_prior_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_dp_flat_lo;
typedef struct epinow2_secondary_data_outputs_rk_prior_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_dp_free_mean;
typedef struct epinow2_secondary_data_outputs_rk_prior_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_dp_free_sd;
typedef struct epinow2_secondary_data_outputs_rk_prior_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_dp_pos_mean;
typedef struct epinow2_secondary_data_outputs_rk_prior_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_dp_pos_sd;
typedef struct epinow2_secondary_data_outputs_rk_prior_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_params_hi;
typedef struct epinow2_secondary_data_outputs_rk_prior_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_params_lo;
typedef struct epinow2_secondary_data_outputs_rk_prior_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_prior_code;
typedef struct epinow2_secondary_data_outputs_rk_prior_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_prior_gamma_scale;
typedef struct epinow2_secondary_data_outputs_rk_prior_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_prior_p1;
typedef struct epinow2_secondary_data_outputs_rk_prior_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_prior_prior_p2;
typedef struct epinow2_secondary_data_outputs_rk_delay_components_np_est_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_delay_components_np_est_starts;
typedef struct epinow2_secondary_data_outputs_rk_delay_components_np_est_stops {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_delay_components_np_est_stops;
typedef struct epinow2_secondary_data_outputs_rk_delay_components_p_offsets {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_delay_components_p_offsets;
typedef struct epinow2_secondary_data_outputs_rk_reporting_pmf_comp_lens {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_reporting_pmf_comp_lens;
typedef struct epinow2_secondary_data_outputs_rk_truncation_cmf_comp_lens {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_truncation_cmf_comp_lens;
typedef struct epinow2_secondary_data_outputs_rk_truncation_cmf_comp_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_truncation_cmf_comp_starts;
typedef struct epinow2_secondary_data_outputs_rk_reporting_pmf_comp_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_reporting_pmf_comp_starts;
typedef struct epinow2_secondary_data_outputs_rk__ppl_dirichlet_powers_day_of_week_simplex {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk__ppl_dirichlet_powers_day_of_week_simplex;
typedef struct epinow2_secondary_data_outputs_rk_truncation_cmf_comp_prev_n {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_truncation_cmf_comp_prev_n;
typedef struct epinow2_secondary_data_outputs_rk_reporting_pmf_comp_prev_n {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_secondary_data_outputs_rk_reporting_pmf_comp_prev_n;
typedef struct epinow2_secondary_data_outputs {
  int64_t rk_delay_np_est_raw_length;
  int64_t rk_delay_params_bvn_z_length;
  int64_t rk_delay_params_flat_length;
  int64_t rk_delay_params_free_length;
  int64_t rk_delay_params_pos_length;
  int64_t rk_params_length;
  epinow2_secondary_data_outputs_rk_prior_input_delay_np_est_alpha rk_prior_input_delay_np_est_alpha;
  epinow2_secondary_data_outputs_rk_prior_input_dp_flat_lo rk_prior_input_dp_flat_lo;
  epinow2_secondary_data_outputs_rk_prior_input_dp_free_mean rk_prior_input_dp_free_mean;
  epinow2_secondary_data_outputs_rk_prior_input_dp_free_sd rk_prior_input_dp_free_sd;
  epinow2_secondary_data_outputs_rk_prior_input_dp_pos_mean rk_prior_input_dp_pos_mean;
  epinow2_secondary_data_outputs_rk_prior_input_dp_pos_sd rk_prior_input_dp_pos_sd;
  epinow2_secondary_data_outputs_rk_prior_input_params_hi rk_prior_input_params_hi;
  epinow2_secondary_data_outputs_rk_prior_input_params_lo rk_prior_input_params_lo;
  epinow2_secondary_data_outputs_rk_prior_input_prior_code rk_prior_input_prior_code;
  epinow2_secondary_data_outputs_rk_prior_input_prior_gamma_scale rk_prior_input_prior_gamma_scale;
  epinow2_secondary_data_outputs_rk_prior_input_prior_p1 rk_prior_input_prior_p1;
  epinow2_secondary_data_outputs_rk_prior_input_prior_p2 rk_prior_input_prior_p2;
  epinow2_secondary_data_outputs_rk_params_lower rk_params_lower;
  epinow2_secondary_data_outputs_rk_prior_delay_np_est_alpha rk_prior_delay_np_est_alpha;
  epinow2_secondary_data_outputs_rk_prior_dp_flat_lo rk_prior_dp_flat_lo;
  epinow2_secondary_data_outputs_rk_prior_dp_free_mean rk_prior_dp_free_mean;
  epinow2_secondary_data_outputs_rk_prior_dp_free_sd rk_prior_dp_free_sd;
  epinow2_secondary_data_outputs_rk_prior_dp_pos_mean rk_prior_dp_pos_mean;
  epinow2_secondary_data_outputs_rk_prior_dp_pos_sd rk_prior_dp_pos_sd;
  epinow2_secondary_data_outputs_rk_prior_params_hi rk_prior_params_hi;
  epinow2_secondary_data_outputs_rk_prior_params_lo rk_prior_params_lo;
  epinow2_secondary_data_outputs_rk_prior_prior_code rk_prior_prior_code;
  epinow2_secondary_data_outputs_rk_prior_prior_gamma_scale rk_prior_prior_gamma_scale;
  epinow2_secondary_data_outputs_rk_prior_prior_p1 rk_prior_prior_p1;
  epinow2_secondary_data_outputs_rk_prior_prior_p2 rk_prior_prior_p2;
  int64_t rk__ppl_last_day_of_week_simplex;
  epinow2_secondary_data_outputs_rk_delay_components_np_est_starts rk_delay_components_np_est_starts;
  epinow2_secondary_data_outputs_rk_delay_components_np_est_stops rk_delay_components_np_est_stops;
  int64_t rk_delay_components_n_comp;
  epinow2_secondary_data_outputs_rk_delay_components_p_offsets rk_delay_components_p_offsets;
  int64_t rk_reporting_pmf_out_len;
  epinow2_secondary_data_outputs_rk_reporting_pmf_comp_lens rk_reporting_pmf_comp_lens;
  int64_t rk_truncation_cmf_out_len;
  epinow2_secondary_data_outputs_rk_truncation_cmf_comp_lens rk_truncation_cmf_comp_lens;
  epinow2_secondary_data_outputs_rk_truncation_cmf_comp_starts rk_truncation_cmf_comp_starts;
  epinow2_secondary_data_outputs_rk_reporting_pmf_comp_starts rk_reporting_pmf_comp_starts;
  bool rk__ppl_dirichlet_valid_day_of_week_simplex;
  epinow2_secondary_data_outputs_rk__ppl_dirichlet_powers_day_of_week_simplex rk__ppl_dirichlet_powers_day_of_week_simplex;
  epinow2_secondary_data_outputs_rk_truncation_cmf_comp_prev_n rk_truncation_cmf_comp_prev_n;
  epinow2_secondary_data_outputs_rk_reporting_pmf_comp_prev_n rk_reporting_pmf_comp_prev_n;
  double rk__ppl_dirichlet_normalizer_day_of_week_simplex;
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

#ifndef RK_CPP_C_HEADER_epinow2_secondary_paths_INCLUDED
#define RK_CPP_C_HEADER_epinow2_secondary_paths_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif

#ifdef __cplusplus
extern "C" {
#endif
int epinow2_secondary_paths(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_empty_past_data, int64_t rk_empty_past_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, int64_t rk_obs_family_code, bool rk_obs_scale, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, int64_t rk__ppl_last_day_of_week_simplex, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_reporting_pmf_out_len, const int64_t* rk_reporting_pmf_comp_lens_data, int64_t rk_reporting_pmf_comp_lens_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_reporting_pmf_comp_starts_data, int64_t rk_reporting_pmf_comp_starts_size, bool rk__ppl_dirichlet_valid_day_of_week_simplex, const double* rk__ppl_dirichlet_powers_day_of_week_simplex_data, int64_t rk__ppl_dirichlet_powers_day_of_week_simplex_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, const int64_t* rk_reporting_pmf_comp_prev_n_data, int64_t rk_reporting_pmf_comp_prev_n_size, double rk__ppl_dirichlet_normalizer_day_of_week_simplex, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
int epinow2_secondary_paths_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_accumulate_data, int64_t rk_accumulate_size, bool rk_any_accumulate, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, bool rk_cumulative, bool rk_current, const int64_t* rk_day_of_week_data, int64_t rk_day_of_week_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_reporting, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_empty_past_data, int64_t rk_empty_past_size, double rk_fraction_observed, bool rk_historic, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_obs_data, int64_t rk_obs_size, int64_t rk_obs_family_code, bool rk_obs_scale, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_fraction, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, int64_t rk_predict, const double* rk_primary_data, int64_t rk_primary_size, bool rk_primary_current_additive, bool rk_primary_hist_additive, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, double rk_reporting_overdispersion, int64_t rk_week_effect, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, int64_t rk__ppl_last_day_of_week_simplex, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_reporting_pmf_out_len, const int64_t* rk_reporting_pmf_comp_lens_data, int64_t rk_reporting_pmf_comp_lens_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_reporting_pmf_comp_starts_data, int64_t rk_reporting_pmf_comp_starts_size, bool rk__ppl_dirichlet_valid_day_of_week_simplex, const double* rk__ppl_dirichlet_powers_day_of_week_simplex_data, int64_t rk__ppl_dirichlet_powers_day_of_week_simplex_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, const int64_t* rk_reporting_pmf_comp_prev_n_data, int64_t rk_reporting_pmf_comp_prev_n_size, double rk__ppl_dirichlet_normalizer_day_of_week_simplex, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
rk_cpp_workspace* epinow2_secondary_paths_workspace_new(void);
void epinow2_secondary_paths_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_truncation_inputs_INCLUDED
#define RK_CPP_C_HEADER_epinow2_truncation_inputs_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_truncation_inputs_inputs_rk_snapshots {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_snapshots;
typedef struct epinow2_truncation_inputs_inputs_rk_obs_dist {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_obs_dist;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_max;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_types_groups;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_types_id;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_types_p;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_params_lower {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_params_lower;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_params_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_params_mean;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_params_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_params_sd;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_params_groups;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_weight {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_weight;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_prior_log {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_prior_log;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_prior_corr {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_prior_corr;
typedef struct epinow2_truncation_inputs_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_truncation_inputs_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_params_lower;
typedef struct epinow2_truncation_inputs_inputs_rk_params_upper {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_params_upper;
typedef struct epinow2_truncation_inputs_inputs_rk_prior_dist {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_prior_dist;
typedef struct epinow2_truncation_inputs_inputs_rk_prior_dist_params {
  const double* data;
  int64_t length;
} epinow2_truncation_inputs_inputs_rk_prior_dist_params;
typedef struct epinow2_truncation_inputs_inputs {
  epinow2_truncation_inputs_inputs_rk_snapshots rk_snapshots;
  epinow2_truncation_inputs_inputs_rk_obs_dist rk_obs_dist;
  int64_t rk_n_time;
  epinow2_truncation_inputs_inputs_rk_delay_max rk_delay_max;
  epinow2_truncation_inputs_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_truncation_inputs_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_truncation_inputs_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_truncation_inputs_inputs_rk_delay_types_p rk_delay_types_p;
  int64_t rk_delay_id_truncation;
  epinow2_truncation_inputs_inputs_rk_delay_params_lower rk_delay_params_lower;
  epinow2_truncation_inputs_inputs_rk_delay_params_mean rk_delay_params_mean;
  epinow2_truncation_inputs_inputs_rk_delay_params_sd rk_delay_params_sd;
  epinow2_truncation_inputs_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_truncation_inputs_inputs_rk_delay_weight rk_delay_weight;
  epinow2_truncation_inputs_inputs_rk_delay_prior_log rk_delay_prior_log;
  epinow2_truncation_inputs_inputs_rk_delay_prior_corr rk_delay_prior_corr;
  epinow2_truncation_inputs_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_truncation_inputs_inputs_rk_params_lower rk_params_lower;
  epinow2_truncation_inputs_inputs_rk_params_upper rk_params_upper;
  epinow2_truncation_inputs_inputs_rk_prior_dist rk_prior_dist;
  epinow2_truncation_inputs_inputs_rk_prior_dist_params rk_prior_dist_params;
  int64_t rk_observation_family;
  double rk_obs_weight;
} epinow2_truncation_inputs_inputs;
typedef struct epinow2_truncation_inputs_outputs_rk_case_curve {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_case_curve;
typedef struct epinow2_truncation_inputs_outputs_rk_case_times {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_case_times;
typedef struct epinow2_truncation_inputs_outputs_rk_cases {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_cases;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_bvn_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_bvn_mean;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_bvn_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_bvn_pos;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_bvn_rho {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_bvn_rho;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_bvn_s1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_bvn_s1;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_bvn_s2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_bvn_s2;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_flat_lo;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_flat_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_flat_pos;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_free_mean;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_free_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_free_pos;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_free_sd;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_pos_mean;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_pos_pos {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_pos_pos;
typedef struct epinow2_truncation_inputs_outputs_rk_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_dp_pos_sd;
typedef struct epinow2_truncation_inputs_outputs_rk_latest_reports {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_latest_reports;
typedef struct epinow2_truncation_inputs_outputs_rk_no_accumulation {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_no_accumulation;
typedef struct epinow2_truncation_inputs_outputs_rk_obs_weights {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_obs_weights;
typedef struct epinow2_truncation_inputs_outputs_rk_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_params_hi;
typedef struct epinow2_truncation_inputs_outputs_rk_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_params_lo;
typedef struct epinow2_truncation_inputs_outputs_rk_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_prior_code;
typedef struct epinow2_truncation_inputs_outputs_rk_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_prior_gamma_scale;
typedef struct epinow2_truncation_inputs_outputs_rk_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_prior_p1;
typedef struct epinow2_truncation_inputs_outputs_rk_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_prior_p2;
typedef struct epinow2_truncation_inputs_outputs_rk_recon_curve {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_recon_curve;
typedef struct epinow2_truncation_inputs_outputs_rk_recon_reports {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_recon_reports;
typedef struct epinow2_truncation_inputs_outputs_rk_whole_days {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_inputs_outputs_rk_whole_days;
typedef struct epinow2_truncation_inputs_outputs {
  epinow2_truncation_inputs_outputs_rk_case_curve rk_case_curve;
  epinow2_truncation_inputs_outputs_rk_case_times rk_case_times;
  epinow2_truncation_inputs_outputs_rk_cases rk_cases;
  epinow2_truncation_inputs_outputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_truncation_inputs_outputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_truncation_inputs_outputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_truncation_inputs_outputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_truncation_inputs_outputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_truncation_inputs_outputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_truncation_inputs_outputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_truncation_inputs_outputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_truncation_inputs_outputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_truncation_inputs_outputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_truncation_inputs_outputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_truncation_inputs_outputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_truncation_inputs_outputs_rk_dp_pos_sd rk_dp_pos_sd;
  epinow2_truncation_inputs_outputs_rk_latest_reports rk_latest_reports;
  int64_t rk_n_dp;
  int64_t rk_n_dp_bvn;
  int64_t rk_n_dp_flat;
  int64_t rk_n_dp_free;
  int64_t rk_n_dp_pos;
  int64_t rk_n_np_est;
  int64_t rk_n_np_values;
  int64_t rk_n_params;
  epinow2_truncation_inputs_outputs_rk_no_accumulation rk_no_accumulation;
  int64_t rk_obs_family_code;
  epinow2_truncation_inputs_outputs_rk_obs_weights rk_obs_weights;
  epinow2_truncation_inputs_outputs_rk_params_hi rk_params_hi;
  epinow2_truncation_inputs_outputs_rk_params_lo rk_params_lo;
  epinow2_truncation_inputs_outputs_rk_prior_code rk_prior_code;
  epinow2_truncation_inputs_outputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_truncation_inputs_outputs_rk_prior_p1 rk_prior_p1;
  epinow2_truncation_inputs_outputs_rk_prior_p2 rk_prior_p2;
  epinow2_truncation_inputs_outputs_rk_recon_curve rk_recon_curve;
  epinow2_truncation_inputs_outputs_rk_recon_reports rk_recon_reports;
  epinow2_truncation_inputs_outputs_rk_whole_days rk_whole_days;
} epinow2_truncation_inputs_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_truncation_inputs(const epinow2_truncation_inputs_inputs* rk_inputs, epinow2_truncation_inputs_outputs* rk_outputs);
int epinow2_truncation_inputs_ws(rk_cpp_workspace* rk_workspace, const epinow2_truncation_inputs_inputs* rk_inputs, epinow2_truncation_inputs_outputs* rk_outputs);
rk_cpp_workspace* epinow2_truncation_inputs_workspace_new(void);
void epinow2_truncation_inputs_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_truncation_lp_INCLUDED
#define RK_CPP_C_HEADER_epinow2_truncation_lp_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif

#ifdef __cplusplus
extern "C" {
#endif
int epinow2_truncation_lp(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_case_curve_data, int64_t rk_case_curve_size, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_latest_reports_data, int64_t rk_latest_reports_size, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_no_accumulation_data, int64_t rk_no_accumulation_size, int64_t rk_obs_family_code, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_sigma, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, const int64_t* rk_recon_curve_data, int64_t rk_recon_curve_size, const double* rk_recon_reports_data, int64_t rk_recon_reports_size, double rk_reporting_overdispersion, double rk_sigma, const double* rk_whole_days_data, int64_t rk_whole_days_size, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, double* rk_result_data);
int epinow2_truncation_lp_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_case_curve_data, int64_t rk_case_curve_size, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_latest_reports_data, int64_t rk_latest_reports_size, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_no_accumulation_data, int64_t rk_no_accumulation_size, int64_t rk_obs_family_code, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_sigma, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, const int64_t* rk_recon_curve_data, int64_t rk_recon_curve_size, const double* rk_recon_reports_data, int64_t rk_recon_reports_size, double rk_reporting_overdispersion, double rk_sigma, const double* rk_whole_days_data, int64_t rk_whole_days_size, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, double* rk_result_data);
rk_cpp_workspace* epinow2_truncation_lp_workspace_new(void);
void epinow2_truncation_lp_workspace_free(rk_cpp_workspace* rk_workspace);
int epinow2_truncation_lp_gradient(const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_case_curve_data, int64_t rk_case_curve_size, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_latest_reports_data, int64_t rk_latest_reports_size, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_no_accumulation_data, int64_t rk_no_accumulation_size, int64_t rk_obs_family_code, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_sigma, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, const int64_t* rk_recon_curve_data, int64_t rk_recon_curve_size, const double* rk_recon_reports_data, int64_t rk_recon_reports_size, double rk_reporting_overdispersion, double rk_sigma, const double* rk_whole_days_data, int64_t rk_whole_days_size, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, double* rk_result_data, double* rk_unconstrained_gradient);
int epinow2_truncation_lp_gradient_ws(rk_cpp_workspace* rk_workspace, const double* rk_unconstrained_data, int64_t rk_unconstrained_size, const int64_t* rk_case_curve_data, int64_t rk_case_curve_size, const int64_t* rk_case_times_data, int64_t rk_case_times_size, const int64_t* rk_cases_data, int64_t rk_cases_size, const int64_t* rk_delay_dist_data, int64_t rk_delay_dist_size, int64_t rk_delay_id_truncation, const int64_t* rk_delay_max_data, int64_t rk_delay_max_size, const double* rk_delay_np_est_alpha_data, int64_t rk_delay_np_est_alpha_size, const int64_t* rk_delay_np_est_groups_data, int64_t rk_delay_np_est_groups_size, const int64_t* rk_delay_np_est_pos_data, int64_t rk_delay_np_est_pos_size, int64_t rk_delay_np_est_raw_length, const double* rk_delay_np_pmf_data, int64_t rk_delay_np_pmf_size, const int64_t* rk_delay_np_pmf_groups_data, int64_t rk_delay_np_pmf_groups_size, int64_t rk_delay_params_bvn_z_length, int64_t rk_delay_params_flat_length, int64_t rk_delay_params_free_length, const int64_t* rk_delay_params_groups_data, int64_t rk_delay_params_groups_size, int64_t rk_delay_params_pos_length, const int64_t* rk_delay_shift_data, int64_t rk_delay_shift_size, const int64_t* rk_delay_types_groups_data, int64_t rk_delay_types_groups_size, const int64_t* rk_delay_types_id_data, int64_t rk_delay_types_id_size, const int64_t* rk_delay_types_p_data, int64_t rk_delay_types_p_size, const double* rk_dp_bvn_mean_data, int64_t rk_dp_bvn_mean_size, const int64_t* rk_dp_bvn_pos_data, int64_t rk_dp_bvn_pos_size, const double* rk_dp_bvn_rho_data, int64_t rk_dp_bvn_rho_size, const double* rk_dp_bvn_s1_data, int64_t rk_dp_bvn_s1_size, const double* rk_dp_bvn_s2_data, int64_t rk_dp_bvn_s2_size, const double* rk_dp_flat_lo_data, int64_t rk_dp_flat_lo_size, const int64_t* rk_dp_flat_pos_data, int64_t rk_dp_flat_pos_size, const double* rk_dp_free_mean_data, int64_t rk_dp_free_mean_size, const int64_t* rk_dp_free_pos_data, int64_t rk_dp_free_pos_size, const double* rk_dp_free_sd_data, int64_t rk_dp_free_sd_size, const double* rk_dp_pos_mean_data, int64_t rk_dp_pos_mean_size, const int64_t* rk_dp_pos_pos_data, int64_t rk_dp_pos_pos_size, const double* rk_dp_pos_sd_data, int64_t rk_dp_pos_sd_size, const double* rk_latest_reports_data, int64_t rk_latest_reports_size, int64_t rk_n_dp, int64_t rk_n_np_values, int64_t rk_n_time, const int64_t* rk_no_accumulation_data, int64_t rk_no_accumulation_size, int64_t rk_obs_family_code, const double* rk_obs_weights_data, int64_t rk_obs_weights_size, int64_t rk_param_id_dispersion, int64_t rk_param_id_sigma, const double* rk_params_hi_data, int64_t rk_params_hi_size, int64_t rk_params_length, const double* rk_params_lo_data, int64_t rk_params_lo_size, const int64_t* rk_prior_code_data, int64_t rk_prior_code_size, const double* rk_prior_gamma_scale_data, int64_t rk_prior_gamma_scale_size, const double* rk_prior_input_delay_np_est_alpha_data, int64_t rk_prior_input_delay_np_est_alpha_size, const double* rk_prior_input_dp_flat_lo_data, int64_t rk_prior_input_dp_flat_lo_size, const double* rk_prior_input_dp_free_mean_data, int64_t rk_prior_input_dp_free_mean_size, const double* rk_prior_input_dp_free_sd_data, int64_t rk_prior_input_dp_free_sd_size, const double* rk_prior_input_dp_pos_mean_data, int64_t rk_prior_input_dp_pos_mean_size, const double* rk_prior_input_dp_pos_sd_data, int64_t rk_prior_input_dp_pos_sd_size, const double* rk_prior_input_params_hi_data, int64_t rk_prior_input_params_hi_size, const double* rk_prior_input_params_lo_data, int64_t rk_prior_input_params_lo_size, const int64_t* rk_prior_input_prior_code_data, int64_t rk_prior_input_prior_code_size, const double* rk_prior_input_prior_gamma_scale_data, int64_t rk_prior_input_prior_gamma_scale_size, const double* rk_prior_input_prior_p1_data, int64_t rk_prior_input_prior_p1_size, const double* rk_prior_input_prior_p2_data, int64_t rk_prior_input_prior_p2_size, const double* rk_prior_p1_data, int64_t rk_prior_p1_size, const double* rk_prior_p2_data, int64_t rk_prior_p2_size, const int64_t* rk_recon_curve_data, int64_t rk_recon_curve_size, const double* rk_recon_reports_data, int64_t rk_recon_reports_size, double rk_reporting_overdispersion, double rk_sigma, const double* rk_whole_days_data, int64_t rk_whole_days_size, const double* rk_params_lower_data, int64_t rk_params_lower_size, const double* rk_prior_delay_np_est_alpha_data, int64_t rk_prior_delay_np_est_alpha_size, const double* rk_prior_dp_flat_lo_data, int64_t rk_prior_dp_flat_lo_size, const double* rk_prior_dp_free_mean_data, int64_t rk_prior_dp_free_mean_size, const double* rk_prior_dp_free_sd_data, int64_t rk_prior_dp_free_sd_size, const double* rk_prior_dp_pos_mean_data, int64_t rk_prior_dp_pos_mean_size, const double* rk_prior_dp_pos_sd_data, int64_t rk_prior_dp_pos_sd_size, const double* rk_prior_params_hi_data, int64_t rk_prior_params_hi_size, const double* rk_prior_params_lo_data, int64_t rk_prior_params_lo_size, const int64_t* rk_prior_prior_code_data, int64_t rk_prior_prior_code_size, const double* rk_prior_prior_gamma_scale_data, int64_t rk_prior_prior_gamma_scale_size, const double* rk_prior_prior_p1_data, int64_t rk_prior_prior_p1_size, const double* rk_prior_prior_p2_data, int64_t rk_prior_prior_p2_size, const int64_t* rk_delay_components_np_est_starts_data, int64_t rk_delay_components_np_est_starts_size, const int64_t* rk_delay_components_np_est_stops_data, int64_t rk_delay_components_np_est_stops_size, int64_t rk_delay_components_n_comp, const int64_t* rk_delay_components_p_offsets_data, int64_t rk_delay_components_p_offsets_size, int64_t rk_truncation_cmf_out_len, const int64_t* rk_truncation_cmf_comp_lens_data, int64_t rk_truncation_cmf_comp_lens_size, const int64_t* rk_truncation_cmf_comp_starts_data, int64_t rk_truncation_cmf_comp_starts_size, const int64_t* rk_truncation_cmf_comp_prev_n_data, int64_t rk_truncation_cmf_comp_prev_n_size, double* rk_result_data, double* rk_unconstrained_gradient);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_truncation_data_INCLUDED
#define RK_CPP_C_HEADER_epinow2_truncation_data_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_truncation_data_inputs_rk_case_curve {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_case_curve;
typedef struct epinow2_truncation_data_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_case_times;
typedef struct epinow2_truncation_data_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_cases;
typedef struct epinow2_truncation_data_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_dist;
typedef struct epinow2_truncation_data_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_max;
typedef struct epinow2_truncation_data_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_truncation_data_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_np_est_groups;
typedef struct epinow2_truncation_data_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_np_est_pos;
typedef struct epinow2_truncation_data_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_np_pmf;
typedef struct epinow2_truncation_data_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_truncation_data_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_params_groups;
typedef struct epinow2_truncation_data_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_shift;
typedef struct epinow2_truncation_data_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_types_groups;
typedef struct epinow2_truncation_data_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_types_id;
typedef struct epinow2_truncation_data_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_delay_types_p;
typedef struct epinow2_truncation_data_inputs_rk_dp_bvn_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_bvn_mean;
typedef struct epinow2_truncation_data_inputs_rk_dp_bvn_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_bvn_pos;
typedef struct epinow2_truncation_data_inputs_rk_dp_bvn_rho {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_bvn_rho;
typedef struct epinow2_truncation_data_inputs_rk_dp_bvn_s1 {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_bvn_s1;
typedef struct epinow2_truncation_data_inputs_rk_dp_bvn_s2 {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_bvn_s2;
typedef struct epinow2_truncation_data_inputs_rk_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_flat_lo;
typedef struct epinow2_truncation_data_inputs_rk_dp_flat_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_flat_pos;
typedef struct epinow2_truncation_data_inputs_rk_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_free_mean;
typedef struct epinow2_truncation_data_inputs_rk_dp_free_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_free_pos;
typedef struct epinow2_truncation_data_inputs_rk_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_free_sd;
typedef struct epinow2_truncation_data_inputs_rk_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_pos_mean;
typedef struct epinow2_truncation_data_inputs_rk_dp_pos_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_pos_pos;
typedef struct epinow2_truncation_data_inputs_rk_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_dp_pos_sd;
typedef struct epinow2_truncation_data_inputs_rk_latest_reports {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_latest_reports;
typedef struct epinow2_truncation_data_inputs_rk_no_accumulation {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_no_accumulation;
typedef struct epinow2_truncation_data_inputs_rk_obs_weights {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_obs_weights;
typedef struct epinow2_truncation_data_inputs_rk_params_hi {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_params_hi;
typedef struct epinow2_truncation_data_inputs_rk_params_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_params_lo;
typedef struct epinow2_truncation_data_inputs_rk_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_prior_code;
typedef struct epinow2_truncation_data_inputs_rk_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_prior_gamma_scale;
typedef struct epinow2_truncation_data_inputs_rk_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_prior_p1;
typedef struct epinow2_truncation_data_inputs_rk_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_prior_p2;
typedef struct epinow2_truncation_data_inputs_rk_recon_curve {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_recon_curve;
typedef struct epinow2_truncation_data_inputs_rk_recon_reports {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_recon_reports;
typedef struct epinow2_truncation_data_inputs_rk_whole_days {
  const double* data;
  int64_t length;
} epinow2_truncation_data_inputs_rk_whole_days;
typedef struct epinow2_truncation_data_inputs {
  epinow2_truncation_data_inputs_rk_case_curve rk_case_curve;
  epinow2_truncation_data_inputs_rk_case_times rk_case_times;
  epinow2_truncation_data_inputs_rk_cases rk_cases;
  epinow2_truncation_data_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_truncation;
  epinow2_truncation_data_inputs_rk_delay_max rk_delay_max;
  epinow2_truncation_data_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_truncation_data_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_truncation_data_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  epinow2_truncation_data_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_truncation_data_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  epinow2_truncation_data_inputs_rk_delay_params_groups rk_delay_params_groups;
  epinow2_truncation_data_inputs_rk_delay_shift rk_delay_shift;
  epinow2_truncation_data_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_truncation_data_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_truncation_data_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_truncation_data_inputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_truncation_data_inputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_truncation_data_inputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_truncation_data_inputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_truncation_data_inputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_truncation_data_inputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_truncation_data_inputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_truncation_data_inputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_truncation_data_inputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_truncation_data_inputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_truncation_data_inputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_truncation_data_inputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_truncation_data_inputs_rk_dp_pos_sd rk_dp_pos_sd;
  epinow2_truncation_data_inputs_rk_latest_reports rk_latest_reports;
  int64_t rk_n_dp;
  int64_t rk_n_dp_bvn;
  int64_t rk_n_dp_flat;
  int64_t rk_n_dp_free;
  int64_t rk_n_dp_pos;
  int64_t rk_n_np_est;
  int64_t rk_n_np_values;
  int64_t rk_n_params;
  int64_t rk_n_time;
  epinow2_truncation_data_inputs_rk_no_accumulation rk_no_accumulation;
  int64_t rk_obs_family_code;
  epinow2_truncation_data_inputs_rk_obs_weights rk_obs_weights;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_sigma;
  epinow2_truncation_data_inputs_rk_params_hi rk_params_hi;
  epinow2_truncation_data_inputs_rk_params_lo rk_params_lo;
  epinow2_truncation_data_inputs_rk_prior_code rk_prior_code;
  epinow2_truncation_data_inputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_truncation_data_inputs_rk_prior_p1 rk_prior_p1;
  epinow2_truncation_data_inputs_rk_prior_p2 rk_prior_p2;
  epinow2_truncation_data_inputs_rk_recon_curve rk_recon_curve;
  epinow2_truncation_data_inputs_rk_recon_reports rk_recon_reports;
  double rk_reporting_overdispersion;
  double rk_sigma;
  epinow2_truncation_data_inputs_rk_whole_days rk_whole_days;
} epinow2_truncation_data_inputs;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_delay_np_est_alpha {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_delay_np_est_alpha;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_dp_flat_lo;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_dp_free_mean;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_dp_free_sd;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_dp_pos_mean;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_dp_pos_sd;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_params_hi;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_params_lo;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_prior_code;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_prior_gamma_scale;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_prior_p1;
typedef struct epinow2_truncation_data_outputs_rk_prior_input_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_input_prior_p2;
typedef struct epinow2_truncation_data_outputs_rk_params_lower {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_params_lower;
typedef struct epinow2_truncation_data_outputs_rk_prior_delay_np_est_alpha {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_delay_np_est_alpha;
typedef struct epinow2_truncation_data_outputs_rk_prior_dp_flat_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_dp_flat_lo;
typedef struct epinow2_truncation_data_outputs_rk_prior_dp_free_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_dp_free_mean;
typedef struct epinow2_truncation_data_outputs_rk_prior_dp_free_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_dp_free_sd;
typedef struct epinow2_truncation_data_outputs_rk_prior_dp_pos_mean {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_dp_pos_mean;
typedef struct epinow2_truncation_data_outputs_rk_prior_dp_pos_sd {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_dp_pos_sd;
typedef struct epinow2_truncation_data_outputs_rk_prior_params_hi {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_params_hi;
typedef struct epinow2_truncation_data_outputs_rk_prior_params_lo {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_params_lo;
typedef struct epinow2_truncation_data_outputs_rk_prior_prior_code {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_prior_code;
typedef struct epinow2_truncation_data_outputs_rk_prior_prior_gamma_scale {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_prior_gamma_scale;
typedef struct epinow2_truncation_data_outputs_rk_prior_prior_p1 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_prior_p1;
typedef struct epinow2_truncation_data_outputs_rk_prior_prior_p2 {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_prior_prior_p2;
typedef struct epinow2_truncation_data_outputs_rk_delay_components_np_est_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_delay_components_np_est_starts;
typedef struct epinow2_truncation_data_outputs_rk_delay_components_np_est_stops {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_delay_components_np_est_stops;
typedef struct epinow2_truncation_data_outputs_rk_delay_components_p_offsets {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_delay_components_p_offsets;
typedef struct epinow2_truncation_data_outputs_rk_truncation_cmf_comp_lens {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_truncation_cmf_comp_lens;
typedef struct epinow2_truncation_data_outputs_rk_truncation_cmf_comp_starts {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_truncation_cmf_comp_starts;
typedef struct epinow2_truncation_data_outputs_rk_truncation_cmf_comp_prev_n {
  int64_t* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_data_outputs_rk_truncation_cmf_comp_prev_n;
typedef struct epinow2_truncation_data_outputs {
  int64_t rk_delay_np_est_raw_length;
  int64_t rk_delay_params_bvn_z_length;
  int64_t rk_delay_params_flat_length;
  int64_t rk_delay_params_free_length;
  int64_t rk_delay_params_pos_length;
  int64_t rk_params_length;
  epinow2_truncation_data_outputs_rk_prior_input_delay_np_est_alpha rk_prior_input_delay_np_est_alpha;
  epinow2_truncation_data_outputs_rk_prior_input_dp_flat_lo rk_prior_input_dp_flat_lo;
  epinow2_truncation_data_outputs_rk_prior_input_dp_free_mean rk_prior_input_dp_free_mean;
  epinow2_truncation_data_outputs_rk_prior_input_dp_free_sd rk_prior_input_dp_free_sd;
  epinow2_truncation_data_outputs_rk_prior_input_dp_pos_mean rk_prior_input_dp_pos_mean;
  epinow2_truncation_data_outputs_rk_prior_input_dp_pos_sd rk_prior_input_dp_pos_sd;
  epinow2_truncation_data_outputs_rk_prior_input_params_hi rk_prior_input_params_hi;
  epinow2_truncation_data_outputs_rk_prior_input_params_lo rk_prior_input_params_lo;
  epinow2_truncation_data_outputs_rk_prior_input_prior_code rk_prior_input_prior_code;
  epinow2_truncation_data_outputs_rk_prior_input_prior_gamma_scale rk_prior_input_prior_gamma_scale;
  epinow2_truncation_data_outputs_rk_prior_input_prior_p1 rk_prior_input_prior_p1;
  epinow2_truncation_data_outputs_rk_prior_input_prior_p2 rk_prior_input_prior_p2;
  epinow2_truncation_data_outputs_rk_params_lower rk_params_lower;
  epinow2_truncation_data_outputs_rk_prior_delay_np_est_alpha rk_prior_delay_np_est_alpha;
  epinow2_truncation_data_outputs_rk_prior_dp_flat_lo rk_prior_dp_flat_lo;
  epinow2_truncation_data_outputs_rk_prior_dp_free_mean rk_prior_dp_free_mean;
  epinow2_truncation_data_outputs_rk_prior_dp_free_sd rk_prior_dp_free_sd;
  epinow2_truncation_data_outputs_rk_prior_dp_pos_mean rk_prior_dp_pos_mean;
  epinow2_truncation_data_outputs_rk_prior_dp_pos_sd rk_prior_dp_pos_sd;
  epinow2_truncation_data_outputs_rk_prior_params_hi rk_prior_params_hi;
  epinow2_truncation_data_outputs_rk_prior_params_lo rk_prior_params_lo;
  epinow2_truncation_data_outputs_rk_prior_prior_code rk_prior_prior_code;
  epinow2_truncation_data_outputs_rk_prior_prior_gamma_scale rk_prior_prior_gamma_scale;
  epinow2_truncation_data_outputs_rk_prior_prior_p1 rk_prior_prior_p1;
  epinow2_truncation_data_outputs_rk_prior_prior_p2 rk_prior_prior_p2;
  epinow2_truncation_data_outputs_rk_delay_components_np_est_starts rk_delay_components_np_est_starts;
  epinow2_truncation_data_outputs_rk_delay_components_np_est_stops rk_delay_components_np_est_stops;
  int64_t rk_delay_components_n_comp;
  epinow2_truncation_data_outputs_rk_delay_components_p_offsets rk_delay_components_p_offsets;
  int64_t rk_truncation_cmf_out_len;
  epinow2_truncation_data_outputs_rk_truncation_cmf_comp_lens rk_truncation_cmf_comp_lens;
  epinow2_truncation_data_outputs_rk_truncation_cmf_comp_starts rk_truncation_cmf_comp_starts;
  epinow2_truncation_data_outputs_rk_truncation_cmf_comp_prev_n rk_truncation_cmf_comp_prev_n;
} epinow2_truncation_data_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_truncation_data(const epinow2_truncation_data_inputs* rk_inputs, epinow2_truncation_data_outputs* rk_outputs);
int epinow2_truncation_data_ws(rk_cpp_workspace* rk_workspace, const epinow2_truncation_data_inputs* rk_inputs, epinow2_truncation_data_outputs* rk_outputs);
rk_cpp_workspace* epinow2_truncation_data_workspace_new(void);
void epinow2_truncation_data_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_truncation_paths_INCLUDED
#define RK_CPP_C_HEADER_epinow2_truncation_paths_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_truncation_paths_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_unconstrained;
typedef struct epinow2_truncation_paths_inputs_rk_case_curve {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_case_curve;
typedef struct epinow2_truncation_paths_inputs_rk_case_times {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_case_times;
typedef struct epinow2_truncation_paths_inputs_rk_cases {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_cases;
typedef struct epinow2_truncation_paths_inputs_rk_delay_dist {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_dist;
typedef struct epinow2_truncation_paths_inputs_rk_delay_max {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_max;
typedef struct epinow2_truncation_paths_inputs_rk_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_np_est_alpha;
typedef struct epinow2_truncation_paths_inputs_rk_delay_np_est_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_np_est_groups;
typedef struct epinow2_truncation_paths_inputs_rk_delay_np_est_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_np_est_pos;
typedef struct epinow2_truncation_paths_inputs_rk_delay_np_pmf {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_np_pmf;
typedef struct epinow2_truncation_paths_inputs_rk_delay_np_pmf_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_np_pmf_groups;
typedef struct epinow2_truncation_paths_inputs_rk_delay_params_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_params_groups;
typedef struct epinow2_truncation_paths_inputs_rk_delay_shift {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_shift;
typedef struct epinow2_truncation_paths_inputs_rk_delay_types_groups {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_types_groups;
typedef struct epinow2_truncation_paths_inputs_rk_delay_types_id {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_types_id;
typedef struct epinow2_truncation_paths_inputs_rk_delay_types_p {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_types_p;
typedef struct epinow2_truncation_paths_inputs_rk_dp_bvn_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_bvn_mean;
typedef struct epinow2_truncation_paths_inputs_rk_dp_bvn_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_bvn_pos;
typedef struct epinow2_truncation_paths_inputs_rk_dp_bvn_rho {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_bvn_rho;
typedef struct epinow2_truncation_paths_inputs_rk_dp_bvn_s1 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_bvn_s1;
typedef struct epinow2_truncation_paths_inputs_rk_dp_bvn_s2 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_bvn_s2;
typedef struct epinow2_truncation_paths_inputs_rk_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_flat_lo;
typedef struct epinow2_truncation_paths_inputs_rk_dp_flat_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_flat_pos;
typedef struct epinow2_truncation_paths_inputs_rk_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_free_mean;
typedef struct epinow2_truncation_paths_inputs_rk_dp_free_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_free_pos;
typedef struct epinow2_truncation_paths_inputs_rk_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_free_sd;
typedef struct epinow2_truncation_paths_inputs_rk_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_pos_mean;
typedef struct epinow2_truncation_paths_inputs_rk_dp_pos_pos {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_pos_pos;
typedef struct epinow2_truncation_paths_inputs_rk_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_dp_pos_sd;
typedef struct epinow2_truncation_paths_inputs_rk_latest_reports {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_latest_reports;
typedef struct epinow2_truncation_paths_inputs_rk_no_accumulation {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_no_accumulation;
typedef struct epinow2_truncation_paths_inputs_rk_obs_weights {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_obs_weights;
typedef struct epinow2_truncation_paths_inputs_rk_params_hi {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_params_hi;
typedef struct epinow2_truncation_paths_inputs_rk_params_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_params_lo;
typedef struct epinow2_truncation_paths_inputs_rk_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_code;
typedef struct epinow2_truncation_paths_inputs_rk_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_gamma_scale;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_delay_np_est_alpha;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_dp_flat_lo;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_dp_free_mean;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_dp_free_sd;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_dp_pos_mean;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_dp_pos_sd;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_params_hi {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_params_hi;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_params_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_params_lo;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_prior_code;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_prior_gamma_scale;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_prior_p1;
typedef struct epinow2_truncation_paths_inputs_rk_prior_input_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_input_prior_p2;
typedef struct epinow2_truncation_paths_inputs_rk_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_p1;
typedef struct epinow2_truncation_paths_inputs_rk_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_p2;
typedef struct epinow2_truncation_paths_inputs_rk_recon_curve {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_recon_curve;
typedef struct epinow2_truncation_paths_inputs_rk_recon_reports {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_recon_reports;
typedef struct epinow2_truncation_paths_inputs_rk_whole_days {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_whole_days;
typedef struct epinow2_truncation_paths_inputs_rk_params_lower {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_params_lower;
typedef struct epinow2_truncation_paths_inputs_rk_prior_delay_np_est_alpha {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_delay_np_est_alpha;
typedef struct epinow2_truncation_paths_inputs_rk_prior_dp_flat_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_dp_flat_lo;
typedef struct epinow2_truncation_paths_inputs_rk_prior_dp_free_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_dp_free_mean;
typedef struct epinow2_truncation_paths_inputs_rk_prior_dp_free_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_dp_free_sd;
typedef struct epinow2_truncation_paths_inputs_rk_prior_dp_pos_mean {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_dp_pos_mean;
typedef struct epinow2_truncation_paths_inputs_rk_prior_dp_pos_sd {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_dp_pos_sd;
typedef struct epinow2_truncation_paths_inputs_rk_prior_params_hi {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_params_hi;
typedef struct epinow2_truncation_paths_inputs_rk_prior_params_lo {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_params_lo;
typedef struct epinow2_truncation_paths_inputs_rk_prior_prior_code {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_prior_code;
typedef struct epinow2_truncation_paths_inputs_rk_prior_prior_gamma_scale {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_prior_gamma_scale;
typedef struct epinow2_truncation_paths_inputs_rk_prior_prior_p1 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_prior_p1;
typedef struct epinow2_truncation_paths_inputs_rk_prior_prior_p2 {
  const double* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_prior_prior_p2;
typedef struct epinow2_truncation_paths_inputs_rk_delay_components_np_est_starts {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_components_np_est_starts;
typedef struct epinow2_truncation_paths_inputs_rk_delay_components_np_est_stops {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_components_np_est_stops;
typedef struct epinow2_truncation_paths_inputs_rk_delay_components_p_offsets {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_delay_components_p_offsets;
typedef struct epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_lens {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_lens;
typedef struct epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_starts {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_starts;
typedef struct epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_prev_n {
  const int64_t* data;
  int64_t length;
} epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_prev_n;
typedef struct epinow2_truncation_paths_inputs {
  epinow2_truncation_paths_inputs_rk_unconstrained rk_unconstrained;
  epinow2_truncation_paths_inputs_rk_case_curve rk_case_curve;
  epinow2_truncation_paths_inputs_rk_case_times rk_case_times;
  epinow2_truncation_paths_inputs_rk_cases rk_cases;
  epinow2_truncation_paths_inputs_rk_delay_dist rk_delay_dist;
  int64_t rk_delay_id_truncation;
  epinow2_truncation_paths_inputs_rk_delay_max rk_delay_max;
  epinow2_truncation_paths_inputs_rk_delay_np_est_alpha rk_delay_np_est_alpha;
  epinow2_truncation_paths_inputs_rk_delay_np_est_groups rk_delay_np_est_groups;
  epinow2_truncation_paths_inputs_rk_delay_np_est_pos rk_delay_np_est_pos;
  int64_t rk_delay_np_est_raw_length;
  epinow2_truncation_paths_inputs_rk_delay_np_pmf rk_delay_np_pmf;
  epinow2_truncation_paths_inputs_rk_delay_np_pmf_groups rk_delay_np_pmf_groups;
  int64_t rk_delay_params_bvn_z_length;
  int64_t rk_delay_params_flat_length;
  int64_t rk_delay_params_free_length;
  epinow2_truncation_paths_inputs_rk_delay_params_groups rk_delay_params_groups;
  int64_t rk_delay_params_pos_length;
  epinow2_truncation_paths_inputs_rk_delay_shift rk_delay_shift;
  epinow2_truncation_paths_inputs_rk_delay_types_groups rk_delay_types_groups;
  epinow2_truncation_paths_inputs_rk_delay_types_id rk_delay_types_id;
  epinow2_truncation_paths_inputs_rk_delay_types_p rk_delay_types_p;
  epinow2_truncation_paths_inputs_rk_dp_bvn_mean rk_dp_bvn_mean;
  epinow2_truncation_paths_inputs_rk_dp_bvn_pos rk_dp_bvn_pos;
  epinow2_truncation_paths_inputs_rk_dp_bvn_rho rk_dp_bvn_rho;
  epinow2_truncation_paths_inputs_rk_dp_bvn_s1 rk_dp_bvn_s1;
  epinow2_truncation_paths_inputs_rk_dp_bvn_s2 rk_dp_bvn_s2;
  epinow2_truncation_paths_inputs_rk_dp_flat_lo rk_dp_flat_lo;
  epinow2_truncation_paths_inputs_rk_dp_flat_pos rk_dp_flat_pos;
  epinow2_truncation_paths_inputs_rk_dp_free_mean rk_dp_free_mean;
  epinow2_truncation_paths_inputs_rk_dp_free_pos rk_dp_free_pos;
  epinow2_truncation_paths_inputs_rk_dp_free_sd rk_dp_free_sd;
  epinow2_truncation_paths_inputs_rk_dp_pos_mean rk_dp_pos_mean;
  epinow2_truncation_paths_inputs_rk_dp_pos_pos rk_dp_pos_pos;
  epinow2_truncation_paths_inputs_rk_dp_pos_sd rk_dp_pos_sd;
  epinow2_truncation_paths_inputs_rk_latest_reports rk_latest_reports;
  int64_t rk_n_dp;
  int64_t rk_n_np_values;
  int64_t rk_n_time;
  epinow2_truncation_paths_inputs_rk_no_accumulation rk_no_accumulation;
  int64_t rk_obs_family_code;
  epinow2_truncation_paths_inputs_rk_obs_weights rk_obs_weights;
  int64_t rk_param_id_dispersion;
  int64_t rk_param_id_sigma;
  epinow2_truncation_paths_inputs_rk_params_hi rk_params_hi;
  int64_t rk_params_length;
  epinow2_truncation_paths_inputs_rk_params_lo rk_params_lo;
  epinow2_truncation_paths_inputs_rk_prior_code rk_prior_code;
  epinow2_truncation_paths_inputs_rk_prior_gamma_scale rk_prior_gamma_scale;
  epinow2_truncation_paths_inputs_rk_prior_input_delay_np_est_alpha rk_prior_input_delay_np_est_alpha;
  epinow2_truncation_paths_inputs_rk_prior_input_dp_flat_lo rk_prior_input_dp_flat_lo;
  epinow2_truncation_paths_inputs_rk_prior_input_dp_free_mean rk_prior_input_dp_free_mean;
  epinow2_truncation_paths_inputs_rk_prior_input_dp_free_sd rk_prior_input_dp_free_sd;
  epinow2_truncation_paths_inputs_rk_prior_input_dp_pos_mean rk_prior_input_dp_pos_mean;
  epinow2_truncation_paths_inputs_rk_prior_input_dp_pos_sd rk_prior_input_dp_pos_sd;
  epinow2_truncation_paths_inputs_rk_prior_input_params_hi rk_prior_input_params_hi;
  epinow2_truncation_paths_inputs_rk_prior_input_params_lo rk_prior_input_params_lo;
  epinow2_truncation_paths_inputs_rk_prior_input_prior_code rk_prior_input_prior_code;
  epinow2_truncation_paths_inputs_rk_prior_input_prior_gamma_scale rk_prior_input_prior_gamma_scale;
  epinow2_truncation_paths_inputs_rk_prior_input_prior_p1 rk_prior_input_prior_p1;
  epinow2_truncation_paths_inputs_rk_prior_input_prior_p2 rk_prior_input_prior_p2;
  epinow2_truncation_paths_inputs_rk_prior_p1 rk_prior_p1;
  epinow2_truncation_paths_inputs_rk_prior_p2 rk_prior_p2;
  epinow2_truncation_paths_inputs_rk_recon_curve rk_recon_curve;
  epinow2_truncation_paths_inputs_rk_recon_reports rk_recon_reports;
  double rk_reporting_overdispersion;
  double rk_sigma;
  epinow2_truncation_paths_inputs_rk_whole_days rk_whole_days;
  epinow2_truncation_paths_inputs_rk_params_lower rk_params_lower;
  epinow2_truncation_paths_inputs_rk_prior_delay_np_est_alpha rk_prior_delay_np_est_alpha;
  epinow2_truncation_paths_inputs_rk_prior_dp_flat_lo rk_prior_dp_flat_lo;
  epinow2_truncation_paths_inputs_rk_prior_dp_free_mean rk_prior_dp_free_mean;
  epinow2_truncation_paths_inputs_rk_prior_dp_free_sd rk_prior_dp_free_sd;
  epinow2_truncation_paths_inputs_rk_prior_dp_pos_mean rk_prior_dp_pos_mean;
  epinow2_truncation_paths_inputs_rk_prior_dp_pos_sd rk_prior_dp_pos_sd;
  epinow2_truncation_paths_inputs_rk_prior_params_hi rk_prior_params_hi;
  epinow2_truncation_paths_inputs_rk_prior_params_lo rk_prior_params_lo;
  epinow2_truncation_paths_inputs_rk_prior_prior_code rk_prior_prior_code;
  epinow2_truncation_paths_inputs_rk_prior_prior_gamma_scale rk_prior_prior_gamma_scale;
  epinow2_truncation_paths_inputs_rk_prior_prior_p1 rk_prior_prior_p1;
  epinow2_truncation_paths_inputs_rk_prior_prior_p2 rk_prior_prior_p2;
  epinow2_truncation_paths_inputs_rk_delay_components_np_est_starts rk_delay_components_np_est_starts;
  epinow2_truncation_paths_inputs_rk_delay_components_np_est_stops rk_delay_components_np_est_stops;
  int64_t rk_delay_components_n_comp;
  epinow2_truncation_paths_inputs_rk_delay_components_p_offsets rk_delay_components_p_offsets;
  int64_t rk_truncation_cmf_out_len;
  epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_lens rk_truncation_cmf_comp_lens;
  epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_starts rk_truncation_cmf_comp_starts;
  epinow2_truncation_paths_inputs_rk_truncation_cmf_comp_prev_n rk_truncation_cmf_comp_prev_n;
} epinow2_truncation_paths_inputs;
typedef struct epinow2_truncation_paths_outputs_rk_truncation_cmf {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_paths_outputs_rk_truncation_cmf;
typedef struct epinow2_truncation_paths_outputs_rk_trunc_obs {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_paths_outputs_rk_trunc_obs;
typedef struct epinow2_truncation_paths_outputs_rk_recon_obs {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_paths_outputs_rk_recon_obs;
typedef struct epinow2_truncation_paths_outputs_rk_pointwise_rk_cases {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_truncation_paths_outputs_rk_pointwise_rk_cases;
typedef struct epinow2_truncation_paths_outputs_rk_pointwise {
  epinow2_truncation_paths_outputs_rk_pointwise_rk_cases rk_cases;
} epinow2_truncation_paths_outputs_rk_pointwise;
typedef struct epinow2_truncation_paths_outputs {
  epinow2_truncation_paths_outputs_rk_truncation_cmf rk_truncation_cmf;
  epinow2_truncation_paths_outputs_rk_trunc_obs rk_trunc_obs;
  epinow2_truncation_paths_outputs_rk_recon_obs rk_recon_obs;
  epinow2_truncation_paths_outputs_rk_pointwise rk_pointwise;
} epinow2_truncation_paths_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_truncation_paths(const epinow2_truncation_paths_inputs* rk_inputs, epinow2_truncation_paths_outputs* rk_outputs);
int epinow2_truncation_paths_ws(rk_cpp_workspace* rk_workspace, const epinow2_truncation_paths_inputs* rk_inputs, epinow2_truncation_paths_outputs* rk_outputs);
rk_cpp_workspace* epinow2_truncation_paths_workspace_new(void);
void epinow2_truncation_paths_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif
