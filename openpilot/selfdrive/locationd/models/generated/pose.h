#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2333194333489735900);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1966546608015729088);
void pose_H_mod_fun(double *state, double *out_481286958330135393);
void pose_f_fun(double *state, double dt, double *out_3003132991742316098);
void pose_F_fun(double *state, double dt, double *out_6607022667500897911);
void pose_h_4(double *state, double *unused, double *out_5424717799767273782);
void pose_H_4(double *state, double *unused, double *out_4671231426708945342);
void pose_h_10(double *state, double *unused, double *out_7164773888713937898);
void pose_H_10(double *state, double *unused, double *out_2318938759121462024);
void pose_h_13(double *state, double *unused, double *out_5531814400098444487);
void pose_H_13(double *state, double *unused, double *out_7883505252041278143);
void pose_h_14(double *state, double *unused, double *out_478788251266444541);
void pose_H_14(double *state, double *unused, double *out_8634472283048429871);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}