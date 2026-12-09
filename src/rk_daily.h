#ifndef RK_CPP_C_HEADER_epinow2_coordinate_layout_INCLUDED
#define RK_CPP_C_HEADER_epinow2_coordinate_layout_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif

#ifdef __cplusplus
extern "C" {
#endif
int epinow2_coordinate_layout(int64_t rk_week_effect, int64_t rk_n_params, bool rk_gp_on, int64_t rk_gp_type, int64_t rk_gp_M, int64_t rk_estimate_r, int64_t rk_bp_n, int64_t rk_n_delay_params, int64_t rk_n_delay_np_est, int64_t* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
int epinow2_coordinate_layout_ws(rk_cpp_workspace* rk_workspace, int64_t rk_week_effect, int64_t rk_n_params, bool rk_gp_on, int64_t rk_gp_type, int64_t rk_gp_M, int64_t rk_estimate_r, int64_t rk_bp_n, int64_t rk_n_delay_params, int64_t rk_n_delay_np_est, int64_t* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
rk_cpp_workspace* epinow2_coordinate_layout_workspace_new(void);
void epinow2_coordinate_layout_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_daily_carry_rotation_INCLUDED
#define RK_CPP_C_HEADER_epinow2_daily_carry_rotation_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif
typedef struct epinow2_daily_carry_rotation_inputs_rk_unconstrained {
  const double* data;
  int64_t length;
} epinow2_daily_carry_rotation_inputs_rk_unconstrained;
typedef struct epinow2_daily_carry_rotation_inputs_rk_new_normals {
  const double* data;
  int64_t length;
} epinow2_daily_carry_rotation_inputs_rk_new_normals;
typedef struct epinow2_daily_carry_rotation_inputs {
  epinow2_daily_carry_rotation_inputs_rk_unconstrained rk_unconstrained;
  epinow2_daily_carry_rotation_inputs_rk_new_normals rk_new_normals;
  int64_t rk_week_effect;
  int64_t rk_n_params;
  bool rk_gp_on;
  int64_t rk_gp_type;
  int64_t rk_estimate_r;
  bool rk_gp_stationary;
  bool rk_gp_future_fixed;
  int64_t rk_seeding_time;
  int64_t rk_gp_fixed_from;
  int64_t rk_n_delay_params;
  int64_t rk_n_delay_np_est;
  double rk_bp_prior_sd;
  int64_t rk_max_terms;
  int64_t rk_src_gp_M;
  double rk_src_gp_L;
  int64_t rk_src_n_time;
  int64_t rk_src_n_centre;
  int64_t rk_src_bp_n;
  int64_t rk_dst_gp_M;
  double rk_dst_gp_L;
  int64_t rk_dst_n_time;
  int64_t rk_dst_n_centre;
  int64_t rk_dst_bp_n;
} epinow2_daily_carry_rotation_inputs;
typedef struct epinow2_daily_carry_rotation_outputs_rk_carried {
  double* data;
  int64_t capacity;
  int64_t length;
} epinow2_daily_carry_rotation_outputs_rk_carried;
typedef struct epinow2_daily_carry_rotation_outputs {
  epinow2_daily_carry_rotation_outputs_rk_carried rk_carried;
  double rk_log_new;
} epinow2_daily_carry_rotation_outputs;
#ifdef __cplusplus
extern "C" {
#endif
int epinow2_daily_carry_rotation(const epinow2_daily_carry_rotation_inputs* rk_inputs, epinow2_daily_carry_rotation_outputs* rk_outputs);
int epinow2_daily_carry_rotation_ws(rk_cpp_workspace* rk_workspace, const epinow2_daily_carry_rotation_inputs* rk_inputs, epinow2_daily_carry_rotation_outputs* rk_outputs);
rk_cpp_workspace* epinow2_daily_carry_rotation_workspace_new(void);
void epinow2_daily_carry_rotation_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif

#ifndef RK_CPP_C_HEADER_epinow2_daily_carry_recentre_INCLUDED
#define RK_CPP_C_HEADER_epinow2_daily_carry_recentre_INCLUDED
#include <stdint.h>
#include <stdbool.h>
#ifndef RK_CPP_WORKSPACE_TYPEDEF
#define RK_CPP_WORKSPACE_TYPEDEF
typedef struct rk_cpp_workspace rk_cpp_workspace;
#endif

#ifdef __cplusplus
extern "C" {
#endif
int epinow2_daily_carry_recentre(const double* rk_carried_data, int64_t rk_carried_size, const double* rk_src_R_data, int64_t rk_src_R_size, const double* rk_dst_R_data, int64_t rk_dst_R_size, int64_t rk_src_n_centre, int64_t rk_week_effect, int64_t rk_n_params, bool rk_gp_on, int64_t rk_gp_type, int64_t rk_dst_gp_M, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
int epinow2_daily_carry_recentre_ws(rk_cpp_workspace* rk_workspace, const double* rk_carried_data, int64_t rk_carried_size, const double* rk_src_R_data, int64_t rk_src_R_size, const double* rk_dst_R_data, int64_t rk_dst_R_size, int64_t rk_src_n_centre, int64_t rk_week_effect, int64_t rk_n_params, bool rk_gp_on, int64_t rk_gp_type, int64_t rk_dst_gp_M, double* rk_result_data, int64_t rk_result_capacity, int64_t* rk_result_length);
rk_cpp_workspace* epinow2_daily_carry_recentre_workspace_new(void);
void epinow2_daily_carry_recentre_workspace_free(rk_cpp_workspace* rk_workspace);
#ifdef __cplusplus
}
#endif
#endif
