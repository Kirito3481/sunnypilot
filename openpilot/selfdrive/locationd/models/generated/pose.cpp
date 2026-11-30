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
void err_fun(double *nom_x, double *delta_x, double *out_2333194333489735900) {
   out_2333194333489735900[0] = delta_x[0] + nom_x[0];
   out_2333194333489735900[1] = delta_x[1] + nom_x[1];
   out_2333194333489735900[2] = delta_x[2] + nom_x[2];
   out_2333194333489735900[3] = delta_x[3] + nom_x[3];
   out_2333194333489735900[4] = delta_x[4] + nom_x[4];
   out_2333194333489735900[5] = delta_x[5] + nom_x[5];
   out_2333194333489735900[6] = delta_x[6] + nom_x[6];
   out_2333194333489735900[7] = delta_x[7] + nom_x[7];
   out_2333194333489735900[8] = delta_x[8] + nom_x[8];
   out_2333194333489735900[9] = delta_x[9] + nom_x[9];
   out_2333194333489735900[10] = delta_x[10] + nom_x[10];
   out_2333194333489735900[11] = delta_x[11] + nom_x[11];
   out_2333194333489735900[12] = delta_x[12] + nom_x[12];
   out_2333194333489735900[13] = delta_x[13] + nom_x[13];
   out_2333194333489735900[14] = delta_x[14] + nom_x[14];
   out_2333194333489735900[15] = delta_x[15] + nom_x[15];
   out_2333194333489735900[16] = delta_x[16] + nom_x[16];
   out_2333194333489735900[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1966546608015729088) {
   out_1966546608015729088[0] = -nom_x[0] + true_x[0];
   out_1966546608015729088[1] = -nom_x[1] + true_x[1];
   out_1966546608015729088[2] = -nom_x[2] + true_x[2];
   out_1966546608015729088[3] = -nom_x[3] + true_x[3];
   out_1966546608015729088[4] = -nom_x[4] + true_x[4];
   out_1966546608015729088[5] = -nom_x[5] + true_x[5];
   out_1966546608015729088[6] = -nom_x[6] + true_x[6];
   out_1966546608015729088[7] = -nom_x[7] + true_x[7];
   out_1966546608015729088[8] = -nom_x[8] + true_x[8];
   out_1966546608015729088[9] = -nom_x[9] + true_x[9];
   out_1966546608015729088[10] = -nom_x[10] + true_x[10];
   out_1966546608015729088[11] = -nom_x[11] + true_x[11];
   out_1966546608015729088[12] = -nom_x[12] + true_x[12];
   out_1966546608015729088[13] = -nom_x[13] + true_x[13];
   out_1966546608015729088[14] = -nom_x[14] + true_x[14];
   out_1966546608015729088[15] = -nom_x[15] + true_x[15];
   out_1966546608015729088[16] = -nom_x[16] + true_x[16];
   out_1966546608015729088[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_481286958330135393) {
   out_481286958330135393[0] = 1.0;
   out_481286958330135393[1] = 0.0;
   out_481286958330135393[2] = 0.0;
   out_481286958330135393[3] = 0.0;
   out_481286958330135393[4] = 0.0;
   out_481286958330135393[5] = 0.0;
   out_481286958330135393[6] = 0.0;
   out_481286958330135393[7] = 0.0;
   out_481286958330135393[8] = 0.0;
   out_481286958330135393[9] = 0.0;
   out_481286958330135393[10] = 0.0;
   out_481286958330135393[11] = 0.0;
   out_481286958330135393[12] = 0.0;
   out_481286958330135393[13] = 0.0;
   out_481286958330135393[14] = 0.0;
   out_481286958330135393[15] = 0.0;
   out_481286958330135393[16] = 0.0;
   out_481286958330135393[17] = 0.0;
   out_481286958330135393[18] = 0.0;
   out_481286958330135393[19] = 1.0;
   out_481286958330135393[20] = 0.0;
   out_481286958330135393[21] = 0.0;
   out_481286958330135393[22] = 0.0;
   out_481286958330135393[23] = 0.0;
   out_481286958330135393[24] = 0.0;
   out_481286958330135393[25] = 0.0;
   out_481286958330135393[26] = 0.0;
   out_481286958330135393[27] = 0.0;
   out_481286958330135393[28] = 0.0;
   out_481286958330135393[29] = 0.0;
   out_481286958330135393[30] = 0.0;
   out_481286958330135393[31] = 0.0;
   out_481286958330135393[32] = 0.0;
   out_481286958330135393[33] = 0.0;
   out_481286958330135393[34] = 0.0;
   out_481286958330135393[35] = 0.0;
   out_481286958330135393[36] = 0.0;
   out_481286958330135393[37] = 0.0;
   out_481286958330135393[38] = 1.0;
   out_481286958330135393[39] = 0.0;
   out_481286958330135393[40] = 0.0;
   out_481286958330135393[41] = 0.0;
   out_481286958330135393[42] = 0.0;
   out_481286958330135393[43] = 0.0;
   out_481286958330135393[44] = 0.0;
   out_481286958330135393[45] = 0.0;
   out_481286958330135393[46] = 0.0;
   out_481286958330135393[47] = 0.0;
   out_481286958330135393[48] = 0.0;
   out_481286958330135393[49] = 0.0;
   out_481286958330135393[50] = 0.0;
   out_481286958330135393[51] = 0.0;
   out_481286958330135393[52] = 0.0;
   out_481286958330135393[53] = 0.0;
   out_481286958330135393[54] = 0.0;
   out_481286958330135393[55] = 0.0;
   out_481286958330135393[56] = 0.0;
   out_481286958330135393[57] = 1.0;
   out_481286958330135393[58] = 0.0;
   out_481286958330135393[59] = 0.0;
   out_481286958330135393[60] = 0.0;
   out_481286958330135393[61] = 0.0;
   out_481286958330135393[62] = 0.0;
   out_481286958330135393[63] = 0.0;
   out_481286958330135393[64] = 0.0;
   out_481286958330135393[65] = 0.0;
   out_481286958330135393[66] = 0.0;
   out_481286958330135393[67] = 0.0;
   out_481286958330135393[68] = 0.0;
   out_481286958330135393[69] = 0.0;
   out_481286958330135393[70] = 0.0;
   out_481286958330135393[71] = 0.0;
   out_481286958330135393[72] = 0.0;
   out_481286958330135393[73] = 0.0;
   out_481286958330135393[74] = 0.0;
   out_481286958330135393[75] = 0.0;
   out_481286958330135393[76] = 1.0;
   out_481286958330135393[77] = 0.0;
   out_481286958330135393[78] = 0.0;
   out_481286958330135393[79] = 0.0;
   out_481286958330135393[80] = 0.0;
   out_481286958330135393[81] = 0.0;
   out_481286958330135393[82] = 0.0;
   out_481286958330135393[83] = 0.0;
   out_481286958330135393[84] = 0.0;
   out_481286958330135393[85] = 0.0;
   out_481286958330135393[86] = 0.0;
   out_481286958330135393[87] = 0.0;
   out_481286958330135393[88] = 0.0;
   out_481286958330135393[89] = 0.0;
   out_481286958330135393[90] = 0.0;
   out_481286958330135393[91] = 0.0;
   out_481286958330135393[92] = 0.0;
   out_481286958330135393[93] = 0.0;
   out_481286958330135393[94] = 0.0;
   out_481286958330135393[95] = 1.0;
   out_481286958330135393[96] = 0.0;
   out_481286958330135393[97] = 0.0;
   out_481286958330135393[98] = 0.0;
   out_481286958330135393[99] = 0.0;
   out_481286958330135393[100] = 0.0;
   out_481286958330135393[101] = 0.0;
   out_481286958330135393[102] = 0.0;
   out_481286958330135393[103] = 0.0;
   out_481286958330135393[104] = 0.0;
   out_481286958330135393[105] = 0.0;
   out_481286958330135393[106] = 0.0;
   out_481286958330135393[107] = 0.0;
   out_481286958330135393[108] = 0.0;
   out_481286958330135393[109] = 0.0;
   out_481286958330135393[110] = 0.0;
   out_481286958330135393[111] = 0.0;
   out_481286958330135393[112] = 0.0;
   out_481286958330135393[113] = 0.0;
   out_481286958330135393[114] = 1.0;
   out_481286958330135393[115] = 0.0;
   out_481286958330135393[116] = 0.0;
   out_481286958330135393[117] = 0.0;
   out_481286958330135393[118] = 0.0;
   out_481286958330135393[119] = 0.0;
   out_481286958330135393[120] = 0.0;
   out_481286958330135393[121] = 0.0;
   out_481286958330135393[122] = 0.0;
   out_481286958330135393[123] = 0.0;
   out_481286958330135393[124] = 0.0;
   out_481286958330135393[125] = 0.0;
   out_481286958330135393[126] = 0.0;
   out_481286958330135393[127] = 0.0;
   out_481286958330135393[128] = 0.0;
   out_481286958330135393[129] = 0.0;
   out_481286958330135393[130] = 0.0;
   out_481286958330135393[131] = 0.0;
   out_481286958330135393[132] = 0.0;
   out_481286958330135393[133] = 1.0;
   out_481286958330135393[134] = 0.0;
   out_481286958330135393[135] = 0.0;
   out_481286958330135393[136] = 0.0;
   out_481286958330135393[137] = 0.0;
   out_481286958330135393[138] = 0.0;
   out_481286958330135393[139] = 0.0;
   out_481286958330135393[140] = 0.0;
   out_481286958330135393[141] = 0.0;
   out_481286958330135393[142] = 0.0;
   out_481286958330135393[143] = 0.0;
   out_481286958330135393[144] = 0.0;
   out_481286958330135393[145] = 0.0;
   out_481286958330135393[146] = 0.0;
   out_481286958330135393[147] = 0.0;
   out_481286958330135393[148] = 0.0;
   out_481286958330135393[149] = 0.0;
   out_481286958330135393[150] = 0.0;
   out_481286958330135393[151] = 0.0;
   out_481286958330135393[152] = 1.0;
   out_481286958330135393[153] = 0.0;
   out_481286958330135393[154] = 0.0;
   out_481286958330135393[155] = 0.0;
   out_481286958330135393[156] = 0.0;
   out_481286958330135393[157] = 0.0;
   out_481286958330135393[158] = 0.0;
   out_481286958330135393[159] = 0.0;
   out_481286958330135393[160] = 0.0;
   out_481286958330135393[161] = 0.0;
   out_481286958330135393[162] = 0.0;
   out_481286958330135393[163] = 0.0;
   out_481286958330135393[164] = 0.0;
   out_481286958330135393[165] = 0.0;
   out_481286958330135393[166] = 0.0;
   out_481286958330135393[167] = 0.0;
   out_481286958330135393[168] = 0.0;
   out_481286958330135393[169] = 0.0;
   out_481286958330135393[170] = 0.0;
   out_481286958330135393[171] = 1.0;
   out_481286958330135393[172] = 0.0;
   out_481286958330135393[173] = 0.0;
   out_481286958330135393[174] = 0.0;
   out_481286958330135393[175] = 0.0;
   out_481286958330135393[176] = 0.0;
   out_481286958330135393[177] = 0.0;
   out_481286958330135393[178] = 0.0;
   out_481286958330135393[179] = 0.0;
   out_481286958330135393[180] = 0.0;
   out_481286958330135393[181] = 0.0;
   out_481286958330135393[182] = 0.0;
   out_481286958330135393[183] = 0.0;
   out_481286958330135393[184] = 0.0;
   out_481286958330135393[185] = 0.0;
   out_481286958330135393[186] = 0.0;
   out_481286958330135393[187] = 0.0;
   out_481286958330135393[188] = 0.0;
   out_481286958330135393[189] = 0.0;
   out_481286958330135393[190] = 1.0;
   out_481286958330135393[191] = 0.0;
   out_481286958330135393[192] = 0.0;
   out_481286958330135393[193] = 0.0;
   out_481286958330135393[194] = 0.0;
   out_481286958330135393[195] = 0.0;
   out_481286958330135393[196] = 0.0;
   out_481286958330135393[197] = 0.0;
   out_481286958330135393[198] = 0.0;
   out_481286958330135393[199] = 0.0;
   out_481286958330135393[200] = 0.0;
   out_481286958330135393[201] = 0.0;
   out_481286958330135393[202] = 0.0;
   out_481286958330135393[203] = 0.0;
   out_481286958330135393[204] = 0.0;
   out_481286958330135393[205] = 0.0;
   out_481286958330135393[206] = 0.0;
   out_481286958330135393[207] = 0.0;
   out_481286958330135393[208] = 0.0;
   out_481286958330135393[209] = 1.0;
   out_481286958330135393[210] = 0.0;
   out_481286958330135393[211] = 0.0;
   out_481286958330135393[212] = 0.0;
   out_481286958330135393[213] = 0.0;
   out_481286958330135393[214] = 0.0;
   out_481286958330135393[215] = 0.0;
   out_481286958330135393[216] = 0.0;
   out_481286958330135393[217] = 0.0;
   out_481286958330135393[218] = 0.0;
   out_481286958330135393[219] = 0.0;
   out_481286958330135393[220] = 0.0;
   out_481286958330135393[221] = 0.0;
   out_481286958330135393[222] = 0.0;
   out_481286958330135393[223] = 0.0;
   out_481286958330135393[224] = 0.0;
   out_481286958330135393[225] = 0.0;
   out_481286958330135393[226] = 0.0;
   out_481286958330135393[227] = 0.0;
   out_481286958330135393[228] = 1.0;
   out_481286958330135393[229] = 0.0;
   out_481286958330135393[230] = 0.0;
   out_481286958330135393[231] = 0.0;
   out_481286958330135393[232] = 0.0;
   out_481286958330135393[233] = 0.0;
   out_481286958330135393[234] = 0.0;
   out_481286958330135393[235] = 0.0;
   out_481286958330135393[236] = 0.0;
   out_481286958330135393[237] = 0.0;
   out_481286958330135393[238] = 0.0;
   out_481286958330135393[239] = 0.0;
   out_481286958330135393[240] = 0.0;
   out_481286958330135393[241] = 0.0;
   out_481286958330135393[242] = 0.0;
   out_481286958330135393[243] = 0.0;
   out_481286958330135393[244] = 0.0;
   out_481286958330135393[245] = 0.0;
   out_481286958330135393[246] = 0.0;
   out_481286958330135393[247] = 1.0;
   out_481286958330135393[248] = 0.0;
   out_481286958330135393[249] = 0.0;
   out_481286958330135393[250] = 0.0;
   out_481286958330135393[251] = 0.0;
   out_481286958330135393[252] = 0.0;
   out_481286958330135393[253] = 0.0;
   out_481286958330135393[254] = 0.0;
   out_481286958330135393[255] = 0.0;
   out_481286958330135393[256] = 0.0;
   out_481286958330135393[257] = 0.0;
   out_481286958330135393[258] = 0.0;
   out_481286958330135393[259] = 0.0;
   out_481286958330135393[260] = 0.0;
   out_481286958330135393[261] = 0.0;
   out_481286958330135393[262] = 0.0;
   out_481286958330135393[263] = 0.0;
   out_481286958330135393[264] = 0.0;
   out_481286958330135393[265] = 0.0;
   out_481286958330135393[266] = 1.0;
   out_481286958330135393[267] = 0.0;
   out_481286958330135393[268] = 0.0;
   out_481286958330135393[269] = 0.0;
   out_481286958330135393[270] = 0.0;
   out_481286958330135393[271] = 0.0;
   out_481286958330135393[272] = 0.0;
   out_481286958330135393[273] = 0.0;
   out_481286958330135393[274] = 0.0;
   out_481286958330135393[275] = 0.0;
   out_481286958330135393[276] = 0.0;
   out_481286958330135393[277] = 0.0;
   out_481286958330135393[278] = 0.0;
   out_481286958330135393[279] = 0.0;
   out_481286958330135393[280] = 0.0;
   out_481286958330135393[281] = 0.0;
   out_481286958330135393[282] = 0.0;
   out_481286958330135393[283] = 0.0;
   out_481286958330135393[284] = 0.0;
   out_481286958330135393[285] = 1.0;
   out_481286958330135393[286] = 0.0;
   out_481286958330135393[287] = 0.0;
   out_481286958330135393[288] = 0.0;
   out_481286958330135393[289] = 0.0;
   out_481286958330135393[290] = 0.0;
   out_481286958330135393[291] = 0.0;
   out_481286958330135393[292] = 0.0;
   out_481286958330135393[293] = 0.0;
   out_481286958330135393[294] = 0.0;
   out_481286958330135393[295] = 0.0;
   out_481286958330135393[296] = 0.0;
   out_481286958330135393[297] = 0.0;
   out_481286958330135393[298] = 0.0;
   out_481286958330135393[299] = 0.0;
   out_481286958330135393[300] = 0.0;
   out_481286958330135393[301] = 0.0;
   out_481286958330135393[302] = 0.0;
   out_481286958330135393[303] = 0.0;
   out_481286958330135393[304] = 1.0;
   out_481286958330135393[305] = 0.0;
   out_481286958330135393[306] = 0.0;
   out_481286958330135393[307] = 0.0;
   out_481286958330135393[308] = 0.0;
   out_481286958330135393[309] = 0.0;
   out_481286958330135393[310] = 0.0;
   out_481286958330135393[311] = 0.0;
   out_481286958330135393[312] = 0.0;
   out_481286958330135393[313] = 0.0;
   out_481286958330135393[314] = 0.0;
   out_481286958330135393[315] = 0.0;
   out_481286958330135393[316] = 0.0;
   out_481286958330135393[317] = 0.0;
   out_481286958330135393[318] = 0.0;
   out_481286958330135393[319] = 0.0;
   out_481286958330135393[320] = 0.0;
   out_481286958330135393[321] = 0.0;
   out_481286958330135393[322] = 0.0;
   out_481286958330135393[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3003132991742316098) {
   out_3003132991742316098[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3003132991742316098[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3003132991742316098[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3003132991742316098[3] = dt*state[12] + state[3];
   out_3003132991742316098[4] = dt*state[13] + state[4];
   out_3003132991742316098[5] = dt*state[14] + state[5];
   out_3003132991742316098[6] = state[6];
   out_3003132991742316098[7] = state[7];
   out_3003132991742316098[8] = state[8];
   out_3003132991742316098[9] = state[9];
   out_3003132991742316098[10] = state[10];
   out_3003132991742316098[11] = state[11];
   out_3003132991742316098[12] = state[12];
   out_3003132991742316098[13] = state[13];
   out_3003132991742316098[14] = state[14];
   out_3003132991742316098[15] = state[15];
   out_3003132991742316098[16] = state[16];
   out_3003132991742316098[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6607022667500897911) {
   out_6607022667500897911[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6607022667500897911[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6607022667500897911[2] = 0;
   out_6607022667500897911[3] = 0;
   out_6607022667500897911[4] = 0;
   out_6607022667500897911[5] = 0;
   out_6607022667500897911[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6607022667500897911[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6607022667500897911[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6607022667500897911[9] = 0;
   out_6607022667500897911[10] = 0;
   out_6607022667500897911[11] = 0;
   out_6607022667500897911[12] = 0;
   out_6607022667500897911[13] = 0;
   out_6607022667500897911[14] = 0;
   out_6607022667500897911[15] = 0;
   out_6607022667500897911[16] = 0;
   out_6607022667500897911[17] = 0;
   out_6607022667500897911[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6607022667500897911[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6607022667500897911[20] = 0;
   out_6607022667500897911[21] = 0;
   out_6607022667500897911[22] = 0;
   out_6607022667500897911[23] = 0;
   out_6607022667500897911[24] = 0;
   out_6607022667500897911[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6607022667500897911[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6607022667500897911[27] = 0;
   out_6607022667500897911[28] = 0;
   out_6607022667500897911[29] = 0;
   out_6607022667500897911[30] = 0;
   out_6607022667500897911[31] = 0;
   out_6607022667500897911[32] = 0;
   out_6607022667500897911[33] = 0;
   out_6607022667500897911[34] = 0;
   out_6607022667500897911[35] = 0;
   out_6607022667500897911[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6607022667500897911[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6607022667500897911[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6607022667500897911[39] = 0;
   out_6607022667500897911[40] = 0;
   out_6607022667500897911[41] = 0;
   out_6607022667500897911[42] = 0;
   out_6607022667500897911[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6607022667500897911[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6607022667500897911[45] = 0;
   out_6607022667500897911[46] = 0;
   out_6607022667500897911[47] = 0;
   out_6607022667500897911[48] = 0;
   out_6607022667500897911[49] = 0;
   out_6607022667500897911[50] = 0;
   out_6607022667500897911[51] = 0;
   out_6607022667500897911[52] = 0;
   out_6607022667500897911[53] = 0;
   out_6607022667500897911[54] = 0;
   out_6607022667500897911[55] = 0;
   out_6607022667500897911[56] = 0;
   out_6607022667500897911[57] = 1;
   out_6607022667500897911[58] = 0;
   out_6607022667500897911[59] = 0;
   out_6607022667500897911[60] = 0;
   out_6607022667500897911[61] = 0;
   out_6607022667500897911[62] = 0;
   out_6607022667500897911[63] = 0;
   out_6607022667500897911[64] = 0;
   out_6607022667500897911[65] = 0;
   out_6607022667500897911[66] = dt;
   out_6607022667500897911[67] = 0;
   out_6607022667500897911[68] = 0;
   out_6607022667500897911[69] = 0;
   out_6607022667500897911[70] = 0;
   out_6607022667500897911[71] = 0;
   out_6607022667500897911[72] = 0;
   out_6607022667500897911[73] = 0;
   out_6607022667500897911[74] = 0;
   out_6607022667500897911[75] = 0;
   out_6607022667500897911[76] = 1;
   out_6607022667500897911[77] = 0;
   out_6607022667500897911[78] = 0;
   out_6607022667500897911[79] = 0;
   out_6607022667500897911[80] = 0;
   out_6607022667500897911[81] = 0;
   out_6607022667500897911[82] = 0;
   out_6607022667500897911[83] = 0;
   out_6607022667500897911[84] = 0;
   out_6607022667500897911[85] = dt;
   out_6607022667500897911[86] = 0;
   out_6607022667500897911[87] = 0;
   out_6607022667500897911[88] = 0;
   out_6607022667500897911[89] = 0;
   out_6607022667500897911[90] = 0;
   out_6607022667500897911[91] = 0;
   out_6607022667500897911[92] = 0;
   out_6607022667500897911[93] = 0;
   out_6607022667500897911[94] = 0;
   out_6607022667500897911[95] = 1;
   out_6607022667500897911[96] = 0;
   out_6607022667500897911[97] = 0;
   out_6607022667500897911[98] = 0;
   out_6607022667500897911[99] = 0;
   out_6607022667500897911[100] = 0;
   out_6607022667500897911[101] = 0;
   out_6607022667500897911[102] = 0;
   out_6607022667500897911[103] = 0;
   out_6607022667500897911[104] = dt;
   out_6607022667500897911[105] = 0;
   out_6607022667500897911[106] = 0;
   out_6607022667500897911[107] = 0;
   out_6607022667500897911[108] = 0;
   out_6607022667500897911[109] = 0;
   out_6607022667500897911[110] = 0;
   out_6607022667500897911[111] = 0;
   out_6607022667500897911[112] = 0;
   out_6607022667500897911[113] = 0;
   out_6607022667500897911[114] = 1;
   out_6607022667500897911[115] = 0;
   out_6607022667500897911[116] = 0;
   out_6607022667500897911[117] = 0;
   out_6607022667500897911[118] = 0;
   out_6607022667500897911[119] = 0;
   out_6607022667500897911[120] = 0;
   out_6607022667500897911[121] = 0;
   out_6607022667500897911[122] = 0;
   out_6607022667500897911[123] = 0;
   out_6607022667500897911[124] = 0;
   out_6607022667500897911[125] = 0;
   out_6607022667500897911[126] = 0;
   out_6607022667500897911[127] = 0;
   out_6607022667500897911[128] = 0;
   out_6607022667500897911[129] = 0;
   out_6607022667500897911[130] = 0;
   out_6607022667500897911[131] = 0;
   out_6607022667500897911[132] = 0;
   out_6607022667500897911[133] = 1;
   out_6607022667500897911[134] = 0;
   out_6607022667500897911[135] = 0;
   out_6607022667500897911[136] = 0;
   out_6607022667500897911[137] = 0;
   out_6607022667500897911[138] = 0;
   out_6607022667500897911[139] = 0;
   out_6607022667500897911[140] = 0;
   out_6607022667500897911[141] = 0;
   out_6607022667500897911[142] = 0;
   out_6607022667500897911[143] = 0;
   out_6607022667500897911[144] = 0;
   out_6607022667500897911[145] = 0;
   out_6607022667500897911[146] = 0;
   out_6607022667500897911[147] = 0;
   out_6607022667500897911[148] = 0;
   out_6607022667500897911[149] = 0;
   out_6607022667500897911[150] = 0;
   out_6607022667500897911[151] = 0;
   out_6607022667500897911[152] = 1;
   out_6607022667500897911[153] = 0;
   out_6607022667500897911[154] = 0;
   out_6607022667500897911[155] = 0;
   out_6607022667500897911[156] = 0;
   out_6607022667500897911[157] = 0;
   out_6607022667500897911[158] = 0;
   out_6607022667500897911[159] = 0;
   out_6607022667500897911[160] = 0;
   out_6607022667500897911[161] = 0;
   out_6607022667500897911[162] = 0;
   out_6607022667500897911[163] = 0;
   out_6607022667500897911[164] = 0;
   out_6607022667500897911[165] = 0;
   out_6607022667500897911[166] = 0;
   out_6607022667500897911[167] = 0;
   out_6607022667500897911[168] = 0;
   out_6607022667500897911[169] = 0;
   out_6607022667500897911[170] = 0;
   out_6607022667500897911[171] = 1;
   out_6607022667500897911[172] = 0;
   out_6607022667500897911[173] = 0;
   out_6607022667500897911[174] = 0;
   out_6607022667500897911[175] = 0;
   out_6607022667500897911[176] = 0;
   out_6607022667500897911[177] = 0;
   out_6607022667500897911[178] = 0;
   out_6607022667500897911[179] = 0;
   out_6607022667500897911[180] = 0;
   out_6607022667500897911[181] = 0;
   out_6607022667500897911[182] = 0;
   out_6607022667500897911[183] = 0;
   out_6607022667500897911[184] = 0;
   out_6607022667500897911[185] = 0;
   out_6607022667500897911[186] = 0;
   out_6607022667500897911[187] = 0;
   out_6607022667500897911[188] = 0;
   out_6607022667500897911[189] = 0;
   out_6607022667500897911[190] = 1;
   out_6607022667500897911[191] = 0;
   out_6607022667500897911[192] = 0;
   out_6607022667500897911[193] = 0;
   out_6607022667500897911[194] = 0;
   out_6607022667500897911[195] = 0;
   out_6607022667500897911[196] = 0;
   out_6607022667500897911[197] = 0;
   out_6607022667500897911[198] = 0;
   out_6607022667500897911[199] = 0;
   out_6607022667500897911[200] = 0;
   out_6607022667500897911[201] = 0;
   out_6607022667500897911[202] = 0;
   out_6607022667500897911[203] = 0;
   out_6607022667500897911[204] = 0;
   out_6607022667500897911[205] = 0;
   out_6607022667500897911[206] = 0;
   out_6607022667500897911[207] = 0;
   out_6607022667500897911[208] = 0;
   out_6607022667500897911[209] = 1;
   out_6607022667500897911[210] = 0;
   out_6607022667500897911[211] = 0;
   out_6607022667500897911[212] = 0;
   out_6607022667500897911[213] = 0;
   out_6607022667500897911[214] = 0;
   out_6607022667500897911[215] = 0;
   out_6607022667500897911[216] = 0;
   out_6607022667500897911[217] = 0;
   out_6607022667500897911[218] = 0;
   out_6607022667500897911[219] = 0;
   out_6607022667500897911[220] = 0;
   out_6607022667500897911[221] = 0;
   out_6607022667500897911[222] = 0;
   out_6607022667500897911[223] = 0;
   out_6607022667500897911[224] = 0;
   out_6607022667500897911[225] = 0;
   out_6607022667500897911[226] = 0;
   out_6607022667500897911[227] = 0;
   out_6607022667500897911[228] = 1;
   out_6607022667500897911[229] = 0;
   out_6607022667500897911[230] = 0;
   out_6607022667500897911[231] = 0;
   out_6607022667500897911[232] = 0;
   out_6607022667500897911[233] = 0;
   out_6607022667500897911[234] = 0;
   out_6607022667500897911[235] = 0;
   out_6607022667500897911[236] = 0;
   out_6607022667500897911[237] = 0;
   out_6607022667500897911[238] = 0;
   out_6607022667500897911[239] = 0;
   out_6607022667500897911[240] = 0;
   out_6607022667500897911[241] = 0;
   out_6607022667500897911[242] = 0;
   out_6607022667500897911[243] = 0;
   out_6607022667500897911[244] = 0;
   out_6607022667500897911[245] = 0;
   out_6607022667500897911[246] = 0;
   out_6607022667500897911[247] = 1;
   out_6607022667500897911[248] = 0;
   out_6607022667500897911[249] = 0;
   out_6607022667500897911[250] = 0;
   out_6607022667500897911[251] = 0;
   out_6607022667500897911[252] = 0;
   out_6607022667500897911[253] = 0;
   out_6607022667500897911[254] = 0;
   out_6607022667500897911[255] = 0;
   out_6607022667500897911[256] = 0;
   out_6607022667500897911[257] = 0;
   out_6607022667500897911[258] = 0;
   out_6607022667500897911[259] = 0;
   out_6607022667500897911[260] = 0;
   out_6607022667500897911[261] = 0;
   out_6607022667500897911[262] = 0;
   out_6607022667500897911[263] = 0;
   out_6607022667500897911[264] = 0;
   out_6607022667500897911[265] = 0;
   out_6607022667500897911[266] = 1;
   out_6607022667500897911[267] = 0;
   out_6607022667500897911[268] = 0;
   out_6607022667500897911[269] = 0;
   out_6607022667500897911[270] = 0;
   out_6607022667500897911[271] = 0;
   out_6607022667500897911[272] = 0;
   out_6607022667500897911[273] = 0;
   out_6607022667500897911[274] = 0;
   out_6607022667500897911[275] = 0;
   out_6607022667500897911[276] = 0;
   out_6607022667500897911[277] = 0;
   out_6607022667500897911[278] = 0;
   out_6607022667500897911[279] = 0;
   out_6607022667500897911[280] = 0;
   out_6607022667500897911[281] = 0;
   out_6607022667500897911[282] = 0;
   out_6607022667500897911[283] = 0;
   out_6607022667500897911[284] = 0;
   out_6607022667500897911[285] = 1;
   out_6607022667500897911[286] = 0;
   out_6607022667500897911[287] = 0;
   out_6607022667500897911[288] = 0;
   out_6607022667500897911[289] = 0;
   out_6607022667500897911[290] = 0;
   out_6607022667500897911[291] = 0;
   out_6607022667500897911[292] = 0;
   out_6607022667500897911[293] = 0;
   out_6607022667500897911[294] = 0;
   out_6607022667500897911[295] = 0;
   out_6607022667500897911[296] = 0;
   out_6607022667500897911[297] = 0;
   out_6607022667500897911[298] = 0;
   out_6607022667500897911[299] = 0;
   out_6607022667500897911[300] = 0;
   out_6607022667500897911[301] = 0;
   out_6607022667500897911[302] = 0;
   out_6607022667500897911[303] = 0;
   out_6607022667500897911[304] = 1;
   out_6607022667500897911[305] = 0;
   out_6607022667500897911[306] = 0;
   out_6607022667500897911[307] = 0;
   out_6607022667500897911[308] = 0;
   out_6607022667500897911[309] = 0;
   out_6607022667500897911[310] = 0;
   out_6607022667500897911[311] = 0;
   out_6607022667500897911[312] = 0;
   out_6607022667500897911[313] = 0;
   out_6607022667500897911[314] = 0;
   out_6607022667500897911[315] = 0;
   out_6607022667500897911[316] = 0;
   out_6607022667500897911[317] = 0;
   out_6607022667500897911[318] = 0;
   out_6607022667500897911[319] = 0;
   out_6607022667500897911[320] = 0;
   out_6607022667500897911[321] = 0;
   out_6607022667500897911[322] = 0;
   out_6607022667500897911[323] = 1;
}
void h_4(double *state, double *unused, double *out_5424717799767273782) {
   out_5424717799767273782[0] = state[6] + state[9];
   out_5424717799767273782[1] = state[7] + state[10];
   out_5424717799767273782[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4671231426708945342) {
   out_4671231426708945342[0] = 0;
   out_4671231426708945342[1] = 0;
   out_4671231426708945342[2] = 0;
   out_4671231426708945342[3] = 0;
   out_4671231426708945342[4] = 0;
   out_4671231426708945342[5] = 0;
   out_4671231426708945342[6] = 1;
   out_4671231426708945342[7] = 0;
   out_4671231426708945342[8] = 0;
   out_4671231426708945342[9] = 1;
   out_4671231426708945342[10] = 0;
   out_4671231426708945342[11] = 0;
   out_4671231426708945342[12] = 0;
   out_4671231426708945342[13] = 0;
   out_4671231426708945342[14] = 0;
   out_4671231426708945342[15] = 0;
   out_4671231426708945342[16] = 0;
   out_4671231426708945342[17] = 0;
   out_4671231426708945342[18] = 0;
   out_4671231426708945342[19] = 0;
   out_4671231426708945342[20] = 0;
   out_4671231426708945342[21] = 0;
   out_4671231426708945342[22] = 0;
   out_4671231426708945342[23] = 0;
   out_4671231426708945342[24] = 0;
   out_4671231426708945342[25] = 1;
   out_4671231426708945342[26] = 0;
   out_4671231426708945342[27] = 0;
   out_4671231426708945342[28] = 1;
   out_4671231426708945342[29] = 0;
   out_4671231426708945342[30] = 0;
   out_4671231426708945342[31] = 0;
   out_4671231426708945342[32] = 0;
   out_4671231426708945342[33] = 0;
   out_4671231426708945342[34] = 0;
   out_4671231426708945342[35] = 0;
   out_4671231426708945342[36] = 0;
   out_4671231426708945342[37] = 0;
   out_4671231426708945342[38] = 0;
   out_4671231426708945342[39] = 0;
   out_4671231426708945342[40] = 0;
   out_4671231426708945342[41] = 0;
   out_4671231426708945342[42] = 0;
   out_4671231426708945342[43] = 0;
   out_4671231426708945342[44] = 1;
   out_4671231426708945342[45] = 0;
   out_4671231426708945342[46] = 0;
   out_4671231426708945342[47] = 1;
   out_4671231426708945342[48] = 0;
   out_4671231426708945342[49] = 0;
   out_4671231426708945342[50] = 0;
   out_4671231426708945342[51] = 0;
   out_4671231426708945342[52] = 0;
   out_4671231426708945342[53] = 0;
}
void h_10(double *state, double *unused, double *out_7164773888713937898) {
   out_7164773888713937898[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7164773888713937898[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7164773888713937898[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2318938759121462024) {
   out_2318938759121462024[0] = 0;
   out_2318938759121462024[1] = 9.8100000000000005*cos(state[1]);
   out_2318938759121462024[2] = 0;
   out_2318938759121462024[3] = 0;
   out_2318938759121462024[4] = -state[8];
   out_2318938759121462024[5] = state[7];
   out_2318938759121462024[6] = 0;
   out_2318938759121462024[7] = state[5];
   out_2318938759121462024[8] = -state[4];
   out_2318938759121462024[9] = 0;
   out_2318938759121462024[10] = 0;
   out_2318938759121462024[11] = 0;
   out_2318938759121462024[12] = 1;
   out_2318938759121462024[13] = 0;
   out_2318938759121462024[14] = 0;
   out_2318938759121462024[15] = 1;
   out_2318938759121462024[16] = 0;
   out_2318938759121462024[17] = 0;
   out_2318938759121462024[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2318938759121462024[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2318938759121462024[20] = 0;
   out_2318938759121462024[21] = state[8];
   out_2318938759121462024[22] = 0;
   out_2318938759121462024[23] = -state[6];
   out_2318938759121462024[24] = -state[5];
   out_2318938759121462024[25] = 0;
   out_2318938759121462024[26] = state[3];
   out_2318938759121462024[27] = 0;
   out_2318938759121462024[28] = 0;
   out_2318938759121462024[29] = 0;
   out_2318938759121462024[30] = 0;
   out_2318938759121462024[31] = 1;
   out_2318938759121462024[32] = 0;
   out_2318938759121462024[33] = 0;
   out_2318938759121462024[34] = 1;
   out_2318938759121462024[35] = 0;
   out_2318938759121462024[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2318938759121462024[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2318938759121462024[38] = 0;
   out_2318938759121462024[39] = -state[7];
   out_2318938759121462024[40] = state[6];
   out_2318938759121462024[41] = 0;
   out_2318938759121462024[42] = state[4];
   out_2318938759121462024[43] = -state[3];
   out_2318938759121462024[44] = 0;
   out_2318938759121462024[45] = 0;
   out_2318938759121462024[46] = 0;
   out_2318938759121462024[47] = 0;
   out_2318938759121462024[48] = 0;
   out_2318938759121462024[49] = 0;
   out_2318938759121462024[50] = 1;
   out_2318938759121462024[51] = 0;
   out_2318938759121462024[52] = 0;
   out_2318938759121462024[53] = 1;
}
void h_13(double *state, double *unused, double *out_5531814400098444487) {
   out_5531814400098444487[0] = state[3];
   out_5531814400098444487[1] = state[4];
   out_5531814400098444487[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7883505252041278143) {
   out_7883505252041278143[0] = 0;
   out_7883505252041278143[1] = 0;
   out_7883505252041278143[2] = 0;
   out_7883505252041278143[3] = 1;
   out_7883505252041278143[4] = 0;
   out_7883505252041278143[5] = 0;
   out_7883505252041278143[6] = 0;
   out_7883505252041278143[7] = 0;
   out_7883505252041278143[8] = 0;
   out_7883505252041278143[9] = 0;
   out_7883505252041278143[10] = 0;
   out_7883505252041278143[11] = 0;
   out_7883505252041278143[12] = 0;
   out_7883505252041278143[13] = 0;
   out_7883505252041278143[14] = 0;
   out_7883505252041278143[15] = 0;
   out_7883505252041278143[16] = 0;
   out_7883505252041278143[17] = 0;
   out_7883505252041278143[18] = 0;
   out_7883505252041278143[19] = 0;
   out_7883505252041278143[20] = 0;
   out_7883505252041278143[21] = 0;
   out_7883505252041278143[22] = 1;
   out_7883505252041278143[23] = 0;
   out_7883505252041278143[24] = 0;
   out_7883505252041278143[25] = 0;
   out_7883505252041278143[26] = 0;
   out_7883505252041278143[27] = 0;
   out_7883505252041278143[28] = 0;
   out_7883505252041278143[29] = 0;
   out_7883505252041278143[30] = 0;
   out_7883505252041278143[31] = 0;
   out_7883505252041278143[32] = 0;
   out_7883505252041278143[33] = 0;
   out_7883505252041278143[34] = 0;
   out_7883505252041278143[35] = 0;
   out_7883505252041278143[36] = 0;
   out_7883505252041278143[37] = 0;
   out_7883505252041278143[38] = 0;
   out_7883505252041278143[39] = 0;
   out_7883505252041278143[40] = 0;
   out_7883505252041278143[41] = 1;
   out_7883505252041278143[42] = 0;
   out_7883505252041278143[43] = 0;
   out_7883505252041278143[44] = 0;
   out_7883505252041278143[45] = 0;
   out_7883505252041278143[46] = 0;
   out_7883505252041278143[47] = 0;
   out_7883505252041278143[48] = 0;
   out_7883505252041278143[49] = 0;
   out_7883505252041278143[50] = 0;
   out_7883505252041278143[51] = 0;
   out_7883505252041278143[52] = 0;
   out_7883505252041278143[53] = 0;
}
void h_14(double *state, double *unused, double *out_478788251266444541) {
   out_478788251266444541[0] = state[6];
   out_478788251266444541[1] = state[7];
   out_478788251266444541[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8634472283048429871) {
   out_8634472283048429871[0] = 0;
   out_8634472283048429871[1] = 0;
   out_8634472283048429871[2] = 0;
   out_8634472283048429871[3] = 0;
   out_8634472283048429871[4] = 0;
   out_8634472283048429871[5] = 0;
   out_8634472283048429871[6] = 1;
   out_8634472283048429871[7] = 0;
   out_8634472283048429871[8] = 0;
   out_8634472283048429871[9] = 0;
   out_8634472283048429871[10] = 0;
   out_8634472283048429871[11] = 0;
   out_8634472283048429871[12] = 0;
   out_8634472283048429871[13] = 0;
   out_8634472283048429871[14] = 0;
   out_8634472283048429871[15] = 0;
   out_8634472283048429871[16] = 0;
   out_8634472283048429871[17] = 0;
   out_8634472283048429871[18] = 0;
   out_8634472283048429871[19] = 0;
   out_8634472283048429871[20] = 0;
   out_8634472283048429871[21] = 0;
   out_8634472283048429871[22] = 0;
   out_8634472283048429871[23] = 0;
   out_8634472283048429871[24] = 0;
   out_8634472283048429871[25] = 1;
   out_8634472283048429871[26] = 0;
   out_8634472283048429871[27] = 0;
   out_8634472283048429871[28] = 0;
   out_8634472283048429871[29] = 0;
   out_8634472283048429871[30] = 0;
   out_8634472283048429871[31] = 0;
   out_8634472283048429871[32] = 0;
   out_8634472283048429871[33] = 0;
   out_8634472283048429871[34] = 0;
   out_8634472283048429871[35] = 0;
   out_8634472283048429871[36] = 0;
   out_8634472283048429871[37] = 0;
   out_8634472283048429871[38] = 0;
   out_8634472283048429871[39] = 0;
   out_8634472283048429871[40] = 0;
   out_8634472283048429871[41] = 0;
   out_8634472283048429871[42] = 0;
   out_8634472283048429871[43] = 0;
   out_8634472283048429871[44] = 1;
   out_8634472283048429871[45] = 0;
   out_8634472283048429871[46] = 0;
   out_8634472283048429871[47] = 0;
   out_8634472283048429871[48] = 0;
   out_8634472283048429871[49] = 0;
   out_8634472283048429871[50] = 0;
   out_8634472283048429871[51] = 0;
   out_8634472283048429871[52] = 0;
   out_8634472283048429871[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2333194333489735900) {
  err_fun(nom_x, delta_x, out_2333194333489735900);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1966546608015729088) {
  inv_err_fun(nom_x, true_x, out_1966546608015729088);
}
void pose_H_mod_fun(double *state, double *out_481286958330135393) {
  H_mod_fun(state, out_481286958330135393);
}
void pose_f_fun(double *state, double dt, double *out_3003132991742316098) {
  f_fun(state,  dt, out_3003132991742316098);
}
void pose_F_fun(double *state, double dt, double *out_6607022667500897911) {
  F_fun(state,  dt, out_6607022667500897911);
}
void pose_h_4(double *state, double *unused, double *out_5424717799767273782) {
  h_4(state, unused, out_5424717799767273782);
}
void pose_H_4(double *state, double *unused, double *out_4671231426708945342) {
  H_4(state, unused, out_4671231426708945342);
}
void pose_h_10(double *state, double *unused, double *out_7164773888713937898) {
  h_10(state, unused, out_7164773888713937898);
}
void pose_H_10(double *state, double *unused, double *out_2318938759121462024) {
  H_10(state, unused, out_2318938759121462024);
}
void pose_h_13(double *state, double *unused, double *out_5531814400098444487) {
  h_13(state, unused, out_5531814400098444487);
}
void pose_H_13(double *state, double *unused, double *out_7883505252041278143) {
  H_13(state, unused, out_7883505252041278143);
}
void pose_h_14(double *state, double *unused, double *out_478788251266444541) {
  h_14(state, unused, out_478788251266444541);
}
void pose_H_14(double *state, double *unused, double *out_8634472283048429871) {
  H_14(state, unused, out_8634472283048429871);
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
