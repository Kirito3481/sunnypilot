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
void err_fun(double *nom_x, double *delta_x, double *out_7672366790043666503) {
   out_7672366790043666503[0] = delta_x[0] + nom_x[0];
   out_7672366790043666503[1] = delta_x[1] + nom_x[1];
   out_7672366790043666503[2] = delta_x[2] + nom_x[2];
   out_7672366790043666503[3] = delta_x[3] + nom_x[3];
   out_7672366790043666503[4] = delta_x[4] + nom_x[4];
   out_7672366790043666503[5] = delta_x[5] + nom_x[5];
   out_7672366790043666503[6] = delta_x[6] + nom_x[6];
   out_7672366790043666503[7] = delta_x[7] + nom_x[7];
   out_7672366790043666503[8] = delta_x[8] + nom_x[8];
   out_7672366790043666503[9] = delta_x[9] + nom_x[9];
   out_7672366790043666503[10] = delta_x[10] + nom_x[10];
   out_7672366790043666503[11] = delta_x[11] + nom_x[11];
   out_7672366790043666503[12] = delta_x[12] + nom_x[12];
   out_7672366790043666503[13] = delta_x[13] + nom_x[13];
   out_7672366790043666503[14] = delta_x[14] + nom_x[14];
   out_7672366790043666503[15] = delta_x[15] + nom_x[15];
   out_7672366790043666503[16] = delta_x[16] + nom_x[16];
   out_7672366790043666503[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2185409732540784033) {
   out_2185409732540784033[0] = -nom_x[0] + true_x[0];
   out_2185409732540784033[1] = -nom_x[1] + true_x[1];
   out_2185409732540784033[2] = -nom_x[2] + true_x[2];
   out_2185409732540784033[3] = -nom_x[3] + true_x[3];
   out_2185409732540784033[4] = -nom_x[4] + true_x[4];
   out_2185409732540784033[5] = -nom_x[5] + true_x[5];
   out_2185409732540784033[6] = -nom_x[6] + true_x[6];
   out_2185409732540784033[7] = -nom_x[7] + true_x[7];
   out_2185409732540784033[8] = -nom_x[8] + true_x[8];
   out_2185409732540784033[9] = -nom_x[9] + true_x[9];
   out_2185409732540784033[10] = -nom_x[10] + true_x[10];
   out_2185409732540784033[11] = -nom_x[11] + true_x[11];
   out_2185409732540784033[12] = -nom_x[12] + true_x[12];
   out_2185409732540784033[13] = -nom_x[13] + true_x[13];
   out_2185409732540784033[14] = -nom_x[14] + true_x[14];
   out_2185409732540784033[15] = -nom_x[15] + true_x[15];
   out_2185409732540784033[16] = -nom_x[16] + true_x[16];
   out_2185409732540784033[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_179730613106585276) {
   out_179730613106585276[0] = 1.0;
   out_179730613106585276[1] = 0.0;
   out_179730613106585276[2] = 0.0;
   out_179730613106585276[3] = 0.0;
   out_179730613106585276[4] = 0.0;
   out_179730613106585276[5] = 0.0;
   out_179730613106585276[6] = 0.0;
   out_179730613106585276[7] = 0.0;
   out_179730613106585276[8] = 0.0;
   out_179730613106585276[9] = 0.0;
   out_179730613106585276[10] = 0.0;
   out_179730613106585276[11] = 0.0;
   out_179730613106585276[12] = 0.0;
   out_179730613106585276[13] = 0.0;
   out_179730613106585276[14] = 0.0;
   out_179730613106585276[15] = 0.0;
   out_179730613106585276[16] = 0.0;
   out_179730613106585276[17] = 0.0;
   out_179730613106585276[18] = 0.0;
   out_179730613106585276[19] = 1.0;
   out_179730613106585276[20] = 0.0;
   out_179730613106585276[21] = 0.0;
   out_179730613106585276[22] = 0.0;
   out_179730613106585276[23] = 0.0;
   out_179730613106585276[24] = 0.0;
   out_179730613106585276[25] = 0.0;
   out_179730613106585276[26] = 0.0;
   out_179730613106585276[27] = 0.0;
   out_179730613106585276[28] = 0.0;
   out_179730613106585276[29] = 0.0;
   out_179730613106585276[30] = 0.0;
   out_179730613106585276[31] = 0.0;
   out_179730613106585276[32] = 0.0;
   out_179730613106585276[33] = 0.0;
   out_179730613106585276[34] = 0.0;
   out_179730613106585276[35] = 0.0;
   out_179730613106585276[36] = 0.0;
   out_179730613106585276[37] = 0.0;
   out_179730613106585276[38] = 1.0;
   out_179730613106585276[39] = 0.0;
   out_179730613106585276[40] = 0.0;
   out_179730613106585276[41] = 0.0;
   out_179730613106585276[42] = 0.0;
   out_179730613106585276[43] = 0.0;
   out_179730613106585276[44] = 0.0;
   out_179730613106585276[45] = 0.0;
   out_179730613106585276[46] = 0.0;
   out_179730613106585276[47] = 0.0;
   out_179730613106585276[48] = 0.0;
   out_179730613106585276[49] = 0.0;
   out_179730613106585276[50] = 0.0;
   out_179730613106585276[51] = 0.0;
   out_179730613106585276[52] = 0.0;
   out_179730613106585276[53] = 0.0;
   out_179730613106585276[54] = 0.0;
   out_179730613106585276[55] = 0.0;
   out_179730613106585276[56] = 0.0;
   out_179730613106585276[57] = 1.0;
   out_179730613106585276[58] = 0.0;
   out_179730613106585276[59] = 0.0;
   out_179730613106585276[60] = 0.0;
   out_179730613106585276[61] = 0.0;
   out_179730613106585276[62] = 0.0;
   out_179730613106585276[63] = 0.0;
   out_179730613106585276[64] = 0.0;
   out_179730613106585276[65] = 0.0;
   out_179730613106585276[66] = 0.0;
   out_179730613106585276[67] = 0.0;
   out_179730613106585276[68] = 0.0;
   out_179730613106585276[69] = 0.0;
   out_179730613106585276[70] = 0.0;
   out_179730613106585276[71] = 0.0;
   out_179730613106585276[72] = 0.0;
   out_179730613106585276[73] = 0.0;
   out_179730613106585276[74] = 0.0;
   out_179730613106585276[75] = 0.0;
   out_179730613106585276[76] = 1.0;
   out_179730613106585276[77] = 0.0;
   out_179730613106585276[78] = 0.0;
   out_179730613106585276[79] = 0.0;
   out_179730613106585276[80] = 0.0;
   out_179730613106585276[81] = 0.0;
   out_179730613106585276[82] = 0.0;
   out_179730613106585276[83] = 0.0;
   out_179730613106585276[84] = 0.0;
   out_179730613106585276[85] = 0.0;
   out_179730613106585276[86] = 0.0;
   out_179730613106585276[87] = 0.0;
   out_179730613106585276[88] = 0.0;
   out_179730613106585276[89] = 0.0;
   out_179730613106585276[90] = 0.0;
   out_179730613106585276[91] = 0.0;
   out_179730613106585276[92] = 0.0;
   out_179730613106585276[93] = 0.0;
   out_179730613106585276[94] = 0.0;
   out_179730613106585276[95] = 1.0;
   out_179730613106585276[96] = 0.0;
   out_179730613106585276[97] = 0.0;
   out_179730613106585276[98] = 0.0;
   out_179730613106585276[99] = 0.0;
   out_179730613106585276[100] = 0.0;
   out_179730613106585276[101] = 0.0;
   out_179730613106585276[102] = 0.0;
   out_179730613106585276[103] = 0.0;
   out_179730613106585276[104] = 0.0;
   out_179730613106585276[105] = 0.0;
   out_179730613106585276[106] = 0.0;
   out_179730613106585276[107] = 0.0;
   out_179730613106585276[108] = 0.0;
   out_179730613106585276[109] = 0.0;
   out_179730613106585276[110] = 0.0;
   out_179730613106585276[111] = 0.0;
   out_179730613106585276[112] = 0.0;
   out_179730613106585276[113] = 0.0;
   out_179730613106585276[114] = 1.0;
   out_179730613106585276[115] = 0.0;
   out_179730613106585276[116] = 0.0;
   out_179730613106585276[117] = 0.0;
   out_179730613106585276[118] = 0.0;
   out_179730613106585276[119] = 0.0;
   out_179730613106585276[120] = 0.0;
   out_179730613106585276[121] = 0.0;
   out_179730613106585276[122] = 0.0;
   out_179730613106585276[123] = 0.0;
   out_179730613106585276[124] = 0.0;
   out_179730613106585276[125] = 0.0;
   out_179730613106585276[126] = 0.0;
   out_179730613106585276[127] = 0.0;
   out_179730613106585276[128] = 0.0;
   out_179730613106585276[129] = 0.0;
   out_179730613106585276[130] = 0.0;
   out_179730613106585276[131] = 0.0;
   out_179730613106585276[132] = 0.0;
   out_179730613106585276[133] = 1.0;
   out_179730613106585276[134] = 0.0;
   out_179730613106585276[135] = 0.0;
   out_179730613106585276[136] = 0.0;
   out_179730613106585276[137] = 0.0;
   out_179730613106585276[138] = 0.0;
   out_179730613106585276[139] = 0.0;
   out_179730613106585276[140] = 0.0;
   out_179730613106585276[141] = 0.0;
   out_179730613106585276[142] = 0.0;
   out_179730613106585276[143] = 0.0;
   out_179730613106585276[144] = 0.0;
   out_179730613106585276[145] = 0.0;
   out_179730613106585276[146] = 0.0;
   out_179730613106585276[147] = 0.0;
   out_179730613106585276[148] = 0.0;
   out_179730613106585276[149] = 0.0;
   out_179730613106585276[150] = 0.0;
   out_179730613106585276[151] = 0.0;
   out_179730613106585276[152] = 1.0;
   out_179730613106585276[153] = 0.0;
   out_179730613106585276[154] = 0.0;
   out_179730613106585276[155] = 0.0;
   out_179730613106585276[156] = 0.0;
   out_179730613106585276[157] = 0.0;
   out_179730613106585276[158] = 0.0;
   out_179730613106585276[159] = 0.0;
   out_179730613106585276[160] = 0.0;
   out_179730613106585276[161] = 0.0;
   out_179730613106585276[162] = 0.0;
   out_179730613106585276[163] = 0.0;
   out_179730613106585276[164] = 0.0;
   out_179730613106585276[165] = 0.0;
   out_179730613106585276[166] = 0.0;
   out_179730613106585276[167] = 0.0;
   out_179730613106585276[168] = 0.0;
   out_179730613106585276[169] = 0.0;
   out_179730613106585276[170] = 0.0;
   out_179730613106585276[171] = 1.0;
   out_179730613106585276[172] = 0.0;
   out_179730613106585276[173] = 0.0;
   out_179730613106585276[174] = 0.0;
   out_179730613106585276[175] = 0.0;
   out_179730613106585276[176] = 0.0;
   out_179730613106585276[177] = 0.0;
   out_179730613106585276[178] = 0.0;
   out_179730613106585276[179] = 0.0;
   out_179730613106585276[180] = 0.0;
   out_179730613106585276[181] = 0.0;
   out_179730613106585276[182] = 0.0;
   out_179730613106585276[183] = 0.0;
   out_179730613106585276[184] = 0.0;
   out_179730613106585276[185] = 0.0;
   out_179730613106585276[186] = 0.0;
   out_179730613106585276[187] = 0.0;
   out_179730613106585276[188] = 0.0;
   out_179730613106585276[189] = 0.0;
   out_179730613106585276[190] = 1.0;
   out_179730613106585276[191] = 0.0;
   out_179730613106585276[192] = 0.0;
   out_179730613106585276[193] = 0.0;
   out_179730613106585276[194] = 0.0;
   out_179730613106585276[195] = 0.0;
   out_179730613106585276[196] = 0.0;
   out_179730613106585276[197] = 0.0;
   out_179730613106585276[198] = 0.0;
   out_179730613106585276[199] = 0.0;
   out_179730613106585276[200] = 0.0;
   out_179730613106585276[201] = 0.0;
   out_179730613106585276[202] = 0.0;
   out_179730613106585276[203] = 0.0;
   out_179730613106585276[204] = 0.0;
   out_179730613106585276[205] = 0.0;
   out_179730613106585276[206] = 0.0;
   out_179730613106585276[207] = 0.0;
   out_179730613106585276[208] = 0.0;
   out_179730613106585276[209] = 1.0;
   out_179730613106585276[210] = 0.0;
   out_179730613106585276[211] = 0.0;
   out_179730613106585276[212] = 0.0;
   out_179730613106585276[213] = 0.0;
   out_179730613106585276[214] = 0.0;
   out_179730613106585276[215] = 0.0;
   out_179730613106585276[216] = 0.0;
   out_179730613106585276[217] = 0.0;
   out_179730613106585276[218] = 0.0;
   out_179730613106585276[219] = 0.0;
   out_179730613106585276[220] = 0.0;
   out_179730613106585276[221] = 0.0;
   out_179730613106585276[222] = 0.0;
   out_179730613106585276[223] = 0.0;
   out_179730613106585276[224] = 0.0;
   out_179730613106585276[225] = 0.0;
   out_179730613106585276[226] = 0.0;
   out_179730613106585276[227] = 0.0;
   out_179730613106585276[228] = 1.0;
   out_179730613106585276[229] = 0.0;
   out_179730613106585276[230] = 0.0;
   out_179730613106585276[231] = 0.0;
   out_179730613106585276[232] = 0.0;
   out_179730613106585276[233] = 0.0;
   out_179730613106585276[234] = 0.0;
   out_179730613106585276[235] = 0.0;
   out_179730613106585276[236] = 0.0;
   out_179730613106585276[237] = 0.0;
   out_179730613106585276[238] = 0.0;
   out_179730613106585276[239] = 0.0;
   out_179730613106585276[240] = 0.0;
   out_179730613106585276[241] = 0.0;
   out_179730613106585276[242] = 0.0;
   out_179730613106585276[243] = 0.0;
   out_179730613106585276[244] = 0.0;
   out_179730613106585276[245] = 0.0;
   out_179730613106585276[246] = 0.0;
   out_179730613106585276[247] = 1.0;
   out_179730613106585276[248] = 0.0;
   out_179730613106585276[249] = 0.0;
   out_179730613106585276[250] = 0.0;
   out_179730613106585276[251] = 0.0;
   out_179730613106585276[252] = 0.0;
   out_179730613106585276[253] = 0.0;
   out_179730613106585276[254] = 0.0;
   out_179730613106585276[255] = 0.0;
   out_179730613106585276[256] = 0.0;
   out_179730613106585276[257] = 0.0;
   out_179730613106585276[258] = 0.0;
   out_179730613106585276[259] = 0.0;
   out_179730613106585276[260] = 0.0;
   out_179730613106585276[261] = 0.0;
   out_179730613106585276[262] = 0.0;
   out_179730613106585276[263] = 0.0;
   out_179730613106585276[264] = 0.0;
   out_179730613106585276[265] = 0.0;
   out_179730613106585276[266] = 1.0;
   out_179730613106585276[267] = 0.0;
   out_179730613106585276[268] = 0.0;
   out_179730613106585276[269] = 0.0;
   out_179730613106585276[270] = 0.0;
   out_179730613106585276[271] = 0.0;
   out_179730613106585276[272] = 0.0;
   out_179730613106585276[273] = 0.0;
   out_179730613106585276[274] = 0.0;
   out_179730613106585276[275] = 0.0;
   out_179730613106585276[276] = 0.0;
   out_179730613106585276[277] = 0.0;
   out_179730613106585276[278] = 0.0;
   out_179730613106585276[279] = 0.0;
   out_179730613106585276[280] = 0.0;
   out_179730613106585276[281] = 0.0;
   out_179730613106585276[282] = 0.0;
   out_179730613106585276[283] = 0.0;
   out_179730613106585276[284] = 0.0;
   out_179730613106585276[285] = 1.0;
   out_179730613106585276[286] = 0.0;
   out_179730613106585276[287] = 0.0;
   out_179730613106585276[288] = 0.0;
   out_179730613106585276[289] = 0.0;
   out_179730613106585276[290] = 0.0;
   out_179730613106585276[291] = 0.0;
   out_179730613106585276[292] = 0.0;
   out_179730613106585276[293] = 0.0;
   out_179730613106585276[294] = 0.0;
   out_179730613106585276[295] = 0.0;
   out_179730613106585276[296] = 0.0;
   out_179730613106585276[297] = 0.0;
   out_179730613106585276[298] = 0.0;
   out_179730613106585276[299] = 0.0;
   out_179730613106585276[300] = 0.0;
   out_179730613106585276[301] = 0.0;
   out_179730613106585276[302] = 0.0;
   out_179730613106585276[303] = 0.0;
   out_179730613106585276[304] = 1.0;
   out_179730613106585276[305] = 0.0;
   out_179730613106585276[306] = 0.0;
   out_179730613106585276[307] = 0.0;
   out_179730613106585276[308] = 0.0;
   out_179730613106585276[309] = 0.0;
   out_179730613106585276[310] = 0.0;
   out_179730613106585276[311] = 0.0;
   out_179730613106585276[312] = 0.0;
   out_179730613106585276[313] = 0.0;
   out_179730613106585276[314] = 0.0;
   out_179730613106585276[315] = 0.0;
   out_179730613106585276[316] = 0.0;
   out_179730613106585276[317] = 0.0;
   out_179730613106585276[318] = 0.0;
   out_179730613106585276[319] = 0.0;
   out_179730613106585276[320] = 0.0;
   out_179730613106585276[321] = 0.0;
   out_179730613106585276[322] = 0.0;
   out_179730613106585276[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5882965317321286560) {
   out_5882965317321286560[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5882965317321286560[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5882965317321286560[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5882965317321286560[3] = dt*state[12] + state[3];
   out_5882965317321286560[4] = dt*state[13] + state[4];
   out_5882965317321286560[5] = dt*state[14] + state[5];
   out_5882965317321286560[6] = state[6];
   out_5882965317321286560[7] = state[7];
   out_5882965317321286560[8] = state[8];
   out_5882965317321286560[9] = state[9];
   out_5882965317321286560[10] = state[10];
   out_5882965317321286560[11] = state[11];
   out_5882965317321286560[12] = state[12];
   out_5882965317321286560[13] = state[13];
   out_5882965317321286560[14] = state[14];
   out_5882965317321286560[15] = state[15];
   out_5882965317321286560[16] = state[16];
   out_5882965317321286560[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6562169282122226148) {
   out_6562169282122226148[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6562169282122226148[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6562169282122226148[2] = 0;
   out_6562169282122226148[3] = 0;
   out_6562169282122226148[4] = 0;
   out_6562169282122226148[5] = 0;
   out_6562169282122226148[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6562169282122226148[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6562169282122226148[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6562169282122226148[9] = 0;
   out_6562169282122226148[10] = 0;
   out_6562169282122226148[11] = 0;
   out_6562169282122226148[12] = 0;
   out_6562169282122226148[13] = 0;
   out_6562169282122226148[14] = 0;
   out_6562169282122226148[15] = 0;
   out_6562169282122226148[16] = 0;
   out_6562169282122226148[17] = 0;
   out_6562169282122226148[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6562169282122226148[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6562169282122226148[20] = 0;
   out_6562169282122226148[21] = 0;
   out_6562169282122226148[22] = 0;
   out_6562169282122226148[23] = 0;
   out_6562169282122226148[24] = 0;
   out_6562169282122226148[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6562169282122226148[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6562169282122226148[27] = 0;
   out_6562169282122226148[28] = 0;
   out_6562169282122226148[29] = 0;
   out_6562169282122226148[30] = 0;
   out_6562169282122226148[31] = 0;
   out_6562169282122226148[32] = 0;
   out_6562169282122226148[33] = 0;
   out_6562169282122226148[34] = 0;
   out_6562169282122226148[35] = 0;
   out_6562169282122226148[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6562169282122226148[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6562169282122226148[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6562169282122226148[39] = 0;
   out_6562169282122226148[40] = 0;
   out_6562169282122226148[41] = 0;
   out_6562169282122226148[42] = 0;
   out_6562169282122226148[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6562169282122226148[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6562169282122226148[45] = 0;
   out_6562169282122226148[46] = 0;
   out_6562169282122226148[47] = 0;
   out_6562169282122226148[48] = 0;
   out_6562169282122226148[49] = 0;
   out_6562169282122226148[50] = 0;
   out_6562169282122226148[51] = 0;
   out_6562169282122226148[52] = 0;
   out_6562169282122226148[53] = 0;
   out_6562169282122226148[54] = 0;
   out_6562169282122226148[55] = 0;
   out_6562169282122226148[56] = 0;
   out_6562169282122226148[57] = 1;
   out_6562169282122226148[58] = 0;
   out_6562169282122226148[59] = 0;
   out_6562169282122226148[60] = 0;
   out_6562169282122226148[61] = 0;
   out_6562169282122226148[62] = 0;
   out_6562169282122226148[63] = 0;
   out_6562169282122226148[64] = 0;
   out_6562169282122226148[65] = 0;
   out_6562169282122226148[66] = dt;
   out_6562169282122226148[67] = 0;
   out_6562169282122226148[68] = 0;
   out_6562169282122226148[69] = 0;
   out_6562169282122226148[70] = 0;
   out_6562169282122226148[71] = 0;
   out_6562169282122226148[72] = 0;
   out_6562169282122226148[73] = 0;
   out_6562169282122226148[74] = 0;
   out_6562169282122226148[75] = 0;
   out_6562169282122226148[76] = 1;
   out_6562169282122226148[77] = 0;
   out_6562169282122226148[78] = 0;
   out_6562169282122226148[79] = 0;
   out_6562169282122226148[80] = 0;
   out_6562169282122226148[81] = 0;
   out_6562169282122226148[82] = 0;
   out_6562169282122226148[83] = 0;
   out_6562169282122226148[84] = 0;
   out_6562169282122226148[85] = dt;
   out_6562169282122226148[86] = 0;
   out_6562169282122226148[87] = 0;
   out_6562169282122226148[88] = 0;
   out_6562169282122226148[89] = 0;
   out_6562169282122226148[90] = 0;
   out_6562169282122226148[91] = 0;
   out_6562169282122226148[92] = 0;
   out_6562169282122226148[93] = 0;
   out_6562169282122226148[94] = 0;
   out_6562169282122226148[95] = 1;
   out_6562169282122226148[96] = 0;
   out_6562169282122226148[97] = 0;
   out_6562169282122226148[98] = 0;
   out_6562169282122226148[99] = 0;
   out_6562169282122226148[100] = 0;
   out_6562169282122226148[101] = 0;
   out_6562169282122226148[102] = 0;
   out_6562169282122226148[103] = 0;
   out_6562169282122226148[104] = dt;
   out_6562169282122226148[105] = 0;
   out_6562169282122226148[106] = 0;
   out_6562169282122226148[107] = 0;
   out_6562169282122226148[108] = 0;
   out_6562169282122226148[109] = 0;
   out_6562169282122226148[110] = 0;
   out_6562169282122226148[111] = 0;
   out_6562169282122226148[112] = 0;
   out_6562169282122226148[113] = 0;
   out_6562169282122226148[114] = 1;
   out_6562169282122226148[115] = 0;
   out_6562169282122226148[116] = 0;
   out_6562169282122226148[117] = 0;
   out_6562169282122226148[118] = 0;
   out_6562169282122226148[119] = 0;
   out_6562169282122226148[120] = 0;
   out_6562169282122226148[121] = 0;
   out_6562169282122226148[122] = 0;
   out_6562169282122226148[123] = 0;
   out_6562169282122226148[124] = 0;
   out_6562169282122226148[125] = 0;
   out_6562169282122226148[126] = 0;
   out_6562169282122226148[127] = 0;
   out_6562169282122226148[128] = 0;
   out_6562169282122226148[129] = 0;
   out_6562169282122226148[130] = 0;
   out_6562169282122226148[131] = 0;
   out_6562169282122226148[132] = 0;
   out_6562169282122226148[133] = 1;
   out_6562169282122226148[134] = 0;
   out_6562169282122226148[135] = 0;
   out_6562169282122226148[136] = 0;
   out_6562169282122226148[137] = 0;
   out_6562169282122226148[138] = 0;
   out_6562169282122226148[139] = 0;
   out_6562169282122226148[140] = 0;
   out_6562169282122226148[141] = 0;
   out_6562169282122226148[142] = 0;
   out_6562169282122226148[143] = 0;
   out_6562169282122226148[144] = 0;
   out_6562169282122226148[145] = 0;
   out_6562169282122226148[146] = 0;
   out_6562169282122226148[147] = 0;
   out_6562169282122226148[148] = 0;
   out_6562169282122226148[149] = 0;
   out_6562169282122226148[150] = 0;
   out_6562169282122226148[151] = 0;
   out_6562169282122226148[152] = 1;
   out_6562169282122226148[153] = 0;
   out_6562169282122226148[154] = 0;
   out_6562169282122226148[155] = 0;
   out_6562169282122226148[156] = 0;
   out_6562169282122226148[157] = 0;
   out_6562169282122226148[158] = 0;
   out_6562169282122226148[159] = 0;
   out_6562169282122226148[160] = 0;
   out_6562169282122226148[161] = 0;
   out_6562169282122226148[162] = 0;
   out_6562169282122226148[163] = 0;
   out_6562169282122226148[164] = 0;
   out_6562169282122226148[165] = 0;
   out_6562169282122226148[166] = 0;
   out_6562169282122226148[167] = 0;
   out_6562169282122226148[168] = 0;
   out_6562169282122226148[169] = 0;
   out_6562169282122226148[170] = 0;
   out_6562169282122226148[171] = 1;
   out_6562169282122226148[172] = 0;
   out_6562169282122226148[173] = 0;
   out_6562169282122226148[174] = 0;
   out_6562169282122226148[175] = 0;
   out_6562169282122226148[176] = 0;
   out_6562169282122226148[177] = 0;
   out_6562169282122226148[178] = 0;
   out_6562169282122226148[179] = 0;
   out_6562169282122226148[180] = 0;
   out_6562169282122226148[181] = 0;
   out_6562169282122226148[182] = 0;
   out_6562169282122226148[183] = 0;
   out_6562169282122226148[184] = 0;
   out_6562169282122226148[185] = 0;
   out_6562169282122226148[186] = 0;
   out_6562169282122226148[187] = 0;
   out_6562169282122226148[188] = 0;
   out_6562169282122226148[189] = 0;
   out_6562169282122226148[190] = 1;
   out_6562169282122226148[191] = 0;
   out_6562169282122226148[192] = 0;
   out_6562169282122226148[193] = 0;
   out_6562169282122226148[194] = 0;
   out_6562169282122226148[195] = 0;
   out_6562169282122226148[196] = 0;
   out_6562169282122226148[197] = 0;
   out_6562169282122226148[198] = 0;
   out_6562169282122226148[199] = 0;
   out_6562169282122226148[200] = 0;
   out_6562169282122226148[201] = 0;
   out_6562169282122226148[202] = 0;
   out_6562169282122226148[203] = 0;
   out_6562169282122226148[204] = 0;
   out_6562169282122226148[205] = 0;
   out_6562169282122226148[206] = 0;
   out_6562169282122226148[207] = 0;
   out_6562169282122226148[208] = 0;
   out_6562169282122226148[209] = 1;
   out_6562169282122226148[210] = 0;
   out_6562169282122226148[211] = 0;
   out_6562169282122226148[212] = 0;
   out_6562169282122226148[213] = 0;
   out_6562169282122226148[214] = 0;
   out_6562169282122226148[215] = 0;
   out_6562169282122226148[216] = 0;
   out_6562169282122226148[217] = 0;
   out_6562169282122226148[218] = 0;
   out_6562169282122226148[219] = 0;
   out_6562169282122226148[220] = 0;
   out_6562169282122226148[221] = 0;
   out_6562169282122226148[222] = 0;
   out_6562169282122226148[223] = 0;
   out_6562169282122226148[224] = 0;
   out_6562169282122226148[225] = 0;
   out_6562169282122226148[226] = 0;
   out_6562169282122226148[227] = 0;
   out_6562169282122226148[228] = 1;
   out_6562169282122226148[229] = 0;
   out_6562169282122226148[230] = 0;
   out_6562169282122226148[231] = 0;
   out_6562169282122226148[232] = 0;
   out_6562169282122226148[233] = 0;
   out_6562169282122226148[234] = 0;
   out_6562169282122226148[235] = 0;
   out_6562169282122226148[236] = 0;
   out_6562169282122226148[237] = 0;
   out_6562169282122226148[238] = 0;
   out_6562169282122226148[239] = 0;
   out_6562169282122226148[240] = 0;
   out_6562169282122226148[241] = 0;
   out_6562169282122226148[242] = 0;
   out_6562169282122226148[243] = 0;
   out_6562169282122226148[244] = 0;
   out_6562169282122226148[245] = 0;
   out_6562169282122226148[246] = 0;
   out_6562169282122226148[247] = 1;
   out_6562169282122226148[248] = 0;
   out_6562169282122226148[249] = 0;
   out_6562169282122226148[250] = 0;
   out_6562169282122226148[251] = 0;
   out_6562169282122226148[252] = 0;
   out_6562169282122226148[253] = 0;
   out_6562169282122226148[254] = 0;
   out_6562169282122226148[255] = 0;
   out_6562169282122226148[256] = 0;
   out_6562169282122226148[257] = 0;
   out_6562169282122226148[258] = 0;
   out_6562169282122226148[259] = 0;
   out_6562169282122226148[260] = 0;
   out_6562169282122226148[261] = 0;
   out_6562169282122226148[262] = 0;
   out_6562169282122226148[263] = 0;
   out_6562169282122226148[264] = 0;
   out_6562169282122226148[265] = 0;
   out_6562169282122226148[266] = 1;
   out_6562169282122226148[267] = 0;
   out_6562169282122226148[268] = 0;
   out_6562169282122226148[269] = 0;
   out_6562169282122226148[270] = 0;
   out_6562169282122226148[271] = 0;
   out_6562169282122226148[272] = 0;
   out_6562169282122226148[273] = 0;
   out_6562169282122226148[274] = 0;
   out_6562169282122226148[275] = 0;
   out_6562169282122226148[276] = 0;
   out_6562169282122226148[277] = 0;
   out_6562169282122226148[278] = 0;
   out_6562169282122226148[279] = 0;
   out_6562169282122226148[280] = 0;
   out_6562169282122226148[281] = 0;
   out_6562169282122226148[282] = 0;
   out_6562169282122226148[283] = 0;
   out_6562169282122226148[284] = 0;
   out_6562169282122226148[285] = 1;
   out_6562169282122226148[286] = 0;
   out_6562169282122226148[287] = 0;
   out_6562169282122226148[288] = 0;
   out_6562169282122226148[289] = 0;
   out_6562169282122226148[290] = 0;
   out_6562169282122226148[291] = 0;
   out_6562169282122226148[292] = 0;
   out_6562169282122226148[293] = 0;
   out_6562169282122226148[294] = 0;
   out_6562169282122226148[295] = 0;
   out_6562169282122226148[296] = 0;
   out_6562169282122226148[297] = 0;
   out_6562169282122226148[298] = 0;
   out_6562169282122226148[299] = 0;
   out_6562169282122226148[300] = 0;
   out_6562169282122226148[301] = 0;
   out_6562169282122226148[302] = 0;
   out_6562169282122226148[303] = 0;
   out_6562169282122226148[304] = 1;
   out_6562169282122226148[305] = 0;
   out_6562169282122226148[306] = 0;
   out_6562169282122226148[307] = 0;
   out_6562169282122226148[308] = 0;
   out_6562169282122226148[309] = 0;
   out_6562169282122226148[310] = 0;
   out_6562169282122226148[311] = 0;
   out_6562169282122226148[312] = 0;
   out_6562169282122226148[313] = 0;
   out_6562169282122226148[314] = 0;
   out_6562169282122226148[315] = 0;
   out_6562169282122226148[316] = 0;
   out_6562169282122226148[317] = 0;
   out_6562169282122226148[318] = 0;
   out_6562169282122226148[319] = 0;
   out_6562169282122226148[320] = 0;
   out_6562169282122226148[321] = 0;
   out_6562169282122226148[322] = 0;
   out_6562169282122226148[323] = 1;
}
void h_4(double *state, double *unused, double *out_2837335754585135963) {
   out_2837335754585135963[0] = state[6] + state[9];
   out_2837335754585135963[1] = state[7] + state[10];
   out_2837335754585135963[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_933891615161297883) {
   out_933891615161297883[0] = 0;
   out_933891615161297883[1] = 0;
   out_933891615161297883[2] = 0;
   out_933891615161297883[3] = 0;
   out_933891615161297883[4] = 0;
   out_933891615161297883[5] = 0;
   out_933891615161297883[6] = 1;
   out_933891615161297883[7] = 0;
   out_933891615161297883[8] = 0;
   out_933891615161297883[9] = 1;
   out_933891615161297883[10] = 0;
   out_933891615161297883[11] = 0;
   out_933891615161297883[12] = 0;
   out_933891615161297883[13] = 0;
   out_933891615161297883[14] = 0;
   out_933891615161297883[15] = 0;
   out_933891615161297883[16] = 0;
   out_933891615161297883[17] = 0;
   out_933891615161297883[18] = 0;
   out_933891615161297883[19] = 0;
   out_933891615161297883[20] = 0;
   out_933891615161297883[21] = 0;
   out_933891615161297883[22] = 0;
   out_933891615161297883[23] = 0;
   out_933891615161297883[24] = 0;
   out_933891615161297883[25] = 1;
   out_933891615161297883[26] = 0;
   out_933891615161297883[27] = 0;
   out_933891615161297883[28] = 1;
   out_933891615161297883[29] = 0;
   out_933891615161297883[30] = 0;
   out_933891615161297883[31] = 0;
   out_933891615161297883[32] = 0;
   out_933891615161297883[33] = 0;
   out_933891615161297883[34] = 0;
   out_933891615161297883[35] = 0;
   out_933891615161297883[36] = 0;
   out_933891615161297883[37] = 0;
   out_933891615161297883[38] = 0;
   out_933891615161297883[39] = 0;
   out_933891615161297883[40] = 0;
   out_933891615161297883[41] = 0;
   out_933891615161297883[42] = 0;
   out_933891615161297883[43] = 0;
   out_933891615161297883[44] = 1;
   out_933891615161297883[45] = 0;
   out_933891615161297883[46] = 0;
   out_933891615161297883[47] = 1;
   out_933891615161297883[48] = 0;
   out_933891615161297883[49] = 0;
   out_933891615161297883[50] = 0;
   out_933891615161297883[51] = 0;
   out_933891615161297883[52] = 0;
   out_933891615161297883[53] = 0;
}
void h_10(double *state, double *unused, double *out_3081275224844763543) {
   out_3081275224844763543[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3081275224844763543[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3081275224844763543[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7100979191860680953) {
   out_7100979191860680953[0] = 0;
   out_7100979191860680953[1] = 9.8100000000000005*cos(state[1]);
   out_7100979191860680953[2] = 0;
   out_7100979191860680953[3] = 0;
   out_7100979191860680953[4] = -state[8];
   out_7100979191860680953[5] = state[7];
   out_7100979191860680953[6] = 0;
   out_7100979191860680953[7] = state[5];
   out_7100979191860680953[8] = -state[4];
   out_7100979191860680953[9] = 0;
   out_7100979191860680953[10] = 0;
   out_7100979191860680953[11] = 0;
   out_7100979191860680953[12] = 1;
   out_7100979191860680953[13] = 0;
   out_7100979191860680953[14] = 0;
   out_7100979191860680953[15] = 1;
   out_7100979191860680953[16] = 0;
   out_7100979191860680953[17] = 0;
   out_7100979191860680953[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7100979191860680953[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7100979191860680953[20] = 0;
   out_7100979191860680953[21] = state[8];
   out_7100979191860680953[22] = 0;
   out_7100979191860680953[23] = -state[6];
   out_7100979191860680953[24] = -state[5];
   out_7100979191860680953[25] = 0;
   out_7100979191860680953[26] = state[3];
   out_7100979191860680953[27] = 0;
   out_7100979191860680953[28] = 0;
   out_7100979191860680953[29] = 0;
   out_7100979191860680953[30] = 0;
   out_7100979191860680953[31] = 1;
   out_7100979191860680953[32] = 0;
   out_7100979191860680953[33] = 0;
   out_7100979191860680953[34] = 1;
   out_7100979191860680953[35] = 0;
   out_7100979191860680953[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7100979191860680953[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7100979191860680953[38] = 0;
   out_7100979191860680953[39] = -state[7];
   out_7100979191860680953[40] = state[6];
   out_7100979191860680953[41] = 0;
   out_7100979191860680953[42] = state[4];
   out_7100979191860680953[43] = -state[3];
   out_7100979191860680953[44] = 0;
   out_7100979191860680953[45] = 0;
   out_7100979191860680953[46] = 0;
   out_7100979191860680953[47] = 0;
   out_7100979191860680953[48] = 0;
   out_7100979191860680953[49] = 0;
   out_7100979191860680953[50] = 1;
   out_7100979191860680953[51] = 0;
   out_7100979191860680953[52] = 0;
   out_7100979191860680953[53] = 1;
}
void h_13(double *state, double *unused, double *out_2098452230746712340) {
   out_2098452230746712340[0] = state[3];
   out_2098452230746712340[1] = state[4];
   out_2098452230746712340[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4146165440493630684) {
   out_4146165440493630684[0] = 0;
   out_4146165440493630684[1] = 0;
   out_4146165440493630684[2] = 0;
   out_4146165440493630684[3] = 1;
   out_4146165440493630684[4] = 0;
   out_4146165440493630684[5] = 0;
   out_4146165440493630684[6] = 0;
   out_4146165440493630684[7] = 0;
   out_4146165440493630684[8] = 0;
   out_4146165440493630684[9] = 0;
   out_4146165440493630684[10] = 0;
   out_4146165440493630684[11] = 0;
   out_4146165440493630684[12] = 0;
   out_4146165440493630684[13] = 0;
   out_4146165440493630684[14] = 0;
   out_4146165440493630684[15] = 0;
   out_4146165440493630684[16] = 0;
   out_4146165440493630684[17] = 0;
   out_4146165440493630684[18] = 0;
   out_4146165440493630684[19] = 0;
   out_4146165440493630684[20] = 0;
   out_4146165440493630684[21] = 0;
   out_4146165440493630684[22] = 1;
   out_4146165440493630684[23] = 0;
   out_4146165440493630684[24] = 0;
   out_4146165440493630684[25] = 0;
   out_4146165440493630684[26] = 0;
   out_4146165440493630684[27] = 0;
   out_4146165440493630684[28] = 0;
   out_4146165440493630684[29] = 0;
   out_4146165440493630684[30] = 0;
   out_4146165440493630684[31] = 0;
   out_4146165440493630684[32] = 0;
   out_4146165440493630684[33] = 0;
   out_4146165440493630684[34] = 0;
   out_4146165440493630684[35] = 0;
   out_4146165440493630684[36] = 0;
   out_4146165440493630684[37] = 0;
   out_4146165440493630684[38] = 0;
   out_4146165440493630684[39] = 0;
   out_4146165440493630684[40] = 0;
   out_4146165440493630684[41] = 1;
   out_4146165440493630684[42] = 0;
   out_4146165440493630684[43] = 0;
   out_4146165440493630684[44] = 0;
   out_4146165440493630684[45] = 0;
   out_4146165440493630684[46] = 0;
   out_4146165440493630684[47] = 0;
   out_4146165440493630684[48] = 0;
   out_4146165440493630684[49] = 0;
   out_4146165440493630684[50] = 0;
   out_4146165440493630684[51] = 0;
   out_4146165440493630684[52] = 0;
   out_4146165440493630684[53] = 0;
}
void h_14(double *state, double *unused, double *out_6004640495045570123) {
   out_6004640495045570123[0] = state[6];
   out_6004640495045570123[1] = state[7];
   out_6004640495045570123[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4897132471500782412) {
   out_4897132471500782412[0] = 0;
   out_4897132471500782412[1] = 0;
   out_4897132471500782412[2] = 0;
   out_4897132471500782412[3] = 0;
   out_4897132471500782412[4] = 0;
   out_4897132471500782412[5] = 0;
   out_4897132471500782412[6] = 1;
   out_4897132471500782412[7] = 0;
   out_4897132471500782412[8] = 0;
   out_4897132471500782412[9] = 0;
   out_4897132471500782412[10] = 0;
   out_4897132471500782412[11] = 0;
   out_4897132471500782412[12] = 0;
   out_4897132471500782412[13] = 0;
   out_4897132471500782412[14] = 0;
   out_4897132471500782412[15] = 0;
   out_4897132471500782412[16] = 0;
   out_4897132471500782412[17] = 0;
   out_4897132471500782412[18] = 0;
   out_4897132471500782412[19] = 0;
   out_4897132471500782412[20] = 0;
   out_4897132471500782412[21] = 0;
   out_4897132471500782412[22] = 0;
   out_4897132471500782412[23] = 0;
   out_4897132471500782412[24] = 0;
   out_4897132471500782412[25] = 1;
   out_4897132471500782412[26] = 0;
   out_4897132471500782412[27] = 0;
   out_4897132471500782412[28] = 0;
   out_4897132471500782412[29] = 0;
   out_4897132471500782412[30] = 0;
   out_4897132471500782412[31] = 0;
   out_4897132471500782412[32] = 0;
   out_4897132471500782412[33] = 0;
   out_4897132471500782412[34] = 0;
   out_4897132471500782412[35] = 0;
   out_4897132471500782412[36] = 0;
   out_4897132471500782412[37] = 0;
   out_4897132471500782412[38] = 0;
   out_4897132471500782412[39] = 0;
   out_4897132471500782412[40] = 0;
   out_4897132471500782412[41] = 0;
   out_4897132471500782412[42] = 0;
   out_4897132471500782412[43] = 0;
   out_4897132471500782412[44] = 1;
   out_4897132471500782412[45] = 0;
   out_4897132471500782412[46] = 0;
   out_4897132471500782412[47] = 0;
   out_4897132471500782412[48] = 0;
   out_4897132471500782412[49] = 0;
   out_4897132471500782412[50] = 0;
   out_4897132471500782412[51] = 0;
   out_4897132471500782412[52] = 0;
   out_4897132471500782412[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7672366790043666503) {
  err_fun(nom_x, delta_x, out_7672366790043666503);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2185409732540784033) {
  inv_err_fun(nom_x, true_x, out_2185409732540784033);
}
void pose_H_mod_fun(double *state, double *out_179730613106585276) {
  H_mod_fun(state, out_179730613106585276);
}
void pose_f_fun(double *state, double dt, double *out_5882965317321286560) {
  f_fun(state,  dt, out_5882965317321286560);
}
void pose_F_fun(double *state, double dt, double *out_6562169282122226148) {
  F_fun(state,  dt, out_6562169282122226148);
}
void pose_h_4(double *state, double *unused, double *out_2837335754585135963) {
  h_4(state, unused, out_2837335754585135963);
}
void pose_H_4(double *state, double *unused, double *out_933891615161297883) {
  H_4(state, unused, out_933891615161297883);
}
void pose_h_10(double *state, double *unused, double *out_3081275224844763543) {
  h_10(state, unused, out_3081275224844763543);
}
void pose_H_10(double *state, double *unused, double *out_7100979191860680953) {
  H_10(state, unused, out_7100979191860680953);
}
void pose_h_13(double *state, double *unused, double *out_2098452230746712340) {
  h_13(state, unused, out_2098452230746712340);
}
void pose_H_13(double *state, double *unused, double *out_4146165440493630684) {
  H_13(state, unused, out_4146165440493630684);
}
void pose_h_14(double *state, double *unused, double *out_6004640495045570123) {
  h_14(state, unused, out_6004640495045570123);
}
void pose_H_14(double *state, double *unused, double *out_4897132471500782412) {
  H_14(state, unused, out_4897132471500782412);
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
