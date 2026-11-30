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
void live_H(double *in_vec, double *out_1907226761383421535);
void live_err_fun(double *nom_x, double *delta_x, double *out_2856076784407508421);
void live_inv_err_fun(double *nom_x, double *true_x, double *out_8307821014323096914);
void live_H_mod_fun(double *state, double *out_6611182650357265141);
void live_f_fun(double *state, double dt, double *out_4739788825823590528);
void live_F_fun(double *state, double dt, double *out_2740625125830690121);
void live_h_4(double *state, double *unused, double *out_2147801215138761646);
void live_H_4(double *state, double *unused, double *out_8536377866375017259);
void live_h_9(double *state, double *unused, double *out_3150272301149962051);
void live_H_9(double *state, double *unused, double *out_8295188219745426614);
void live_h_10(double *state, double *unused, double *out_7848779232944274457);
void live_H_10(double *state, double *unused, double *out_6578764748463592874);
void live_h_12(double *state, double *unused, double *out_370959648157035634);
void live_H_12(double *state, double *unused, double *out_3516921458343055464);
void live_h_35(double *state, double *unused, double *out_675607078627870253);
void live_H_35(double *state, double *unused, double *out_5169715809002409883);
void live_h_32(double *state, double *unused, double *out_3308460577865864478);
void live_H_32(double *state, double *unused, double *out_5038551024061669414);
void live_h_13(double *state, double *unused, double *out_5476014758946504210);
void live_H_13(double *state, double *unused, double *out_4292529304984292309);
void live_h_14(double *state, double *unused, double *out_3150272301149962051);
void live_H_14(double *state, double *unused, double *out_8295188219745426614);
void live_h_33(double *state, double *unused, double *out_6985964127997858202);
void live_H_33(double *state, double *unused, double *out_2019158804363552279);
void live_predict(double *in_x, double *in_P, double *in_Q, double dt);
}