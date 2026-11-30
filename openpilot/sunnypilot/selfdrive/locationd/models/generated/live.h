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
void live_H(double *in_vec, double *out_8949006029657042565);
void live_err_fun(double *nom_x, double *delta_x, double *out_2176465986273479840);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_4262223562139314467);
void live_H_mod_fun(double *state, double *out_5150305914892266097);
void live_f_fun(double *state, double dt, double *out_8945912987665545662);
void live_F_fun(double *state, double dt, double *out_3780441520486550050);
void live_h_4(double *state, double *unused, double *out_4179262019841683525);
void live_H_4(double *state, double *unused, double *out_966271410503406857);
void live_h_9(double *state, double *unused, double *out_4007212462119182960);
void live_H_9(double *state, double *unused, double *out_6320947524761040613);
void live_h_10(double *state, double *unused, double *out_3647633331347914970);
void live_H_10(double *state, double *unused, double *out_4190757444653858125);
void live_h_12(double *state, double *unused, double *out_7076858230266637715);
void live_H_12(double *state, double *unused, double *out_4053184997528554938);
void live_h_35(double *state, double *unused, double *out_7574776033570514209);
void live_H_35(double *state, double *unused, double *out_6798748029853568647);
void live_h_32(double *state, double *unused, double *out_4721164944287609766);
void live_H_32(double *state, double *unused, double *out_2531555431809940988);
void live_h_13(double *state, double *unused, double *out_2963947997605660588);
void live_H_13(double *state, double *unused, double *out_7477033057457021727);
void live_h_14(double *state, double *unused, double *out_4007212462119182960);
void live_H_14(double *state, double *unused, double *out_6320947524761040613);
void live_h_33(double *state, double *unused, double *out_291920637352468021);
void live_H_33(double *state, double *unused, double *out_8497439039217125365);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}