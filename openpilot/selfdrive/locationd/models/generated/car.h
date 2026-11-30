#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_9196696499657403002);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1175182036593736048);
void car_H_mod_fun(double *state, double *out_3707802124006361575);
void car_f_fun(double *state, double dt, double *out_8116097283006701832);
void car_F_fun(double *state, double dt, double *out_7293370712623825510);
void car_h_25(double *state, double *unused, double *out_3607156595565766487);
void car_H_25(double *state, double *unused, double *out_7187578218868036504);
void car_h_24(double *state, double *unused, double *out_4167717431172205116);
void car_H_24(double *state, double *unused, double *out_5058133174990353686);
void car_h_30(double *state, double *unused, double *out_6342926796880045137);
void car_H_30(double *state, double *unused, double *out_7316917166011276574);
void car_h_26(double *state, double *unused, double *out_1198036733764397600);
void car_H_26(double *state, double *unused, double *out_7517662535967458888);
void car_h_27(double *state, double *unused, double *out_2625072502230468375);
void car_H_27(double *state, double *unused, double *out_8955063595897850131);
void car_h_29(double *state, double *unused, double *out_56114720533804009);
void car_H_29(double *state, double *unused, double *out_6806685821696884390);
void car_h_28(double *state, double *unused, double *out_2021756617553990858);
void car_H_28(double *state, double *unused, double *out_6557659234943136652);
void car_h_31(double *state, double *unused, double *out_6958314827389735944);
void car_H_31(double *state, double *unused, double *out_7156932256991076076);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}