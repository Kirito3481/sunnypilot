#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8127511256674602047);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5107095548351917329);
void pose_H_mod_fun(double *state, double *out_3175867043675275376);
void pose_f_fun(double *state, double dt, double *out_7692815298168450448);
void pose_F_fun(double *state, double dt, double *out_457781973646892814);
void pose_h_4(double *state, double *unused, double *out_7719679765083807198);
void pose_H_4(double *state, double *unused, double *out_4300002347868694251);
void pose_h_10(double *state, double *unused, double *out_7754178543086830102);
void pose_H_10(double *state, double *unused, double *out_1957315753052684984);
void pose_h_13(double *state, double *unused, double *out_4572827431333514165);
void pose_H_13(double *state, double *unused, double *out_7512276173201027052);
void pose_h_14(double *state, double *unused, double *out_4650040141792924753);
void pose_H_14(double *state, double *unused, double *out_3864885821223810652);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}