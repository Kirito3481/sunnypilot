#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7672366790043666503);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2185409732540784033);
void pose_H_mod_fun(double *state, double *out_179730613106585276);
void pose_f_fun(double *state, double dt, double *out_5882965317321286560);
void pose_F_fun(double *state, double dt, double *out_6562169282122226148);
void pose_h_4(double *state, double *unused, double *out_2837335754585135963);
void pose_H_4(double *state, double *unused, double *out_933891615161297883);
void pose_h_10(double *state, double *unused, double *out_3081275224844763543);
void pose_H_10(double *state, double *unused, double *out_7100979191860680953);
void pose_h_13(double *state, double *unused, double *out_2098452230746712340);
void pose_H_13(double *state, double *unused, double *out_4146165440493630684);
void pose_h_14(double *state, double *unused, double *out_6004640495045570123);
void pose_H_14(double *state, double *unused, double *out_4897132471500782412);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}