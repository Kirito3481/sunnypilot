#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void live_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_9(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_12(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_35(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_32(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_update_33(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void live_H(double *in_vec, double *out_4647870872080930311);
void live_err_fun(double *nom_x, double *delta_x, double *out_1257436263955521452);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_6163532324758147195);
void live_H_mod_fun(double *state, double *out_5977229260185897253);
void live_f_fun(double *state, double dt, double *out_6259661708100391734);
void live_F_fun(double *state, double dt, double *out_4028770940306494331);
void live_h_4(double *state, double *unused, double *out_2514978635072076593);
void live_H_4(double *state, double *unused, double *out_3451964932423347096);
void live_h_9(double *state, double *unused, double *out_8380253986807627048);
void live_H_9(double *state, double *unused, double *out_3835254002841100374);
void live_h_10(double *state, double *unused, double *out_7056929453586331956);
void live_H_10(double *state, double *unused, double *out_4230699389835500964);
void live_h_12(double *state, double *unused, double *out_7000114344129017366);
void live_H_12(double *state, double *unused, double *out_8613520764243471524);
void live_h_35(double *state, double *unused, double *out_2103831685403134893);
void live_H_35(double *state, double *unused, double *out_6960726413584117105);
void live_h_32(double *state, double *unused, double *out_8291552205679232695);
void live_H_32(double *state, double *unused, double *out_7400281972028511411);
void live_h_13(double *state, double *unused, double *out_6389148139409600804);
void live_H_13(double *state, double *unused, double *out_5837215982640482432);
void live_h_14(double *state, double *unused, double *out_8380253986807627048);
void live_H_14(double *state, double *unused, double *out_3835254002841100374);
void live_h_33(double *state, double *unused, double *out_3948280085140030280);
void live_H_33(double *state, double *unused, double *out_8335460655486576907);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}