#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_9196696499657403002) {
   out_9196696499657403002[0] = delta_x[0] + nom_x[0];
   out_9196696499657403002[1] = delta_x[1] + nom_x[1];
   out_9196696499657403002[2] = delta_x[2] + nom_x[2];
   out_9196696499657403002[3] = delta_x[3] + nom_x[3];
   out_9196696499657403002[4] = delta_x[4] + nom_x[4];
   out_9196696499657403002[5] = delta_x[5] + nom_x[5];
   out_9196696499657403002[6] = delta_x[6] + nom_x[6];
   out_9196696499657403002[7] = delta_x[7] + nom_x[7];
   out_9196696499657403002[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1175182036593736048) {
   out_1175182036593736048[0] = -nom_x[0] + true_x[0];
   out_1175182036593736048[1] = -nom_x[1] + true_x[1];
   out_1175182036593736048[2] = -nom_x[2] + true_x[2];
   out_1175182036593736048[3] = -nom_x[3] + true_x[3];
   out_1175182036593736048[4] = -nom_x[4] + true_x[4];
   out_1175182036593736048[5] = -nom_x[5] + true_x[5];
   out_1175182036593736048[6] = -nom_x[6] + true_x[6];
   out_1175182036593736048[7] = -nom_x[7] + true_x[7];
   out_1175182036593736048[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3707802124006361575) {
   out_3707802124006361575[0] = 1.0;
   out_3707802124006361575[1] = 0.0;
   out_3707802124006361575[2] = 0.0;
   out_3707802124006361575[3] = 0.0;
   out_3707802124006361575[4] = 0.0;
   out_3707802124006361575[5] = 0.0;
   out_3707802124006361575[6] = 0.0;
   out_3707802124006361575[7] = 0.0;
   out_3707802124006361575[8] = 0.0;
   out_3707802124006361575[9] = 0.0;
   out_3707802124006361575[10] = 1.0;
   out_3707802124006361575[11] = 0.0;
   out_3707802124006361575[12] = 0.0;
   out_3707802124006361575[13] = 0.0;
   out_3707802124006361575[14] = 0.0;
   out_3707802124006361575[15] = 0.0;
   out_3707802124006361575[16] = 0.0;
   out_3707802124006361575[17] = 0.0;
   out_3707802124006361575[18] = 0.0;
   out_3707802124006361575[19] = 0.0;
   out_3707802124006361575[20] = 1.0;
   out_3707802124006361575[21] = 0.0;
   out_3707802124006361575[22] = 0.0;
   out_3707802124006361575[23] = 0.0;
   out_3707802124006361575[24] = 0.0;
   out_3707802124006361575[25] = 0.0;
   out_3707802124006361575[26] = 0.0;
   out_3707802124006361575[27] = 0.0;
   out_3707802124006361575[28] = 0.0;
   out_3707802124006361575[29] = 0.0;
   out_3707802124006361575[30] = 1.0;
   out_3707802124006361575[31] = 0.0;
   out_3707802124006361575[32] = 0.0;
   out_3707802124006361575[33] = 0.0;
   out_3707802124006361575[34] = 0.0;
   out_3707802124006361575[35] = 0.0;
   out_3707802124006361575[36] = 0.0;
   out_3707802124006361575[37] = 0.0;
   out_3707802124006361575[38] = 0.0;
   out_3707802124006361575[39] = 0.0;
   out_3707802124006361575[40] = 1.0;
   out_3707802124006361575[41] = 0.0;
   out_3707802124006361575[42] = 0.0;
   out_3707802124006361575[43] = 0.0;
   out_3707802124006361575[44] = 0.0;
   out_3707802124006361575[45] = 0.0;
   out_3707802124006361575[46] = 0.0;
   out_3707802124006361575[47] = 0.0;
   out_3707802124006361575[48] = 0.0;
   out_3707802124006361575[49] = 0.0;
   out_3707802124006361575[50] = 1.0;
   out_3707802124006361575[51] = 0.0;
   out_3707802124006361575[52] = 0.0;
   out_3707802124006361575[53] = 0.0;
   out_3707802124006361575[54] = 0.0;
   out_3707802124006361575[55] = 0.0;
   out_3707802124006361575[56] = 0.0;
   out_3707802124006361575[57] = 0.0;
   out_3707802124006361575[58] = 0.0;
   out_3707802124006361575[59] = 0.0;
   out_3707802124006361575[60] = 1.0;
   out_3707802124006361575[61] = 0.0;
   out_3707802124006361575[62] = 0.0;
   out_3707802124006361575[63] = 0.0;
   out_3707802124006361575[64] = 0.0;
   out_3707802124006361575[65] = 0.0;
   out_3707802124006361575[66] = 0.0;
   out_3707802124006361575[67] = 0.0;
   out_3707802124006361575[68] = 0.0;
   out_3707802124006361575[69] = 0.0;
   out_3707802124006361575[70] = 1.0;
   out_3707802124006361575[71] = 0.0;
   out_3707802124006361575[72] = 0.0;
   out_3707802124006361575[73] = 0.0;
   out_3707802124006361575[74] = 0.0;
   out_3707802124006361575[75] = 0.0;
   out_3707802124006361575[76] = 0.0;
   out_3707802124006361575[77] = 0.0;
   out_3707802124006361575[78] = 0.0;
   out_3707802124006361575[79] = 0.0;
   out_3707802124006361575[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8116097283006701832) {
   out_8116097283006701832[0] = state[0];
   out_8116097283006701832[1] = state[1];
   out_8116097283006701832[2] = state[2];
   out_8116097283006701832[3] = state[3];
   out_8116097283006701832[4] = state[4];
   out_8116097283006701832[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8116097283006701832[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8116097283006701832[7] = state[7];
   out_8116097283006701832[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7293370712623825510) {
   out_7293370712623825510[0] = 1;
   out_7293370712623825510[1] = 0;
   out_7293370712623825510[2] = 0;
   out_7293370712623825510[3] = 0;
   out_7293370712623825510[4] = 0;
   out_7293370712623825510[5] = 0;
   out_7293370712623825510[6] = 0;
   out_7293370712623825510[7] = 0;
   out_7293370712623825510[8] = 0;
   out_7293370712623825510[9] = 0;
   out_7293370712623825510[10] = 1;
   out_7293370712623825510[11] = 0;
   out_7293370712623825510[12] = 0;
   out_7293370712623825510[13] = 0;
   out_7293370712623825510[14] = 0;
   out_7293370712623825510[15] = 0;
   out_7293370712623825510[16] = 0;
   out_7293370712623825510[17] = 0;
   out_7293370712623825510[18] = 0;
   out_7293370712623825510[19] = 0;
   out_7293370712623825510[20] = 1;
   out_7293370712623825510[21] = 0;
   out_7293370712623825510[22] = 0;
   out_7293370712623825510[23] = 0;
   out_7293370712623825510[24] = 0;
   out_7293370712623825510[25] = 0;
   out_7293370712623825510[26] = 0;
   out_7293370712623825510[27] = 0;
   out_7293370712623825510[28] = 0;
   out_7293370712623825510[29] = 0;
   out_7293370712623825510[30] = 1;
   out_7293370712623825510[31] = 0;
   out_7293370712623825510[32] = 0;
   out_7293370712623825510[33] = 0;
   out_7293370712623825510[34] = 0;
   out_7293370712623825510[35] = 0;
   out_7293370712623825510[36] = 0;
   out_7293370712623825510[37] = 0;
   out_7293370712623825510[38] = 0;
   out_7293370712623825510[39] = 0;
   out_7293370712623825510[40] = 1;
   out_7293370712623825510[41] = 0;
   out_7293370712623825510[42] = 0;
   out_7293370712623825510[43] = 0;
   out_7293370712623825510[44] = 0;
   out_7293370712623825510[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7293370712623825510[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7293370712623825510[47] = -dt*stiffness_front*state[0]/state[1];
   out_7293370712623825510[48] = -dt*stiffness_front*state[0]/state[1];
   out_7293370712623825510[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7293370712623825510[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7293370712623825510[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7293370712623825510[52] = dt*stiffness_front*state[0]/state[1];
   out_7293370712623825510[53] = -9.8100000000000005*dt;
   out_7293370712623825510[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7293370712623825510[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7293370712623825510[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7293370712623825510[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7293370712623825510[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7293370712623825510[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7293370712623825510[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7293370712623825510[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7293370712623825510[62] = 0;
   out_7293370712623825510[63] = 0;
   out_7293370712623825510[64] = 0;
   out_7293370712623825510[65] = 0;
   out_7293370712623825510[66] = 0;
   out_7293370712623825510[67] = 0;
   out_7293370712623825510[68] = 0;
   out_7293370712623825510[69] = 0;
   out_7293370712623825510[70] = 1;
   out_7293370712623825510[71] = 0;
   out_7293370712623825510[72] = 0;
   out_7293370712623825510[73] = 0;
   out_7293370712623825510[74] = 0;
   out_7293370712623825510[75] = 0;
   out_7293370712623825510[76] = 0;
   out_7293370712623825510[77] = 0;
   out_7293370712623825510[78] = 0;
   out_7293370712623825510[79] = 0;
   out_7293370712623825510[80] = 1;
}
void h_25(double *state, double *unused, double *out_3607156595565766487) {
   out_3607156595565766487[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7187578218868036504) {
   out_7187578218868036504[0] = 0;
   out_7187578218868036504[1] = 0;
   out_7187578218868036504[2] = 0;
   out_7187578218868036504[3] = 0;
   out_7187578218868036504[4] = 0;
   out_7187578218868036504[5] = 0;
   out_7187578218868036504[6] = 1;
   out_7187578218868036504[7] = 0;
   out_7187578218868036504[8] = 0;
}
void h_24(double *state, double *unused, double *out_4167717431172205116) {
   out_4167717431172205116[0] = state[4];
   out_4167717431172205116[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5058133174990353686) {
   out_5058133174990353686[0] = 0;
   out_5058133174990353686[1] = 0;
   out_5058133174990353686[2] = 0;
   out_5058133174990353686[3] = 0;
   out_5058133174990353686[4] = 1;
   out_5058133174990353686[5] = 0;
   out_5058133174990353686[6] = 0;
   out_5058133174990353686[7] = 0;
   out_5058133174990353686[8] = 0;
   out_5058133174990353686[9] = 0;
   out_5058133174990353686[10] = 0;
   out_5058133174990353686[11] = 0;
   out_5058133174990353686[12] = 0;
   out_5058133174990353686[13] = 0;
   out_5058133174990353686[14] = 1;
   out_5058133174990353686[15] = 0;
   out_5058133174990353686[16] = 0;
   out_5058133174990353686[17] = 0;
}
void h_30(double *state, double *unused, double *out_6342926796880045137) {
   out_6342926796880045137[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7316917166011276574) {
   out_7316917166011276574[0] = 0;
   out_7316917166011276574[1] = 0;
   out_7316917166011276574[2] = 0;
   out_7316917166011276574[3] = 0;
   out_7316917166011276574[4] = 1;
   out_7316917166011276574[5] = 0;
   out_7316917166011276574[6] = 0;
   out_7316917166011276574[7] = 0;
   out_7316917166011276574[8] = 0;
}
void h_26(double *state, double *unused, double *out_1198036733764397600) {
   out_1198036733764397600[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7517662535967458888) {
   out_7517662535967458888[0] = 0;
   out_7517662535967458888[1] = 0;
   out_7517662535967458888[2] = 0;
   out_7517662535967458888[3] = 0;
   out_7517662535967458888[4] = 0;
   out_7517662535967458888[5] = 0;
   out_7517662535967458888[6] = 0;
   out_7517662535967458888[7] = 1;
   out_7517662535967458888[8] = 0;
}
void h_27(double *state, double *unused, double *out_2625072502230468375) {
   out_2625072502230468375[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8955063595897850131) {
   out_8955063595897850131[0] = 0;
   out_8955063595897850131[1] = 0;
   out_8955063595897850131[2] = 0;
   out_8955063595897850131[3] = 1;
   out_8955063595897850131[4] = 0;
   out_8955063595897850131[5] = 0;
   out_8955063595897850131[6] = 0;
   out_8955063595897850131[7] = 0;
   out_8955063595897850131[8] = 0;
}
void h_29(double *state, double *unused, double *out_56114720533804009) {
   out_56114720533804009[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6806685821696884390) {
   out_6806685821696884390[0] = 0;
   out_6806685821696884390[1] = 1;
   out_6806685821696884390[2] = 0;
   out_6806685821696884390[3] = 0;
   out_6806685821696884390[4] = 0;
   out_6806685821696884390[5] = 0;
   out_6806685821696884390[6] = 0;
   out_6806685821696884390[7] = 0;
   out_6806685821696884390[8] = 0;
}
void h_28(double *state, double *unused, double *out_2021756617553990858) {
   out_2021756617553990858[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6557659234943136652) {
   out_6557659234943136652[0] = 1;
   out_6557659234943136652[1] = 0;
   out_6557659234943136652[2] = 0;
   out_6557659234943136652[3] = 0;
   out_6557659234943136652[4] = 0;
   out_6557659234943136652[5] = 0;
   out_6557659234943136652[6] = 0;
   out_6557659234943136652[7] = 0;
   out_6557659234943136652[8] = 0;
}
void h_31(double *state, double *unused, double *out_6958314827389735944) {
   out_6958314827389735944[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7156932256991076076) {
   out_7156932256991076076[0] = 0;
   out_7156932256991076076[1] = 0;
   out_7156932256991076076[2] = 0;
   out_7156932256991076076[3] = 0;
   out_7156932256991076076[4] = 0;
   out_7156932256991076076[5] = 0;
   out_7156932256991076076[6] = 0;
   out_7156932256991076076[7] = 0;
   out_7156932256991076076[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_9196696499657403002) {
  err_fun(nom_x, delta_x, out_9196696499657403002);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1175182036593736048) {
  inv_err_fun(nom_x, true_x, out_1175182036593736048);
}
void car_H_mod_fun(double *state, double *out_3707802124006361575) {
  H_mod_fun(state, out_3707802124006361575);
}
void car_f_fun(double *state, double dt, double *out_8116097283006701832) {
  f_fun(state,  dt, out_8116097283006701832);
}
void car_F_fun(double *state, double dt, double *out_7293370712623825510) {
  F_fun(state,  dt, out_7293370712623825510);
}
void car_h_25(double *state, double *unused, double *out_3607156595565766487) {
  h_25(state, unused, out_3607156595565766487);
}
void car_H_25(double *state, double *unused, double *out_7187578218868036504) {
  H_25(state, unused, out_7187578218868036504);
}
void car_h_24(double *state, double *unused, double *out_4167717431172205116) {
  h_24(state, unused, out_4167717431172205116);
}
void car_H_24(double *state, double *unused, double *out_5058133174990353686) {
  H_24(state, unused, out_5058133174990353686);
}
void car_h_30(double *state, double *unused, double *out_6342926796880045137) {
  h_30(state, unused, out_6342926796880045137);
}
void car_H_30(double *state, double *unused, double *out_7316917166011276574) {
  H_30(state, unused, out_7316917166011276574);
}
void car_h_26(double *state, double *unused, double *out_1198036733764397600) {
  h_26(state, unused, out_1198036733764397600);
}
void car_H_26(double *state, double *unused, double *out_7517662535967458888) {
  H_26(state, unused, out_7517662535967458888);
}
void car_h_27(double *state, double *unused, double *out_2625072502230468375) {
  h_27(state, unused, out_2625072502230468375);
}
void car_H_27(double *state, double *unused, double *out_8955063595897850131) {
  H_27(state, unused, out_8955063595897850131);
}
void car_h_29(double *state, double *unused, double *out_56114720533804009) {
  h_29(state, unused, out_56114720533804009);
}
void car_H_29(double *state, double *unused, double *out_6806685821696884390) {
  H_29(state, unused, out_6806685821696884390);
}
void car_h_28(double *state, double *unused, double *out_2021756617553990858) {
  h_28(state, unused, out_2021756617553990858);
}
void car_H_28(double *state, double *unused, double *out_6557659234943136652) {
  H_28(state, unused, out_6557659234943136652);
}
void car_h_31(double *state, double *unused, double *out_6958314827389735944) {
  h_31(state, unused, out_6958314827389735944);
}
void car_H_31(double *state, double *unused, double *out_7156932256991076076) {
  H_31(state, unused, out_7156932256991076076);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
