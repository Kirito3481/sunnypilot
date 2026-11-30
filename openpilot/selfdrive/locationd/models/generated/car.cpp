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
void err_fun(double *nom_x, double *delta_x, double *out_4550758809715261110) {
   out_4550758809715261110[0] = delta_x[0] + nom_x[0];
   out_4550758809715261110[1] = delta_x[1] + nom_x[1];
   out_4550758809715261110[2] = delta_x[2] + nom_x[2];
   out_4550758809715261110[3] = delta_x[3] + nom_x[3];
   out_4550758809715261110[4] = delta_x[4] + nom_x[4];
   out_4550758809715261110[5] = delta_x[5] + nom_x[5];
   out_4550758809715261110[6] = delta_x[6] + nom_x[6];
   out_4550758809715261110[7] = delta_x[7] + nom_x[7];
   out_4550758809715261110[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8385536286147811952) {
   out_8385536286147811952[0] = -nom_x[0] + true_x[0];
   out_8385536286147811952[1] = -nom_x[1] + true_x[1];
   out_8385536286147811952[2] = -nom_x[2] + true_x[2];
   out_8385536286147811952[3] = -nom_x[3] + true_x[3];
   out_8385536286147811952[4] = -nom_x[4] + true_x[4];
   out_8385536286147811952[5] = -nom_x[5] + true_x[5];
   out_8385536286147811952[6] = -nom_x[6] + true_x[6];
   out_8385536286147811952[7] = -nom_x[7] + true_x[7];
   out_8385536286147811952[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3981884364418441029) {
   out_3981884364418441029[0] = 1.0;
   out_3981884364418441029[1] = 0.0;
   out_3981884364418441029[2] = 0.0;
   out_3981884364418441029[3] = 0.0;
   out_3981884364418441029[4] = 0.0;
   out_3981884364418441029[5] = 0.0;
   out_3981884364418441029[6] = 0.0;
   out_3981884364418441029[7] = 0.0;
   out_3981884364418441029[8] = 0.0;
   out_3981884364418441029[9] = 0.0;
   out_3981884364418441029[10] = 1.0;
   out_3981884364418441029[11] = 0.0;
   out_3981884364418441029[12] = 0.0;
   out_3981884364418441029[13] = 0.0;
   out_3981884364418441029[14] = 0.0;
   out_3981884364418441029[15] = 0.0;
   out_3981884364418441029[16] = 0.0;
   out_3981884364418441029[17] = 0.0;
   out_3981884364418441029[18] = 0.0;
   out_3981884364418441029[19] = 0.0;
   out_3981884364418441029[20] = 1.0;
   out_3981884364418441029[21] = 0.0;
   out_3981884364418441029[22] = 0.0;
   out_3981884364418441029[23] = 0.0;
   out_3981884364418441029[24] = 0.0;
   out_3981884364418441029[25] = 0.0;
   out_3981884364418441029[26] = 0.0;
   out_3981884364418441029[27] = 0.0;
   out_3981884364418441029[28] = 0.0;
   out_3981884364418441029[29] = 0.0;
   out_3981884364418441029[30] = 1.0;
   out_3981884364418441029[31] = 0.0;
   out_3981884364418441029[32] = 0.0;
   out_3981884364418441029[33] = 0.0;
   out_3981884364418441029[34] = 0.0;
   out_3981884364418441029[35] = 0.0;
   out_3981884364418441029[36] = 0.0;
   out_3981884364418441029[37] = 0.0;
   out_3981884364418441029[38] = 0.0;
   out_3981884364418441029[39] = 0.0;
   out_3981884364418441029[40] = 1.0;
   out_3981884364418441029[41] = 0.0;
   out_3981884364418441029[42] = 0.0;
   out_3981884364418441029[43] = 0.0;
   out_3981884364418441029[44] = 0.0;
   out_3981884364418441029[45] = 0.0;
   out_3981884364418441029[46] = 0.0;
   out_3981884364418441029[47] = 0.0;
   out_3981884364418441029[48] = 0.0;
   out_3981884364418441029[49] = 0.0;
   out_3981884364418441029[50] = 1.0;
   out_3981884364418441029[51] = 0.0;
   out_3981884364418441029[52] = 0.0;
   out_3981884364418441029[53] = 0.0;
   out_3981884364418441029[54] = 0.0;
   out_3981884364418441029[55] = 0.0;
   out_3981884364418441029[56] = 0.0;
   out_3981884364418441029[57] = 0.0;
   out_3981884364418441029[58] = 0.0;
   out_3981884364418441029[59] = 0.0;
   out_3981884364418441029[60] = 1.0;
   out_3981884364418441029[61] = 0.0;
   out_3981884364418441029[62] = 0.0;
   out_3981884364418441029[63] = 0.0;
   out_3981884364418441029[64] = 0.0;
   out_3981884364418441029[65] = 0.0;
   out_3981884364418441029[66] = 0.0;
   out_3981884364418441029[67] = 0.0;
   out_3981884364418441029[68] = 0.0;
   out_3981884364418441029[69] = 0.0;
   out_3981884364418441029[70] = 1.0;
   out_3981884364418441029[71] = 0.0;
   out_3981884364418441029[72] = 0.0;
   out_3981884364418441029[73] = 0.0;
   out_3981884364418441029[74] = 0.0;
   out_3981884364418441029[75] = 0.0;
   out_3981884364418441029[76] = 0.0;
   out_3981884364418441029[77] = 0.0;
   out_3981884364418441029[78] = 0.0;
   out_3981884364418441029[79] = 0.0;
   out_3981884364418441029[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7307405419797900427) {
   out_7307405419797900427[0] = state[0];
   out_7307405419797900427[1] = state[1];
   out_7307405419797900427[2] = state[2];
   out_7307405419797900427[3] = state[3];
   out_7307405419797900427[4] = state[4];
   out_7307405419797900427[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7307405419797900427[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7307405419797900427[7] = state[7];
   out_7307405419797900427[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4617671863521581594) {
   out_4617671863521581594[0] = 1;
   out_4617671863521581594[1] = 0;
   out_4617671863521581594[2] = 0;
   out_4617671863521581594[3] = 0;
   out_4617671863521581594[4] = 0;
   out_4617671863521581594[5] = 0;
   out_4617671863521581594[6] = 0;
   out_4617671863521581594[7] = 0;
   out_4617671863521581594[8] = 0;
   out_4617671863521581594[9] = 0;
   out_4617671863521581594[10] = 1;
   out_4617671863521581594[11] = 0;
   out_4617671863521581594[12] = 0;
   out_4617671863521581594[13] = 0;
   out_4617671863521581594[14] = 0;
   out_4617671863521581594[15] = 0;
   out_4617671863521581594[16] = 0;
   out_4617671863521581594[17] = 0;
   out_4617671863521581594[18] = 0;
   out_4617671863521581594[19] = 0;
   out_4617671863521581594[20] = 1;
   out_4617671863521581594[21] = 0;
   out_4617671863521581594[22] = 0;
   out_4617671863521581594[23] = 0;
   out_4617671863521581594[24] = 0;
   out_4617671863521581594[25] = 0;
   out_4617671863521581594[26] = 0;
   out_4617671863521581594[27] = 0;
   out_4617671863521581594[28] = 0;
   out_4617671863521581594[29] = 0;
   out_4617671863521581594[30] = 1;
   out_4617671863521581594[31] = 0;
   out_4617671863521581594[32] = 0;
   out_4617671863521581594[33] = 0;
   out_4617671863521581594[34] = 0;
   out_4617671863521581594[35] = 0;
   out_4617671863521581594[36] = 0;
   out_4617671863521581594[37] = 0;
   out_4617671863521581594[38] = 0;
   out_4617671863521581594[39] = 0;
   out_4617671863521581594[40] = 1;
   out_4617671863521581594[41] = 0;
   out_4617671863521581594[42] = 0;
   out_4617671863521581594[43] = 0;
   out_4617671863521581594[44] = 0;
   out_4617671863521581594[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4617671863521581594[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4617671863521581594[47] = -dt*stiffness_front*state[0]/state[1];
   out_4617671863521581594[48] = -dt*stiffness_front*state[0]/state[1];
   out_4617671863521581594[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4617671863521581594[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4617671863521581594[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4617671863521581594[52] = dt*stiffness_front*state[0]/state[1];
   out_4617671863521581594[53] = -9.8100000000000005*dt;
   out_4617671863521581594[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4617671863521581594[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4617671863521581594[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4617671863521581594[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4617671863521581594[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4617671863521581594[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4617671863521581594[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4617671863521581594[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4617671863521581594[62] = 0;
   out_4617671863521581594[63] = 0;
   out_4617671863521581594[64] = 0;
   out_4617671863521581594[65] = 0;
   out_4617671863521581594[66] = 0;
   out_4617671863521581594[67] = 0;
   out_4617671863521581594[68] = 0;
   out_4617671863521581594[69] = 0;
   out_4617671863521581594[70] = 1;
   out_4617671863521581594[71] = 0;
   out_4617671863521581594[72] = 0;
   out_4617671863521581594[73] = 0;
   out_4617671863521581594[74] = 0;
   out_4617671863521581594[75] = 0;
   out_4617671863521581594[76] = 0;
   out_4617671863521581594[77] = 0;
   out_4617671863521581594[78] = 0;
   out_4617671863521581594[79] = 0;
   out_4617671863521581594[80] = 1;
}
void h_25(double *state, double *unused, double *out_285990379456489118) {
   out_285990379456489118[0] = state[6];
}
void H_25(double *state, double *unused, double *out_458903714428949352) {
   out_458903714428949352[0] = 0;
   out_458903714428949352[1] = 0;
   out_458903714428949352[2] = 0;
   out_458903714428949352[3] = 0;
   out_458903714428949352[4] = 0;
   out_458903714428949352[5] = 0;
   out_458903714428949352[6] = 1;
   out_458903714428949352[7] = 0;
   out_458903714428949352[8] = 0;
}
void h_24(double *state, double *unused, double *out_2861584157124547317) {
   out_2861584157124547317[0] = state[4];
   out_2861584157124547317[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3099021884373373784) {
   out_3099021884373373784[0] = 0;
   out_3099021884373373784[1] = 0;
   out_3099021884373373784[2] = 0;
   out_3099021884373373784[3] = 0;
   out_3099021884373373784[4] = 1;
   out_3099021884373373784[5] = 0;
   out_3099021884373373784[6] = 0;
   out_3099021884373373784[7] = 0;
   out_3099021884373373784[8] = 0;
   out_3099021884373373784[9] = 0;
   out_3099021884373373784[10] = 0;
   out_3099021884373373784[11] = 0;
   out_3099021884373373784[12] = 0;
   out_3099021884373373784[13] = 0;
   out_3099021884373373784[14] = 1;
   out_3099021884373373784[15] = 0;
   out_3099021884373373784[16] = 0;
   out_3099021884373373784[17] = 0;
}
void h_30(double *state, double *unused, double *out_3351459148797533232) {
   out_3351459148797533232[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4986600044556557550) {
   out_4986600044556557550[0] = 0;
   out_4986600044556557550[1] = 0;
   out_4986600044556557550[2] = 0;
   out_4986600044556557550[3] = 0;
   out_4986600044556557550[4] = 1;
   out_4986600044556557550[5] = 0;
   out_4986600044556557550[6] = 0;
   out_4986600044556557550[7] = 0;
   out_4986600044556557550[8] = 0;
}
void h_26(double *state, double *unused, double *out_1650214118863312413) {
   out_1650214118863312413[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4200407033303005576) {
   out_4200407033303005576[0] = 0;
   out_4200407033303005576[1] = 0;
   out_4200407033303005576[2] = 0;
   out_4200407033303005576[3] = 0;
   out_4200407033303005576[4] = 0;
   out_4200407033303005576[5] = 0;
   out_4200407033303005576[6] = 0;
   out_4200407033303005576[7] = 1;
   out_4200407033303005576[8] = 0;
}
void h_27(double *state, double *unused, double *out_3322776430900821803) {
   out_3322776430900821803[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2763005973372614333) {
   out_2763005973372614333[0] = 0;
   out_2763005973372614333[1] = 0;
   out_2763005973372614333[2] = 0;
   out_2763005973372614333[3] = 1;
   out_2763005973372614333[4] = 0;
   out_2763005973372614333[5] = 0;
   out_2763005973372614333[6] = 0;
   out_2763005973372614333[7] = 0;
   out_2763005973372614333[8] = 0;
}
void h_29(double *state, double *unused, double *out_8353132416458378877) {
   out_8353132416458378877[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4476368700242165366) {
   out_4476368700242165366[0] = 0;
   out_4476368700242165366[1] = 1;
   out_4476368700242165366[2] = 0;
   out_4476368700242165366[3] = 0;
   out_4476368700242165366[4] = 0;
   out_4476368700242165366[5] = 0;
   out_4476368700242165366[6] = 0;
   out_4476368700242165366[7] = 0;
   out_4476368700242165366[8] = 0;
}
void h_28(double *state, double *unused, double *out_4266286283802484238) {
   out_4266286283802484238[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2512738428676839115) {
   out_2512738428676839115[0] = 1;
   out_2512738428676839115[1] = 0;
   out_2512738428676839115[2] = 0;
   out_2512738428676839115[3] = 0;
   out_2512738428676839115[4] = 0;
   out_2512738428676839115[5] = 0;
   out_2512738428676839115[6] = 0;
   out_2512738428676839115[7] = 0;
   out_2512738428676839115[8] = 0;
}
void h_31(double *state, double *unused, double *out_8167263030210538303) {
   out_8167263030210538303[0] = state[8];
}
void H_31(double *state, double *unused, double *out_428257752551988924) {
   out_428257752551988924[0] = 0;
   out_428257752551988924[1] = 0;
   out_428257752551988924[2] = 0;
   out_428257752551988924[3] = 0;
   out_428257752551988924[4] = 0;
   out_428257752551988924[5] = 0;
   out_428257752551988924[6] = 0;
   out_428257752551988924[7] = 0;
   out_428257752551988924[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4550758809715261110) {
  err_fun(nom_x, delta_x, out_4550758809715261110);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8385536286147811952) {
  inv_err_fun(nom_x, true_x, out_8385536286147811952);
}
void car_H_mod_fun(double *state, double *out_3981884364418441029) {
  H_mod_fun(state, out_3981884364418441029);
}
void car_f_fun(double *state, double dt, double *out_7307405419797900427) {
  f_fun(state,  dt, out_7307405419797900427);
}
void car_F_fun(double *state, double dt, double *out_4617671863521581594) {
  F_fun(state,  dt, out_4617671863521581594);
}
void car_h_25(double *state, double *unused, double *out_285990379456489118) {
  h_25(state, unused, out_285990379456489118);
}
void car_H_25(double *state, double *unused, double *out_458903714428949352) {
  H_25(state, unused, out_458903714428949352);
}
void car_h_24(double *state, double *unused, double *out_2861584157124547317) {
  h_24(state, unused, out_2861584157124547317);
}
void car_H_24(double *state, double *unused, double *out_3099021884373373784) {
  H_24(state, unused, out_3099021884373373784);
}
void car_h_30(double *state, double *unused, double *out_3351459148797533232) {
  h_30(state, unused, out_3351459148797533232);
}
void car_H_30(double *state, double *unused, double *out_4986600044556557550) {
  H_30(state, unused, out_4986600044556557550);
}
void car_h_26(double *state, double *unused, double *out_1650214118863312413) {
  h_26(state, unused, out_1650214118863312413);
}
void car_H_26(double *state, double *unused, double *out_4200407033303005576) {
  H_26(state, unused, out_4200407033303005576);
}
void car_h_27(double *state, double *unused, double *out_3322776430900821803) {
  h_27(state, unused, out_3322776430900821803);
}
void car_H_27(double *state, double *unused, double *out_2763005973372614333) {
  H_27(state, unused, out_2763005973372614333);
}
void car_h_29(double *state, double *unused, double *out_8353132416458378877) {
  h_29(state, unused, out_8353132416458378877);
}
void car_H_29(double *state, double *unused, double *out_4476368700242165366) {
  H_29(state, unused, out_4476368700242165366);
}
void car_h_28(double *state, double *unused, double *out_4266286283802484238) {
  h_28(state, unused, out_4266286283802484238);
}
void car_H_28(double *state, double *unused, double *out_2512738428676839115) {
  H_28(state, unused, out_2512738428676839115);
}
void car_h_31(double *state, double *unused, double *out_8167263030210538303) {
  h_31(state, unused, out_8167263030210538303);
}
void car_H_31(double *state, double *unused, double *out_428257752551988924) {
  H_31(state, unused, out_428257752551988924);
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
