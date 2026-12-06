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
void err_fun(double *nom_x, double *delta_x, double *out_7267744488782631149) {
   out_7267744488782631149[0] = delta_x[0] + nom_x[0];
   out_7267744488782631149[1] = delta_x[1] + nom_x[1];
   out_7267744488782631149[2] = delta_x[2] + nom_x[2];
   out_7267744488782631149[3] = delta_x[3] + nom_x[3];
   out_7267744488782631149[4] = delta_x[4] + nom_x[4];
   out_7267744488782631149[5] = delta_x[5] + nom_x[5];
   out_7267744488782631149[6] = delta_x[6] + nom_x[6];
   out_7267744488782631149[7] = delta_x[7] + nom_x[7];
   out_7267744488782631149[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_565429257120422021) {
   out_565429257120422021[0] = -nom_x[0] + true_x[0];
   out_565429257120422021[1] = -nom_x[1] + true_x[1];
   out_565429257120422021[2] = -nom_x[2] + true_x[2];
   out_565429257120422021[3] = -nom_x[3] + true_x[3];
   out_565429257120422021[4] = -nom_x[4] + true_x[4];
   out_565429257120422021[5] = -nom_x[5] + true_x[5];
   out_565429257120422021[6] = -nom_x[6] + true_x[6];
   out_565429257120422021[7] = -nom_x[7] + true_x[7];
   out_565429257120422021[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1722897862356718055) {
   out_1722897862356718055[0] = 1.0;
   out_1722897862356718055[1] = 0.0;
   out_1722897862356718055[2] = 0.0;
   out_1722897862356718055[3] = 0.0;
   out_1722897862356718055[4] = 0.0;
   out_1722897862356718055[5] = 0.0;
   out_1722897862356718055[6] = 0.0;
   out_1722897862356718055[7] = 0.0;
   out_1722897862356718055[8] = 0.0;
   out_1722897862356718055[9] = 0.0;
   out_1722897862356718055[10] = 1.0;
   out_1722897862356718055[11] = 0.0;
   out_1722897862356718055[12] = 0.0;
   out_1722897862356718055[13] = 0.0;
   out_1722897862356718055[14] = 0.0;
   out_1722897862356718055[15] = 0.0;
   out_1722897862356718055[16] = 0.0;
   out_1722897862356718055[17] = 0.0;
   out_1722897862356718055[18] = 0.0;
   out_1722897862356718055[19] = 0.0;
   out_1722897862356718055[20] = 1.0;
   out_1722897862356718055[21] = 0.0;
   out_1722897862356718055[22] = 0.0;
   out_1722897862356718055[23] = 0.0;
   out_1722897862356718055[24] = 0.0;
   out_1722897862356718055[25] = 0.0;
   out_1722897862356718055[26] = 0.0;
   out_1722897862356718055[27] = 0.0;
   out_1722897862356718055[28] = 0.0;
   out_1722897862356718055[29] = 0.0;
   out_1722897862356718055[30] = 1.0;
   out_1722897862356718055[31] = 0.0;
   out_1722897862356718055[32] = 0.0;
   out_1722897862356718055[33] = 0.0;
   out_1722897862356718055[34] = 0.0;
   out_1722897862356718055[35] = 0.0;
   out_1722897862356718055[36] = 0.0;
   out_1722897862356718055[37] = 0.0;
   out_1722897862356718055[38] = 0.0;
   out_1722897862356718055[39] = 0.0;
   out_1722897862356718055[40] = 1.0;
   out_1722897862356718055[41] = 0.0;
   out_1722897862356718055[42] = 0.0;
   out_1722897862356718055[43] = 0.0;
   out_1722897862356718055[44] = 0.0;
   out_1722897862356718055[45] = 0.0;
   out_1722897862356718055[46] = 0.0;
   out_1722897862356718055[47] = 0.0;
   out_1722897862356718055[48] = 0.0;
   out_1722897862356718055[49] = 0.0;
   out_1722897862356718055[50] = 1.0;
   out_1722897862356718055[51] = 0.0;
   out_1722897862356718055[52] = 0.0;
   out_1722897862356718055[53] = 0.0;
   out_1722897862356718055[54] = 0.0;
   out_1722897862356718055[55] = 0.0;
   out_1722897862356718055[56] = 0.0;
   out_1722897862356718055[57] = 0.0;
   out_1722897862356718055[58] = 0.0;
   out_1722897862356718055[59] = 0.0;
   out_1722897862356718055[60] = 1.0;
   out_1722897862356718055[61] = 0.0;
   out_1722897862356718055[62] = 0.0;
   out_1722897862356718055[63] = 0.0;
   out_1722897862356718055[64] = 0.0;
   out_1722897862356718055[65] = 0.0;
   out_1722897862356718055[66] = 0.0;
   out_1722897862356718055[67] = 0.0;
   out_1722897862356718055[68] = 0.0;
   out_1722897862356718055[69] = 0.0;
   out_1722897862356718055[70] = 1.0;
   out_1722897862356718055[71] = 0.0;
   out_1722897862356718055[72] = 0.0;
   out_1722897862356718055[73] = 0.0;
   out_1722897862356718055[74] = 0.0;
   out_1722897862356718055[75] = 0.0;
   out_1722897862356718055[76] = 0.0;
   out_1722897862356718055[77] = 0.0;
   out_1722897862356718055[78] = 0.0;
   out_1722897862356718055[79] = 0.0;
   out_1722897862356718055[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_70292915012987029) {
   out_70292915012987029[0] = state[0];
   out_70292915012987029[1] = state[1];
   out_70292915012987029[2] = state[2];
   out_70292915012987029[3] = state[3];
   out_70292915012987029[4] = state[4];
   out_70292915012987029[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_70292915012987029[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_70292915012987029[7] = state[7];
   out_70292915012987029[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6815708057942707811) {
   out_6815708057942707811[0] = 1;
   out_6815708057942707811[1] = 0;
   out_6815708057942707811[2] = 0;
   out_6815708057942707811[3] = 0;
   out_6815708057942707811[4] = 0;
   out_6815708057942707811[5] = 0;
   out_6815708057942707811[6] = 0;
   out_6815708057942707811[7] = 0;
   out_6815708057942707811[8] = 0;
   out_6815708057942707811[9] = 0;
   out_6815708057942707811[10] = 1;
   out_6815708057942707811[11] = 0;
   out_6815708057942707811[12] = 0;
   out_6815708057942707811[13] = 0;
   out_6815708057942707811[14] = 0;
   out_6815708057942707811[15] = 0;
   out_6815708057942707811[16] = 0;
   out_6815708057942707811[17] = 0;
   out_6815708057942707811[18] = 0;
   out_6815708057942707811[19] = 0;
   out_6815708057942707811[20] = 1;
   out_6815708057942707811[21] = 0;
   out_6815708057942707811[22] = 0;
   out_6815708057942707811[23] = 0;
   out_6815708057942707811[24] = 0;
   out_6815708057942707811[25] = 0;
   out_6815708057942707811[26] = 0;
   out_6815708057942707811[27] = 0;
   out_6815708057942707811[28] = 0;
   out_6815708057942707811[29] = 0;
   out_6815708057942707811[30] = 1;
   out_6815708057942707811[31] = 0;
   out_6815708057942707811[32] = 0;
   out_6815708057942707811[33] = 0;
   out_6815708057942707811[34] = 0;
   out_6815708057942707811[35] = 0;
   out_6815708057942707811[36] = 0;
   out_6815708057942707811[37] = 0;
   out_6815708057942707811[38] = 0;
   out_6815708057942707811[39] = 0;
   out_6815708057942707811[40] = 1;
   out_6815708057942707811[41] = 0;
   out_6815708057942707811[42] = 0;
   out_6815708057942707811[43] = 0;
   out_6815708057942707811[44] = 0;
   out_6815708057942707811[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6815708057942707811[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6815708057942707811[47] = -dt*stiffness_front*state[0]/state[1];
   out_6815708057942707811[48] = -dt*stiffness_front*state[0]/state[1];
   out_6815708057942707811[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6815708057942707811[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6815708057942707811[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6815708057942707811[52] = dt*stiffness_front*state[0]/state[1];
   out_6815708057942707811[53] = -9.8100000000000005*dt;
   out_6815708057942707811[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6815708057942707811[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6815708057942707811[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6815708057942707811[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6815708057942707811[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6815708057942707811[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6815708057942707811[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6815708057942707811[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6815708057942707811[62] = 0;
   out_6815708057942707811[63] = 0;
   out_6815708057942707811[64] = 0;
   out_6815708057942707811[65] = 0;
   out_6815708057942707811[66] = 0;
   out_6815708057942707811[67] = 0;
   out_6815708057942707811[68] = 0;
   out_6815708057942707811[69] = 0;
   out_6815708057942707811[70] = 1;
   out_6815708057942707811[71] = 0;
   out_6815708057942707811[72] = 0;
   out_6815708057942707811[73] = 0;
   out_6815708057942707811[74] = 0;
   out_6815708057942707811[75] = 0;
   out_6815708057942707811[76] = 0;
   out_6815708057942707811[77] = 0;
   out_6815708057942707811[78] = 0;
   out_6815708057942707811[79] = 0;
   out_6815708057942707811[80] = 1;
}
void h_25(double *state, double *unused, double *out_6839158080704534177) {
   out_6839158080704534177[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4359454787372144249) {
   out_4359454787372144249[0] = 0;
   out_4359454787372144249[1] = 0;
   out_4359454787372144249[2] = 0;
   out_4359454787372144249[3] = 0;
   out_4359454787372144249[4] = 0;
   out_4359454787372144249[5] = 0;
   out_4359454787372144249[6] = 1;
   out_4359454787372144249[7] = 0;
   out_4359454787372144249[8] = 0;
}
void h_24(double *state, double *unused, double *out_3230366370464141409) {
   out_3230366370464141409[0] = state[4];
   out_3230366370464141409[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2784148658474087290) {
   out_2784148658474087290[0] = 0;
   out_2784148658474087290[1] = 0;
   out_2784148658474087290[2] = 0;
   out_2784148658474087290[3] = 0;
   out_2784148658474087290[4] = 1;
   out_2784148658474087290[5] = 0;
   out_2784148658474087290[6] = 0;
   out_2784148658474087290[7] = 0;
   out_2784148658474087290[8] = 0;
   out_2784148658474087290[9] = 0;
   out_2784148658474087290[10] = 0;
   out_2784148658474087290[11] = 0;
   out_2784148658474087290[12] = 0;
   out_2784148658474087290[13] = 0;
   out_2784148658474087290[14] = 1;
   out_2784148658474087290[15] = 0;
   out_2784148658474087290[16] = 0;
   out_2784148658474087290[17] = 0;
}
void h_30(double *state, double *unused, double *out_4466680237338551369) {
   out_4466680237338551369[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8887151117499752447) {
   out_8887151117499752447[0] = 0;
   out_8887151117499752447[1] = 0;
   out_8887151117499752447[2] = 0;
   out_8887151117499752447[3] = 0;
   out_8887151117499752447[4] = 1;
   out_8887151117499752447[5] = 0;
   out_8887151117499752447[6] = 0;
   out_8887151117499752447[7] = 0;
   out_8887151117499752447[8] = 0;
}
void h_26(double *state, double *unused, double *out_534993030322294276) {
   out_534993030322294276[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8100958106246200473) {
   out_8100958106246200473[0] = 0;
   out_8100958106246200473[1] = 0;
   out_8100958106246200473[2] = 0;
   out_8100958106246200473[3] = 0;
   out_8100958106246200473[4] = 0;
   out_8100958106246200473[5] = 0;
   out_8100958106246200473[6] = 0;
   out_8100958106246200473[7] = 1;
   out_8100958106246200473[8] = 0;
}
void h_27(double *state, double *unused, double *out_416985636388917532) {
   out_416985636388917532[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6663557046315809230) {
   out_6663557046315809230[0] = 0;
   out_6663557046315809230[1] = 0;
   out_6663557046315809230[2] = 0;
   out_6663557046315809230[3] = 1;
   out_6663557046315809230[4] = 0;
   out_6663557046315809230[5] = 0;
   out_6663557046315809230[6] = 0;
   out_6663557046315809230[7] = 0;
   out_6663557046315809230[8] = 0;
}
void h_29(double *state, double *unused, double *out_8913646317652657524) {
   out_8913646317652657524[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8376919773185360263) {
   out_8376919773185360263[0] = 0;
   out_8376919773185360263[1] = 1;
   out_8376919773185360263[2] = 0;
   out_8376919773185360263[3] = 0;
   out_8376919773185360263[4] = 0;
   out_8376919773185360263[5] = 0;
   out_8376919773185360263[6] = 0;
   out_8376919773185360263[7] = 0;
   out_8376919773185360263[8] = 0;
}
void h_28(double *state, double *unused, double *out_4584687631271928113) {
   out_4584687631271928113[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4987425283454660779) {
   out_4987425283454660779[0] = 1;
   out_4987425283454660779[1] = 0;
   out_4987425283454660779[2] = 0;
   out_4987425283454660779[3] = 0;
   out_4987425283454660779[4] = 0;
   out_4987425283454660779[5] = 0;
   out_4987425283454660779[6] = 0;
   out_4987425283454660779[7] = 0;
   out_4987425283454660779[8] = 0;
}
void h_31(double *state, double *unused, double *out_2344606352770909264) {
   out_2344606352770909264[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8727166208479551949) {
   out_8727166208479551949[0] = 0;
   out_8727166208479551949[1] = 0;
   out_8727166208479551949[2] = 0;
   out_8727166208479551949[3] = 0;
   out_8727166208479551949[4] = 0;
   out_8727166208479551949[5] = 0;
   out_8727166208479551949[6] = 0;
   out_8727166208479551949[7] = 0;
   out_8727166208479551949[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7267744488782631149) {
  err_fun(nom_x, delta_x, out_7267744488782631149);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_565429257120422021) {
  inv_err_fun(nom_x, true_x, out_565429257120422021);
}
void car_H_mod_fun(double *state, double *out_1722897862356718055) {
  H_mod_fun(state, out_1722897862356718055);
}
void car_f_fun(double *state, double dt, double *out_70292915012987029) {
  f_fun(state,  dt, out_70292915012987029);
}
void car_F_fun(double *state, double dt, double *out_6815708057942707811) {
  F_fun(state,  dt, out_6815708057942707811);
}
void car_h_25(double *state, double *unused, double *out_6839158080704534177) {
  h_25(state, unused, out_6839158080704534177);
}
void car_H_25(double *state, double *unused, double *out_4359454787372144249) {
  H_25(state, unused, out_4359454787372144249);
}
void car_h_24(double *state, double *unused, double *out_3230366370464141409) {
  h_24(state, unused, out_3230366370464141409);
}
void car_H_24(double *state, double *unused, double *out_2784148658474087290) {
  H_24(state, unused, out_2784148658474087290);
}
void car_h_30(double *state, double *unused, double *out_4466680237338551369) {
  h_30(state, unused, out_4466680237338551369);
}
void car_H_30(double *state, double *unused, double *out_8887151117499752447) {
  H_30(state, unused, out_8887151117499752447);
}
void car_h_26(double *state, double *unused, double *out_534993030322294276) {
  h_26(state, unused, out_534993030322294276);
}
void car_H_26(double *state, double *unused, double *out_8100958106246200473) {
  H_26(state, unused, out_8100958106246200473);
}
void car_h_27(double *state, double *unused, double *out_416985636388917532) {
  h_27(state, unused, out_416985636388917532);
}
void car_H_27(double *state, double *unused, double *out_6663557046315809230) {
  H_27(state, unused, out_6663557046315809230);
}
void car_h_29(double *state, double *unused, double *out_8913646317652657524) {
  h_29(state, unused, out_8913646317652657524);
}
void car_H_29(double *state, double *unused, double *out_8376919773185360263) {
  H_29(state, unused, out_8376919773185360263);
}
void car_h_28(double *state, double *unused, double *out_4584687631271928113) {
  h_28(state, unused, out_4584687631271928113);
}
void car_H_28(double *state, double *unused, double *out_4987425283454660779) {
  H_28(state, unused, out_4987425283454660779);
}
void car_h_31(double *state, double *unused, double *out_2344606352770909264) {
  h_31(state, unused, out_2344606352770909264);
}
void car_H_31(double *state, double *unused, double *out_8727166208479551949) {
  H_31(state, unused, out_8727166208479551949);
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
