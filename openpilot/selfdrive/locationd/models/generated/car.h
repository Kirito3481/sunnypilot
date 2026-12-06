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
void car_err_fun(double *nom_x, double *delta_x, double *out_7267744488782631149);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_565429257120422021);
void car_H_mod_fun(double *state, double *out_1722897862356718055);
void car_f_fun(double *state, double dt, double *out_70292915012987029);
void car_F_fun(double *state, double dt, double *out_6815708057942707811);
void car_h_25(double *state, double *unused, double *out_6839158080704534177);
void car_H_25(double *state, double *unused, double *out_4359454787372144249);
void car_h_24(double *state, double *unused, double *out_3230366370464141409);
void car_H_24(double *state, double *unused, double *out_2784148658474087290);
void car_h_30(double *state, double *unused, double *out_4466680237338551369);
void car_H_30(double *state, double *unused, double *out_8887151117499752447);
void car_h_26(double *state, double *unused, double *out_534993030322294276);
void car_H_26(double *state, double *unused, double *out_8100958106246200473);
void car_h_27(double *state, double *unused, double *out_416985636388917532);
void car_H_27(double *state, double *unused, double *out_6663557046315809230);
void car_h_29(double *state, double *unused, double *out_8913646317652657524);
void car_H_29(double *state, double *unused, double *out_8376919773185360263);
void car_h_28(double *state, double *unused, double *out_4584687631271928113);
void car_H_28(double *state, double *unused, double *out_4987425283454660779);
void car_h_31(double *state, double *unused, double *out_2344606352770909264);
void car_H_31(double *state, double *unused, double *out_8727166208479551949);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}