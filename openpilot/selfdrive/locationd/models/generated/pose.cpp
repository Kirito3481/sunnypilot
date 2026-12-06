#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_8127511256674602047) {
   out_8127511256674602047[0] = delta_x[0] + nom_x[0];
   out_8127511256674602047[1] = delta_x[1] + nom_x[1];
   out_8127511256674602047[2] = delta_x[2] + nom_x[2];
   out_8127511256674602047[3] = delta_x[3] + nom_x[3];
   out_8127511256674602047[4] = delta_x[4] + nom_x[4];
   out_8127511256674602047[5] = delta_x[5] + nom_x[5];
   out_8127511256674602047[6] = delta_x[6] + nom_x[6];
   out_8127511256674602047[7] = delta_x[7] + nom_x[7];
   out_8127511256674602047[8] = delta_x[8] + nom_x[8];
   out_8127511256674602047[9] = delta_x[9] + nom_x[9];
   out_8127511256674602047[10] = delta_x[10] + nom_x[10];
   out_8127511256674602047[11] = delta_x[11] + nom_x[11];
   out_8127511256674602047[12] = delta_x[12] + nom_x[12];
   out_8127511256674602047[13] = delta_x[13] + nom_x[13];
   out_8127511256674602047[14] = delta_x[14] + nom_x[14];
   out_8127511256674602047[15] = delta_x[15] + nom_x[15];
   out_8127511256674602047[16] = delta_x[16] + nom_x[16];
   out_8127511256674602047[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5107095548351917329) {
   out_5107095548351917329[0] = -nom_x[0] + true_x[0];
   out_5107095548351917329[1] = -nom_x[1] + true_x[1];
   out_5107095548351917329[2] = -nom_x[2] + true_x[2];
   out_5107095548351917329[3] = -nom_x[3] + true_x[3];
   out_5107095548351917329[4] = -nom_x[4] + true_x[4];
   out_5107095548351917329[5] = -nom_x[5] + true_x[5];
   out_5107095548351917329[6] = -nom_x[6] + true_x[6];
   out_5107095548351917329[7] = -nom_x[7] + true_x[7];
   out_5107095548351917329[8] = -nom_x[8] + true_x[8];
   out_5107095548351917329[9] = -nom_x[9] + true_x[9];
   out_5107095548351917329[10] = -nom_x[10] + true_x[10];
   out_5107095548351917329[11] = -nom_x[11] + true_x[11];
   out_5107095548351917329[12] = -nom_x[12] + true_x[12];
   out_5107095548351917329[13] = -nom_x[13] + true_x[13];
   out_5107095548351917329[14] = -nom_x[14] + true_x[14];
   out_5107095548351917329[15] = -nom_x[15] + true_x[15];
   out_5107095548351917329[16] = -nom_x[16] + true_x[16];
   out_5107095548351917329[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3175867043675275376) {
   out_3175867043675275376[0] = 1.0;
   out_3175867043675275376[1] = 0.0;
   out_3175867043675275376[2] = 0.0;
   out_3175867043675275376[3] = 0.0;
   out_3175867043675275376[4] = 0.0;
   out_3175867043675275376[5] = 0.0;
   out_3175867043675275376[6] = 0.0;
   out_3175867043675275376[7] = 0.0;
   out_3175867043675275376[8] = 0.0;
   out_3175867043675275376[9] = 0.0;
   out_3175867043675275376[10] = 0.0;
   out_3175867043675275376[11] = 0.0;
   out_3175867043675275376[12] = 0.0;
   out_3175867043675275376[13] = 0.0;
   out_3175867043675275376[14] = 0.0;
   out_3175867043675275376[15] = 0.0;
   out_3175867043675275376[16] = 0.0;
   out_3175867043675275376[17] = 0.0;
   out_3175867043675275376[18] = 0.0;
   out_3175867043675275376[19] = 1.0;
   out_3175867043675275376[20] = 0.0;
   out_3175867043675275376[21] = 0.0;
   out_3175867043675275376[22] = 0.0;
   out_3175867043675275376[23] = 0.0;
   out_3175867043675275376[24] = 0.0;
   out_3175867043675275376[25] = 0.0;
   out_3175867043675275376[26] = 0.0;
   out_3175867043675275376[27] = 0.0;
   out_3175867043675275376[28] = 0.0;
   out_3175867043675275376[29] = 0.0;
   out_3175867043675275376[30] = 0.0;
   out_3175867043675275376[31] = 0.0;
   out_3175867043675275376[32] = 0.0;
   out_3175867043675275376[33] = 0.0;
   out_3175867043675275376[34] = 0.0;
   out_3175867043675275376[35] = 0.0;
   out_3175867043675275376[36] = 0.0;
   out_3175867043675275376[37] = 0.0;
   out_3175867043675275376[38] = 1.0;
   out_3175867043675275376[39] = 0.0;
   out_3175867043675275376[40] = 0.0;
   out_3175867043675275376[41] = 0.0;
   out_3175867043675275376[42] = 0.0;
   out_3175867043675275376[43] = 0.0;
   out_3175867043675275376[44] = 0.0;
   out_3175867043675275376[45] = 0.0;
   out_3175867043675275376[46] = 0.0;
   out_3175867043675275376[47] = 0.0;
   out_3175867043675275376[48] = 0.0;
   out_3175867043675275376[49] = 0.0;
   out_3175867043675275376[50] = 0.0;
   out_3175867043675275376[51] = 0.0;
   out_3175867043675275376[52] = 0.0;
   out_3175867043675275376[53] = 0.0;
   out_3175867043675275376[54] = 0.0;
   out_3175867043675275376[55] = 0.0;
   out_3175867043675275376[56] = 0.0;
   out_3175867043675275376[57] = 1.0;
   out_3175867043675275376[58] = 0.0;
   out_3175867043675275376[59] = 0.0;
   out_3175867043675275376[60] = 0.0;
   out_3175867043675275376[61] = 0.0;
   out_3175867043675275376[62] = 0.0;
   out_3175867043675275376[63] = 0.0;
   out_3175867043675275376[64] = 0.0;
   out_3175867043675275376[65] = 0.0;
   out_3175867043675275376[66] = 0.0;
   out_3175867043675275376[67] = 0.0;
   out_3175867043675275376[68] = 0.0;
   out_3175867043675275376[69] = 0.0;
   out_3175867043675275376[70] = 0.0;
   out_3175867043675275376[71] = 0.0;
   out_3175867043675275376[72] = 0.0;
   out_3175867043675275376[73] = 0.0;
   out_3175867043675275376[74] = 0.0;
   out_3175867043675275376[75] = 0.0;
   out_3175867043675275376[76] = 1.0;
   out_3175867043675275376[77] = 0.0;
   out_3175867043675275376[78] = 0.0;
   out_3175867043675275376[79] = 0.0;
   out_3175867043675275376[80] = 0.0;
   out_3175867043675275376[81] = 0.0;
   out_3175867043675275376[82] = 0.0;
   out_3175867043675275376[83] = 0.0;
   out_3175867043675275376[84] = 0.0;
   out_3175867043675275376[85] = 0.0;
   out_3175867043675275376[86] = 0.0;
   out_3175867043675275376[87] = 0.0;
   out_3175867043675275376[88] = 0.0;
   out_3175867043675275376[89] = 0.0;
   out_3175867043675275376[90] = 0.0;
   out_3175867043675275376[91] = 0.0;
   out_3175867043675275376[92] = 0.0;
   out_3175867043675275376[93] = 0.0;
   out_3175867043675275376[94] = 0.0;
   out_3175867043675275376[95] = 1.0;
   out_3175867043675275376[96] = 0.0;
   out_3175867043675275376[97] = 0.0;
   out_3175867043675275376[98] = 0.0;
   out_3175867043675275376[99] = 0.0;
   out_3175867043675275376[100] = 0.0;
   out_3175867043675275376[101] = 0.0;
   out_3175867043675275376[102] = 0.0;
   out_3175867043675275376[103] = 0.0;
   out_3175867043675275376[104] = 0.0;
   out_3175867043675275376[105] = 0.0;
   out_3175867043675275376[106] = 0.0;
   out_3175867043675275376[107] = 0.0;
   out_3175867043675275376[108] = 0.0;
   out_3175867043675275376[109] = 0.0;
   out_3175867043675275376[110] = 0.0;
   out_3175867043675275376[111] = 0.0;
   out_3175867043675275376[112] = 0.0;
   out_3175867043675275376[113] = 0.0;
   out_3175867043675275376[114] = 1.0;
   out_3175867043675275376[115] = 0.0;
   out_3175867043675275376[116] = 0.0;
   out_3175867043675275376[117] = 0.0;
   out_3175867043675275376[118] = 0.0;
   out_3175867043675275376[119] = 0.0;
   out_3175867043675275376[120] = 0.0;
   out_3175867043675275376[121] = 0.0;
   out_3175867043675275376[122] = 0.0;
   out_3175867043675275376[123] = 0.0;
   out_3175867043675275376[124] = 0.0;
   out_3175867043675275376[125] = 0.0;
   out_3175867043675275376[126] = 0.0;
   out_3175867043675275376[127] = 0.0;
   out_3175867043675275376[128] = 0.0;
   out_3175867043675275376[129] = 0.0;
   out_3175867043675275376[130] = 0.0;
   out_3175867043675275376[131] = 0.0;
   out_3175867043675275376[132] = 0.0;
   out_3175867043675275376[133] = 1.0;
   out_3175867043675275376[134] = 0.0;
   out_3175867043675275376[135] = 0.0;
   out_3175867043675275376[136] = 0.0;
   out_3175867043675275376[137] = 0.0;
   out_3175867043675275376[138] = 0.0;
   out_3175867043675275376[139] = 0.0;
   out_3175867043675275376[140] = 0.0;
   out_3175867043675275376[141] = 0.0;
   out_3175867043675275376[142] = 0.0;
   out_3175867043675275376[143] = 0.0;
   out_3175867043675275376[144] = 0.0;
   out_3175867043675275376[145] = 0.0;
   out_3175867043675275376[146] = 0.0;
   out_3175867043675275376[147] = 0.0;
   out_3175867043675275376[148] = 0.0;
   out_3175867043675275376[149] = 0.0;
   out_3175867043675275376[150] = 0.0;
   out_3175867043675275376[151] = 0.0;
   out_3175867043675275376[152] = 1.0;
   out_3175867043675275376[153] = 0.0;
   out_3175867043675275376[154] = 0.0;
   out_3175867043675275376[155] = 0.0;
   out_3175867043675275376[156] = 0.0;
   out_3175867043675275376[157] = 0.0;
   out_3175867043675275376[158] = 0.0;
   out_3175867043675275376[159] = 0.0;
   out_3175867043675275376[160] = 0.0;
   out_3175867043675275376[161] = 0.0;
   out_3175867043675275376[162] = 0.0;
   out_3175867043675275376[163] = 0.0;
   out_3175867043675275376[164] = 0.0;
   out_3175867043675275376[165] = 0.0;
   out_3175867043675275376[166] = 0.0;
   out_3175867043675275376[167] = 0.0;
   out_3175867043675275376[168] = 0.0;
   out_3175867043675275376[169] = 0.0;
   out_3175867043675275376[170] = 0.0;
   out_3175867043675275376[171] = 1.0;
   out_3175867043675275376[172] = 0.0;
   out_3175867043675275376[173] = 0.0;
   out_3175867043675275376[174] = 0.0;
   out_3175867043675275376[175] = 0.0;
   out_3175867043675275376[176] = 0.0;
   out_3175867043675275376[177] = 0.0;
   out_3175867043675275376[178] = 0.0;
   out_3175867043675275376[179] = 0.0;
   out_3175867043675275376[180] = 0.0;
   out_3175867043675275376[181] = 0.0;
   out_3175867043675275376[182] = 0.0;
   out_3175867043675275376[183] = 0.0;
   out_3175867043675275376[184] = 0.0;
   out_3175867043675275376[185] = 0.0;
   out_3175867043675275376[186] = 0.0;
   out_3175867043675275376[187] = 0.0;
   out_3175867043675275376[188] = 0.0;
   out_3175867043675275376[189] = 0.0;
   out_3175867043675275376[190] = 1.0;
   out_3175867043675275376[191] = 0.0;
   out_3175867043675275376[192] = 0.0;
   out_3175867043675275376[193] = 0.0;
   out_3175867043675275376[194] = 0.0;
   out_3175867043675275376[195] = 0.0;
   out_3175867043675275376[196] = 0.0;
   out_3175867043675275376[197] = 0.0;
   out_3175867043675275376[198] = 0.0;
   out_3175867043675275376[199] = 0.0;
   out_3175867043675275376[200] = 0.0;
   out_3175867043675275376[201] = 0.0;
   out_3175867043675275376[202] = 0.0;
   out_3175867043675275376[203] = 0.0;
   out_3175867043675275376[204] = 0.0;
   out_3175867043675275376[205] = 0.0;
   out_3175867043675275376[206] = 0.0;
   out_3175867043675275376[207] = 0.0;
   out_3175867043675275376[208] = 0.0;
   out_3175867043675275376[209] = 1.0;
   out_3175867043675275376[210] = 0.0;
   out_3175867043675275376[211] = 0.0;
   out_3175867043675275376[212] = 0.0;
   out_3175867043675275376[213] = 0.0;
   out_3175867043675275376[214] = 0.0;
   out_3175867043675275376[215] = 0.0;
   out_3175867043675275376[216] = 0.0;
   out_3175867043675275376[217] = 0.0;
   out_3175867043675275376[218] = 0.0;
   out_3175867043675275376[219] = 0.0;
   out_3175867043675275376[220] = 0.0;
   out_3175867043675275376[221] = 0.0;
   out_3175867043675275376[222] = 0.0;
   out_3175867043675275376[223] = 0.0;
   out_3175867043675275376[224] = 0.0;
   out_3175867043675275376[225] = 0.0;
   out_3175867043675275376[226] = 0.0;
   out_3175867043675275376[227] = 0.0;
   out_3175867043675275376[228] = 1.0;
   out_3175867043675275376[229] = 0.0;
   out_3175867043675275376[230] = 0.0;
   out_3175867043675275376[231] = 0.0;
   out_3175867043675275376[232] = 0.0;
   out_3175867043675275376[233] = 0.0;
   out_3175867043675275376[234] = 0.0;
   out_3175867043675275376[235] = 0.0;
   out_3175867043675275376[236] = 0.0;
   out_3175867043675275376[237] = 0.0;
   out_3175867043675275376[238] = 0.0;
   out_3175867043675275376[239] = 0.0;
   out_3175867043675275376[240] = 0.0;
   out_3175867043675275376[241] = 0.0;
   out_3175867043675275376[242] = 0.0;
   out_3175867043675275376[243] = 0.0;
   out_3175867043675275376[244] = 0.0;
   out_3175867043675275376[245] = 0.0;
   out_3175867043675275376[246] = 0.0;
   out_3175867043675275376[247] = 1.0;
   out_3175867043675275376[248] = 0.0;
   out_3175867043675275376[249] = 0.0;
   out_3175867043675275376[250] = 0.0;
   out_3175867043675275376[251] = 0.0;
   out_3175867043675275376[252] = 0.0;
   out_3175867043675275376[253] = 0.0;
   out_3175867043675275376[254] = 0.0;
   out_3175867043675275376[255] = 0.0;
   out_3175867043675275376[256] = 0.0;
   out_3175867043675275376[257] = 0.0;
   out_3175867043675275376[258] = 0.0;
   out_3175867043675275376[259] = 0.0;
   out_3175867043675275376[260] = 0.0;
   out_3175867043675275376[261] = 0.0;
   out_3175867043675275376[262] = 0.0;
   out_3175867043675275376[263] = 0.0;
   out_3175867043675275376[264] = 0.0;
   out_3175867043675275376[265] = 0.0;
   out_3175867043675275376[266] = 1.0;
   out_3175867043675275376[267] = 0.0;
   out_3175867043675275376[268] = 0.0;
   out_3175867043675275376[269] = 0.0;
   out_3175867043675275376[270] = 0.0;
   out_3175867043675275376[271] = 0.0;
   out_3175867043675275376[272] = 0.0;
   out_3175867043675275376[273] = 0.0;
   out_3175867043675275376[274] = 0.0;
   out_3175867043675275376[275] = 0.0;
   out_3175867043675275376[276] = 0.0;
   out_3175867043675275376[277] = 0.0;
   out_3175867043675275376[278] = 0.0;
   out_3175867043675275376[279] = 0.0;
   out_3175867043675275376[280] = 0.0;
   out_3175867043675275376[281] = 0.0;
   out_3175867043675275376[282] = 0.0;
   out_3175867043675275376[283] = 0.0;
   out_3175867043675275376[284] = 0.0;
   out_3175867043675275376[285] = 1.0;
   out_3175867043675275376[286] = 0.0;
   out_3175867043675275376[287] = 0.0;
   out_3175867043675275376[288] = 0.0;
   out_3175867043675275376[289] = 0.0;
   out_3175867043675275376[290] = 0.0;
   out_3175867043675275376[291] = 0.0;
   out_3175867043675275376[292] = 0.0;
   out_3175867043675275376[293] = 0.0;
   out_3175867043675275376[294] = 0.0;
   out_3175867043675275376[295] = 0.0;
   out_3175867043675275376[296] = 0.0;
   out_3175867043675275376[297] = 0.0;
   out_3175867043675275376[298] = 0.0;
   out_3175867043675275376[299] = 0.0;
   out_3175867043675275376[300] = 0.0;
   out_3175867043675275376[301] = 0.0;
   out_3175867043675275376[302] = 0.0;
   out_3175867043675275376[303] = 0.0;
   out_3175867043675275376[304] = 1.0;
   out_3175867043675275376[305] = 0.0;
   out_3175867043675275376[306] = 0.0;
   out_3175867043675275376[307] = 0.0;
   out_3175867043675275376[308] = 0.0;
   out_3175867043675275376[309] = 0.0;
   out_3175867043675275376[310] = 0.0;
   out_3175867043675275376[311] = 0.0;
   out_3175867043675275376[312] = 0.0;
   out_3175867043675275376[313] = 0.0;
   out_3175867043675275376[314] = 0.0;
   out_3175867043675275376[315] = 0.0;
   out_3175867043675275376[316] = 0.0;
   out_3175867043675275376[317] = 0.0;
   out_3175867043675275376[318] = 0.0;
   out_3175867043675275376[319] = 0.0;
   out_3175867043675275376[320] = 0.0;
   out_3175867043675275376[321] = 0.0;
   out_3175867043675275376[322] = 0.0;
   out_3175867043675275376[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7692815298168450448) {
   out_7692815298168450448[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7692815298168450448[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7692815298168450448[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7692815298168450448[3] = dt*state[12] + state[3];
   out_7692815298168450448[4] = dt*state[13] + state[4];
   out_7692815298168450448[5] = dt*state[14] + state[5];
   out_7692815298168450448[6] = state[6];
   out_7692815298168450448[7] = state[7];
   out_7692815298168450448[8] = state[8];
   out_7692815298168450448[9] = state[9];
   out_7692815298168450448[10] = state[10];
   out_7692815298168450448[11] = state[11];
   out_7692815298168450448[12] = state[12];
   out_7692815298168450448[13] = state[13];
   out_7692815298168450448[14] = state[14];
   out_7692815298168450448[15] = state[15];
   out_7692815298168450448[16] = state[16];
   out_7692815298168450448[17] = state[17];
}
void F_fun(double *state, double dt, double *out_457781973646892814) {
   out_457781973646892814[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_457781973646892814[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_457781973646892814[2] = 0;
   out_457781973646892814[3] = 0;
   out_457781973646892814[4] = 0;
   out_457781973646892814[5] = 0;
   out_457781973646892814[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_457781973646892814[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_457781973646892814[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_457781973646892814[9] = 0;
   out_457781973646892814[10] = 0;
   out_457781973646892814[11] = 0;
   out_457781973646892814[12] = 0;
   out_457781973646892814[13] = 0;
   out_457781973646892814[14] = 0;
   out_457781973646892814[15] = 0;
   out_457781973646892814[16] = 0;
   out_457781973646892814[17] = 0;
   out_457781973646892814[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_457781973646892814[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_457781973646892814[20] = 0;
   out_457781973646892814[21] = 0;
   out_457781973646892814[22] = 0;
   out_457781973646892814[23] = 0;
   out_457781973646892814[24] = 0;
   out_457781973646892814[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_457781973646892814[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_457781973646892814[27] = 0;
   out_457781973646892814[28] = 0;
   out_457781973646892814[29] = 0;
   out_457781973646892814[30] = 0;
   out_457781973646892814[31] = 0;
   out_457781973646892814[32] = 0;
   out_457781973646892814[33] = 0;
   out_457781973646892814[34] = 0;
   out_457781973646892814[35] = 0;
   out_457781973646892814[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_457781973646892814[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_457781973646892814[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_457781973646892814[39] = 0;
   out_457781973646892814[40] = 0;
   out_457781973646892814[41] = 0;
   out_457781973646892814[42] = 0;
   out_457781973646892814[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_457781973646892814[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_457781973646892814[45] = 0;
   out_457781973646892814[46] = 0;
   out_457781973646892814[47] = 0;
   out_457781973646892814[48] = 0;
   out_457781973646892814[49] = 0;
   out_457781973646892814[50] = 0;
   out_457781973646892814[51] = 0;
   out_457781973646892814[52] = 0;
   out_457781973646892814[53] = 0;
   out_457781973646892814[54] = 0;
   out_457781973646892814[55] = 0;
   out_457781973646892814[56] = 0;
   out_457781973646892814[57] = 1;
   out_457781973646892814[58] = 0;
   out_457781973646892814[59] = 0;
   out_457781973646892814[60] = 0;
   out_457781973646892814[61] = 0;
   out_457781973646892814[62] = 0;
   out_457781973646892814[63] = 0;
   out_457781973646892814[64] = 0;
   out_457781973646892814[65] = 0;
   out_457781973646892814[66] = dt;
   out_457781973646892814[67] = 0;
   out_457781973646892814[68] = 0;
   out_457781973646892814[69] = 0;
   out_457781973646892814[70] = 0;
   out_457781973646892814[71] = 0;
   out_457781973646892814[72] = 0;
   out_457781973646892814[73] = 0;
   out_457781973646892814[74] = 0;
   out_457781973646892814[75] = 0;
   out_457781973646892814[76] = 1;
   out_457781973646892814[77] = 0;
   out_457781973646892814[78] = 0;
   out_457781973646892814[79] = 0;
   out_457781973646892814[80] = 0;
   out_457781973646892814[81] = 0;
   out_457781973646892814[82] = 0;
   out_457781973646892814[83] = 0;
   out_457781973646892814[84] = 0;
   out_457781973646892814[85] = dt;
   out_457781973646892814[86] = 0;
   out_457781973646892814[87] = 0;
   out_457781973646892814[88] = 0;
   out_457781973646892814[89] = 0;
   out_457781973646892814[90] = 0;
   out_457781973646892814[91] = 0;
   out_457781973646892814[92] = 0;
   out_457781973646892814[93] = 0;
   out_457781973646892814[94] = 0;
   out_457781973646892814[95] = 1;
   out_457781973646892814[96] = 0;
   out_457781973646892814[97] = 0;
   out_457781973646892814[98] = 0;
   out_457781973646892814[99] = 0;
   out_457781973646892814[100] = 0;
   out_457781973646892814[101] = 0;
   out_457781973646892814[102] = 0;
   out_457781973646892814[103] = 0;
   out_457781973646892814[104] = dt;
   out_457781973646892814[105] = 0;
   out_457781973646892814[106] = 0;
   out_457781973646892814[107] = 0;
   out_457781973646892814[108] = 0;
   out_457781973646892814[109] = 0;
   out_457781973646892814[110] = 0;
   out_457781973646892814[111] = 0;
   out_457781973646892814[112] = 0;
   out_457781973646892814[113] = 0;
   out_457781973646892814[114] = 1;
   out_457781973646892814[115] = 0;
   out_457781973646892814[116] = 0;
   out_457781973646892814[117] = 0;
   out_457781973646892814[118] = 0;
   out_457781973646892814[119] = 0;
   out_457781973646892814[120] = 0;
   out_457781973646892814[121] = 0;
   out_457781973646892814[122] = 0;
   out_457781973646892814[123] = 0;
   out_457781973646892814[124] = 0;
   out_457781973646892814[125] = 0;
   out_457781973646892814[126] = 0;
   out_457781973646892814[127] = 0;
   out_457781973646892814[128] = 0;
   out_457781973646892814[129] = 0;
   out_457781973646892814[130] = 0;
   out_457781973646892814[131] = 0;
   out_457781973646892814[132] = 0;
   out_457781973646892814[133] = 1;
   out_457781973646892814[134] = 0;
   out_457781973646892814[135] = 0;
   out_457781973646892814[136] = 0;
   out_457781973646892814[137] = 0;
   out_457781973646892814[138] = 0;
   out_457781973646892814[139] = 0;
   out_457781973646892814[140] = 0;
   out_457781973646892814[141] = 0;
   out_457781973646892814[142] = 0;
   out_457781973646892814[143] = 0;
   out_457781973646892814[144] = 0;
   out_457781973646892814[145] = 0;
   out_457781973646892814[146] = 0;
   out_457781973646892814[147] = 0;
   out_457781973646892814[148] = 0;
   out_457781973646892814[149] = 0;
   out_457781973646892814[150] = 0;
   out_457781973646892814[151] = 0;
   out_457781973646892814[152] = 1;
   out_457781973646892814[153] = 0;
   out_457781973646892814[154] = 0;
   out_457781973646892814[155] = 0;
   out_457781973646892814[156] = 0;
   out_457781973646892814[157] = 0;
   out_457781973646892814[158] = 0;
   out_457781973646892814[159] = 0;
   out_457781973646892814[160] = 0;
   out_457781973646892814[161] = 0;
   out_457781973646892814[162] = 0;
   out_457781973646892814[163] = 0;
   out_457781973646892814[164] = 0;
   out_457781973646892814[165] = 0;
   out_457781973646892814[166] = 0;
   out_457781973646892814[167] = 0;
   out_457781973646892814[168] = 0;
   out_457781973646892814[169] = 0;
   out_457781973646892814[170] = 0;
   out_457781973646892814[171] = 1;
   out_457781973646892814[172] = 0;
   out_457781973646892814[173] = 0;
   out_457781973646892814[174] = 0;
   out_457781973646892814[175] = 0;
   out_457781973646892814[176] = 0;
   out_457781973646892814[177] = 0;
   out_457781973646892814[178] = 0;
   out_457781973646892814[179] = 0;
   out_457781973646892814[180] = 0;
   out_457781973646892814[181] = 0;
   out_457781973646892814[182] = 0;
   out_457781973646892814[183] = 0;
   out_457781973646892814[184] = 0;
   out_457781973646892814[185] = 0;
   out_457781973646892814[186] = 0;
   out_457781973646892814[187] = 0;
   out_457781973646892814[188] = 0;
   out_457781973646892814[189] = 0;
   out_457781973646892814[190] = 1;
   out_457781973646892814[191] = 0;
   out_457781973646892814[192] = 0;
   out_457781973646892814[193] = 0;
   out_457781973646892814[194] = 0;
   out_457781973646892814[195] = 0;
   out_457781973646892814[196] = 0;
   out_457781973646892814[197] = 0;
   out_457781973646892814[198] = 0;
   out_457781973646892814[199] = 0;
   out_457781973646892814[200] = 0;
   out_457781973646892814[201] = 0;
   out_457781973646892814[202] = 0;
   out_457781973646892814[203] = 0;
   out_457781973646892814[204] = 0;
   out_457781973646892814[205] = 0;
   out_457781973646892814[206] = 0;
   out_457781973646892814[207] = 0;
   out_457781973646892814[208] = 0;
   out_457781973646892814[209] = 1;
   out_457781973646892814[210] = 0;
   out_457781973646892814[211] = 0;
   out_457781973646892814[212] = 0;
   out_457781973646892814[213] = 0;
   out_457781973646892814[214] = 0;
   out_457781973646892814[215] = 0;
   out_457781973646892814[216] = 0;
   out_457781973646892814[217] = 0;
   out_457781973646892814[218] = 0;
   out_457781973646892814[219] = 0;
   out_457781973646892814[220] = 0;
   out_457781973646892814[221] = 0;
   out_457781973646892814[222] = 0;
   out_457781973646892814[223] = 0;
   out_457781973646892814[224] = 0;
   out_457781973646892814[225] = 0;
   out_457781973646892814[226] = 0;
   out_457781973646892814[227] = 0;
   out_457781973646892814[228] = 1;
   out_457781973646892814[229] = 0;
   out_457781973646892814[230] = 0;
   out_457781973646892814[231] = 0;
   out_457781973646892814[232] = 0;
   out_457781973646892814[233] = 0;
   out_457781973646892814[234] = 0;
   out_457781973646892814[235] = 0;
   out_457781973646892814[236] = 0;
   out_457781973646892814[237] = 0;
   out_457781973646892814[238] = 0;
   out_457781973646892814[239] = 0;
   out_457781973646892814[240] = 0;
   out_457781973646892814[241] = 0;
   out_457781973646892814[242] = 0;
   out_457781973646892814[243] = 0;
   out_457781973646892814[244] = 0;
   out_457781973646892814[245] = 0;
   out_457781973646892814[246] = 0;
   out_457781973646892814[247] = 1;
   out_457781973646892814[248] = 0;
   out_457781973646892814[249] = 0;
   out_457781973646892814[250] = 0;
   out_457781973646892814[251] = 0;
   out_457781973646892814[252] = 0;
   out_457781973646892814[253] = 0;
   out_457781973646892814[254] = 0;
   out_457781973646892814[255] = 0;
   out_457781973646892814[256] = 0;
   out_457781973646892814[257] = 0;
   out_457781973646892814[258] = 0;
   out_457781973646892814[259] = 0;
   out_457781973646892814[260] = 0;
   out_457781973646892814[261] = 0;
   out_457781973646892814[262] = 0;
   out_457781973646892814[263] = 0;
   out_457781973646892814[264] = 0;
   out_457781973646892814[265] = 0;
   out_457781973646892814[266] = 1;
   out_457781973646892814[267] = 0;
   out_457781973646892814[268] = 0;
   out_457781973646892814[269] = 0;
   out_457781973646892814[270] = 0;
   out_457781973646892814[271] = 0;
   out_457781973646892814[272] = 0;
   out_457781973646892814[273] = 0;
   out_457781973646892814[274] = 0;
   out_457781973646892814[275] = 0;
   out_457781973646892814[276] = 0;
   out_457781973646892814[277] = 0;
   out_457781973646892814[278] = 0;
   out_457781973646892814[279] = 0;
   out_457781973646892814[280] = 0;
   out_457781973646892814[281] = 0;
   out_457781973646892814[282] = 0;
   out_457781973646892814[283] = 0;
   out_457781973646892814[284] = 0;
   out_457781973646892814[285] = 1;
   out_457781973646892814[286] = 0;
   out_457781973646892814[287] = 0;
   out_457781973646892814[288] = 0;
   out_457781973646892814[289] = 0;
   out_457781973646892814[290] = 0;
   out_457781973646892814[291] = 0;
   out_457781973646892814[292] = 0;
   out_457781973646892814[293] = 0;
   out_457781973646892814[294] = 0;
   out_457781973646892814[295] = 0;
   out_457781973646892814[296] = 0;
   out_457781973646892814[297] = 0;
   out_457781973646892814[298] = 0;
   out_457781973646892814[299] = 0;
   out_457781973646892814[300] = 0;
   out_457781973646892814[301] = 0;
   out_457781973646892814[302] = 0;
   out_457781973646892814[303] = 0;
   out_457781973646892814[304] = 1;
   out_457781973646892814[305] = 0;
   out_457781973646892814[306] = 0;
   out_457781973646892814[307] = 0;
   out_457781973646892814[308] = 0;
   out_457781973646892814[309] = 0;
   out_457781973646892814[310] = 0;
   out_457781973646892814[311] = 0;
   out_457781973646892814[312] = 0;
   out_457781973646892814[313] = 0;
   out_457781973646892814[314] = 0;
   out_457781973646892814[315] = 0;
   out_457781973646892814[316] = 0;
   out_457781973646892814[317] = 0;
   out_457781973646892814[318] = 0;
   out_457781973646892814[319] = 0;
   out_457781973646892814[320] = 0;
   out_457781973646892814[321] = 0;
   out_457781973646892814[322] = 0;
   out_457781973646892814[323] = 1;
}
void h_4(double *state, double *unused, double *out_7719679765083807198) {
   out_7719679765083807198[0] = state[6] + state[9];
   out_7719679765083807198[1] = state[7] + state[10];
   out_7719679765083807198[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4300002347868694251) {
   out_4300002347868694251[0] = 0;
   out_4300002347868694251[1] = 0;
   out_4300002347868694251[2] = 0;
   out_4300002347868694251[3] = 0;
   out_4300002347868694251[4] = 0;
   out_4300002347868694251[5] = 0;
   out_4300002347868694251[6] = 1;
   out_4300002347868694251[7] = 0;
   out_4300002347868694251[8] = 0;
   out_4300002347868694251[9] = 1;
   out_4300002347868694251[10] = 0;
   out_4300002347868694251[11] = 0;
   out_4300002347868694251[12] = 0;
   out_4300002347868694251[13] = 0;
   out_4300002347868694251[14] = 0;
   out_4300002347868694251[15] = 0;
   out_4300002347868694251[16] = 0;
   out_4300002347868694251[17] = 0;
   out_4300002347868694251[18] = 0;
   out_4300002347868694251[19] = 0;
   out_4300002347868694251[20] = 0;
   out_4300002347868694251[21] = 0;
   out_4300002347868694251[22] = 0;
   out_4300002347868694251[23] = 0;
   out_4300002347868694251[24] = 0;
   out_4300002347868694251[25] = 1;
   out_4300002347868694251[26] = 0;
   out_4300002347868694251[27] = 0;
   out_4300002347868694251[28] = 1;
   out_4300002347868694251[29] = 0;
   out_4300002347868694251[30] = 0;
   out_4300002347868694251[31] = 0;
   out_4300002347868694251[32] = 0;
   out_4300002347868694251[33] = 0;
   out_4300002347868694251[34] = 0;
   out_4300002347868694251[35] = 0;
   out_4300002347868694251[36] = 0;
   out_4300002347868694251[37] = 0;
   out_4300002347868694251[38] = 0;
   out_4300002347868694251[39] = 0;
   out_4300002347868694251[40] = 0;
   out_4300002347868694251[41] = 0;
   out_4300002347868694251[42] = 0;
   out_4300002347868694251[43] = 0;
   out_4300002347868694251[44] = 1;
   out_4300002347868694251[45] = 0;
   out_4300002347868694251[46] = 0;
   out_4300002347868694251[47] = 1;
   out_4300002347868694251[48] = 0;
   out_4300002347868694251[49] = 0;
   out_4300002347868694251[50] = 0;
   out_4300002347868694251[51] = 0;
   out_4300002347868694251[52] = 0;
   out_4300002347868694251[53] = 0;
}
void h_10(double *state, double *unused, double *out_7754178543086830102) {
   out_7754178543086830102[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7754178543086830102[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7754178543086830102[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1957315753052684984) {
   out_1957315753052684984[0] = 0;
   out_1957315753052684984[1] = 9.8100000000000005*cos(state[1]);
   out_1957315753052684984[2] = 0;
   out_1957315753052684984[3] = 0;
   out_1957315753052684984[4] = -state[8];
   out_1957315753052684984[5] = state[7];
   out_1957315753052684984[6] = 0;
   out_1957315753052684984[7] = state[5];
   out_1957315753052684984[8] = -state[4];
   out_1957315753052684984[9] = 0;
   out_1957315753052684984[10] = 0;
   out_1957315753052684984[11] = 0;
   out_1957315753052684984[12] = 1;
   out_1957315753052684984[13] = 0;
   out_1957315753052684984[14] = 0;
   out_1957315753052684984[15] = 1;
   out_1957315753052684984[16] = 0;
   out_1957315753052684984[17] = 0;
   out_1957315753052684984[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1957315753052684984[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1957315753052684984[20] = 0;
   out_1957315753052684984[21] = state[8];
   out_1957315753052684984[22] = 0;
   out_1957315753052684984[23] = -state[6];
   out_1957315753052684984[24] = -state[5];
   out_1957315753052684984[25] = 0;
   out_1957315753052684984[26] = state[3];
   out_1957315753052684984[27] = 0;
   out_1957315753052684984[28] = 0;
   out_1957315753052684984[29] = 0;
   out_1957315753052684984[30] = 0;
   out_1957315753052684984[31] = 1;
   out_1957315753052684984[32] = 0;
   out_1957315753052684984[33] = 0;
   out_1957315753052684984[34] = 1;
   out_1957315753052684984[35] = 0;
   out_1957315753052684984[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1957315753052684984[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1957315753052684984[38] = 0;
   out_1957315753052684984[39] = -state[7];
   out_1957315753052684984[40] = state[6];
   out_1957315753052684984[41] = 0;
   out_1957315753052684984[42] = state[4];
   out_1957315753052684984[43] = -state[3];
   out_1957315753052684984[44] = 0;
   out_1957315753052684984[45] = 0;
   out_1957315753052684984[46] = 0;
   out_1957315753052684984[47] = 0;
   out_1957315753052684984[48] = 0;
   out_1957315753052684984[49] = 0;
   out_1957315753052684984[50] = 1;
   out_1957315753052684984[51] = 0;
   out_1957315753052684984[52] = 0;
   out_1957315753052684984[53] = 1;
}
void h_13(double *state, double *unused, double *out_4572827431333514165) {
   out_4572827431333514165[0] = state[3];
   out_4572827431333514165[1] = state[4];
   out_4572827431333514165[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7512276173201027052) {
   out_7512276173201027052[0] = 0;
   out_7512276173201027052[1] = 0;
   out_7512276173201027052[2] = 0;
   out_7512276173201027052[3] = 1;
   out_7512276173201027052[4] = 0;
   out_7512276173201027052[5] = 0;
   out_7512276173201027052[6] = 0;
   out_7512276173201027052[7] = 0;
   out_7512276173201027052[8] = 0;
   out_7512276173201027052[9] = 0;
   out_7512276173201027052[10] = 0;
   out_7512276173201027052[11] = 0;
   out_7512276173201027052[12] = 0;
   out_7512276173201027052[13] = 0;
   out_7512276173201027052[14] = 0;
   out_7512276173201027052[15] = 0;
   out_7512276173201027052[16] = 0;
   out_7512276173201027052[17] = 0;
   out_7512276173201027052[18] = 0;
   out_7512276173201027052[19] = 0;
   out_7512276173201027052[20] = 0;
   out_7512276173201027052[21] = 0;
   out_7512276173201027052[22] = 1;
   out_7512276173201027052[23] = 0;
   out_7512276173201027052[24] = 0;
   out_7512276173201027052[25] = 0;
   out_7512276173201027052[26] = 0;
   out_7512276173201027052[27] = 0;
   out_7512276173201027052[28] = 0;
   out_7512276173201027052[29] = 0;
   out_7512276173201027052[30] = 0;
   out_7512276173201027052[31] = 0;
   out_7512276173201027052[32] = 0;
   out_7512276173201027052[33] = 0;
   out_7512276173201027052[34] = 0;
   out_7512276173201027052[35] = 0;
   out_7512276173201027052[36] = 0;
   out_7512276173201027052[37] = 0;
   out_7512276173201027052[38] = 0;
   out_7512276173201027052[39] = 0;
   out_7512276173201027052[40] = 0;
   out_7512276173201027052[41] = 1;
   out_7512276173201027052[42] = 0;
   out_7512276173201027052[43] = 0;
   out_7512276173201027052[44] = 0;
   out_7512276173201027052[45] = 0;
   out_7512276173201027052[46] = 0;
   out_7512276173201027052[47] = 0;
   out_7512276173201027052[48] = 0;
   out_7512276173201027052[49] = 0;
   out_7512276173201027052[50] = 0;
   out_7512276173201027052[51] = 0;
   out_7512276173201027052[52] = 0;
   out_7512276173201027052[53] = 0;
}
void h_14(double *state, double *unused, double *out_4650040141792924753) {
   out_4650040141792924753[0] = state[6];
   out_4650040141792924753[1] = state[7];
   out_4650040141792924753[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3864885821223810652) {
   out_3864885821223810652[0] = 0;
   out_3864885821223810652[1] = 0;
   out_3864885821223810652[2] = 0;
   out_3864885821223810652[3] = 0;
   out_3864885821223810652[4] = 0;
   out_3864885821223810652[5] = 0;
   out_3864885821223810652[6] = 1;
   out_3864885821223810652[7] = 0;
   out_3864885821223810652[8] = 0;
   out_3864885821223810652[9] = 0;
   out_3864885821223810652[10] = 0;
   out_3864885821223810652[11] = 0;
   out_3864885821223810652[12] = 0;
   out_3864885821223810652[13] = 0;
   out_3864885821223810652[14] = 0;
   out_3864885821223810652[15] = 0;
   out_3864885821223810652[16] = 0;
   out_3864885821223810652[17] = 0;
   out_3864885821223810652[18] = 0;
   out_3864885821223810652[19] = 0;
   out_3864885821223810652[20] = 0;
   out_3864885821223810652[21] = 0;
   out_3864885821223810652[22] = 0;
   out_3864885821223810652[23] = 0;
   out_3864885821223810652[24] = 0;
   out_3864885821223810652[25] = 1;
   out_3864885821223810652[26] = 0;
   out_3864885821223810652[27] = 0;
   out_3864885821223810652[28] = 0;
   out_3864885821223810652[29] = 0;
   out_3864885821223810652[30] = 0;
   out_3864885821223810652[31] = 0;
   out_3864885821223810652[32] = 0;
   out_3864885821223810652[33] = 0;
   out_3864885821223810652[34] = 0;
   out_3864885821223810652[35] = 0;
   out_3864885821223810652[36] = 0;
   out_3864885821223810652[37] = 0;
   out_3864885821223810652[38] = 0;
   out_3864885821223810652[39] = 0;
   out_3864885821223810652[40] = 0;
   out_3864885821223810652[41] = 0;
   out_3864885821223810652[42] = 0;
   out_3864885821223810652[43] = 0;
   out_3864885821223810652[44] = 1;
   out_3864885821223810652[45] = 0;
   out_3864885821223810652[46] = 0;
   out_3864885821223810652[47] = 0;
   out_3864885821223810652[48] = 0;
   out_3864885821223810652[49] = 0;
   out_3864885821223810652[50] = 0;
   out_3864885821223810652[51] = 0;
   out_3864885821223810652[52] = 0;
   out_3864885821223810652[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_8127511256674602047) {
  err_fun(nom_x, delta_x, out_8127511256674602047);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5107095548351917329) {
  inv_err_fun(nom_x, true_x, out_5107095548351917329);
}
void pose_H_mod_fun(double *state, double *out_3175867043675275376) {
  H_mod_fun(state, out_3175867043675275376);
}
void pose_f_fun(double *state, double dt, double *out_7692815298168450448) {
  f_fun(state,  dt, out_7692815298168450448);
}
void pose_F_fun(double *state, double dt, double *out_457781973646892814) {
  F_fun(state,  dt, out_457781973646892814);
}
void pose_h_4(double *state, double *unused, double *out_7719679765083807198) {
  h_4(state, unused, out_7719679765083807198);
}
void pose_H_4(double *state, double *unused, double *out_4300002347868694251) {
  H_4(state, unused, out_4300002347868694251);
}
void pose_h_10(double *state, double *unused, double *out_7754178543086830102) {
  h_10(state, unused, out_7754178543086830102);
}
void pose_H_10(double *state, double *unused, double *out_1957315753052684984) {
  H_10(state, unused, out_1957315753052684984);
}
void pose_h_13(double *state, double *unused, double *out_4572827431333514165) {
  h_13(state, unused, out_4572827431333514165);
}
void pose_H_13(double *state, double *unused, double *out_7512276173201027052) {
  H_13(state, unused, out_7512276173201027052);
}
void pose_h_14(double *state, double *unused, double *out_4650040141792924753) {
  h_14(state, unused, out_4650040141792924753);
}
void pose_H_14(double *state, double *unused, double *out_3864885821223810652) {
  H_14(state, unused, out_3864885821223810652);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
