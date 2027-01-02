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
void err_fun(double *nom_x, double *delta_x, double *out_3966371646564414580) {
   out_3966371646564414580[0] = delta_x[0] + nom_x[0];
   out_3966371646564414580[1] = delta_x[1] + nom_x[1];
   out_3966371646564414580[2] = delta_x[2] + nom_x[2];
   out_3966371646564414580[3] = delta_x[3] + nom_x[3];
   out_3966371646564414580[4] = delta_x[4] + nom_x[4];
   out_3966371646564414580[5] = delta_x[5] + nom_x[5];
   out_3966371646564414580[6] = delta_x[6] + nom_x[6];
   out_3966371646564414580[7] = delta_x[7] + nom_x[7];
   out_3966371646564414580[8] = delta_x[8] + nom_x[8];
   out_3966371646564414580[9] = delta_x[9] + nom_x[9];
   out_3966371646564414580[10] = delta_x[10] + nom_x[10];
   out_3966371646564414580[11] = delta_x[11] + nom_x[11];
   out_3966371646564414580[12] = delta_x[12] + nom_x[12];
   out_3966371646564414580[13] = delta_x[13] + nom_x[13];
   out_3966371646564414580[14] = delta_x[14] + nom_x[14];
   out_3966371646564414580[15] = delta_x[15] + nom_x[15];
   out_3966371646564414580[16] = delta_x[16] + nom_x[16];
   out_3966371646564414580[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6730482852019513177) {
   out_6730482852019513177[0] = -nom_x[0] + true_x[0];
   out_6730482852019513177[1] = -nom_x[1] + true_x[1];
   out_6730482852019513177[2] = -nom_x[2] + true_x[2];
   out_6730482852019513177[3] = -nom_x[3] + true_x[3];
   out_6730482852019513177[4] = -nom_x[4] + true_x[4];
   out_6730482852019513177[5] = -nom_x[5] + true_x[5];
   out_6730482852019513177[6] = -nom_x[6] + true_x[6];
   out_6730482852019513177[7] = -nom_x[7] + true_x[7];
   out_6730482852019513177[8] = -nom_x[8] + true_x[8];
   out_6730482852019513177[9] = -nom_x[9] + true_x[9];
   out_6730482852019513177[10] = -nom_x[10] + true_x[10];
   out_6730482852019513177[11] = -nom_x[11] + true_x[11];
   out_6730482852019513177[12] = -nom_x[12] + true_x[12];
   out_6730482852019513177[13] = -nom_x[13] + true_x[13];
   out_6730482852019513177[14] = -nom_x[14] + true_x[14];
   out_6730482852019513177[15] = -nom_x[15] + true_x[15];
   out_6730482852019513177[16] = -nom_x[16] + true_x[16];
   out_6730482852019513177[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5686099618800750992) {
   out_5686099618800750992[0] = 1.0;
   out_5686099618800750992[1] = 0.0;
   out_5686099618800750992[2] = 0.0;
   out_5686099618800750992[3] = 0.0;
   out_5686099618800750992[4] = 0.0;
   out_5686099618800750992[5] = 0.0;
   out_5686099618800750992[6] = 0.0;
   out_5686099618800750992[7] = 0.0;
   out_5686099618800750992[8] = 0.0;
   out_5686099618800750992[9] = 0.0;
   out_5686099618800750992[10] = 0.0;
   out_5686099618800750992[11] = 0.0;
   out_5686099618800750992[12] = 0.0;
   out_5686099618800750992[13] = 0.0;
   out_5686099618800750992[14] = 0.0;
   out_5686099618800750992[15] = 0.0;
   out_5686099618800750992[16] = 0.0;
   out_5686099618800750992[17] = 0.0;
   out_5686099618800750992[18] = 0.0;
   out_5686099618800750992[19] = 1.0;
   out_5686099618800750992[20] = 0.0;
   out_5686099618800750992[21] = 0.0;
   out_5686099618800750992[22] = 0.0;
   out_5686099618800750992[23] = 0.0;
   out_5686099618800750992[24] = 0.0;
   out_5686099618800750992[25] = 0.0;
   out_5686099618800750992[26] = 0.0;
   out_5686099618800750992[27] = 0.0;
   out_5686099618800750992[28] = 0.0;
   out_5686099618800750992[29] = 0.0;
   out_5686099618800750992[30] = 0.0;
   out_5686099618800750992[31] = 0.0;
   out_5686099618800750992[32] = 0.0;
   out_5686099618800750992[33] = 0.0;
   out_5686099618800750992[34] = 0.0;
   out_5686099618800750992[35] = 0.0;
   out_5686099618800750992[36] = 0.0;
   out_5686099618800750992[37] = 0.0;
   out_5686099618800750992[38] = 1.0;
   out_5686099618800750992[39] = 0.0;
   out_5686099618800750992[40] = 0.0;
   out_5686099618800750992[41] = 0.0;
   out_5686099618800750992[42] = 0.0;
   out_5686099618800750992[43] = 0.0;
   out_5686099618800750992[44] = 0.0;
   out_5686099618800750992[45] = 0.0;
   out_5686099618800750992[46] = 0.0;
   out_5686099618800750992[47] = 0.0;
   out_5686099618800750992[48] = 0.0;
   out_5686099618800750992[49] = 0.0;
   out_5686099618800750992[50] = 0.0;
   out_5686099618800750992[51] = 0.0;
   out_5686099618800750992[52] = 0.0;
   out_5686099618800750992[53] = 0.0;
   out_5686099618800750992[54] = 0.0;
   out_5686099618800750992[55] = 0.0;
   out_5686099618800750992[56] = 0.0;
   out_5686099618800750992[57] = 1.0;
   out_5686099618800750992[58] = 0.0;
   out_5686099618800750992[59] = 0.0;
   out_5686099618800750992[60] = 0.0;
   out_5686099618800750992[61] = 0.0;
   out_5686099618800750992[62] = 0.0;
   out_5686099618800750992[63] = 0.0;
   out_5686099618800750992[64] = 0.0;
   out_5686099618800750992[65] = 0.0;
   out_5686099618800750992[66] = 0.0;
   out_5686099618800750992[67] = 0.0;
   out_5686099618800750992[68] = 0.0;
   out_5686099618800750992[69] = 0.0;
   out_5686099618800750992[70] = 0.0;
   out_5686099618800750992[71] = 0.0;
   out_5686099618800750992[72] = 0.0;
   out_5686099618800750992[73] = 0.0;
   out_5686099618800750992[74] = 0.0;
   out_5686099618800750992[75] = 0.0;
   out_5686099618800750992[76] = 1.0;
   out_5686099618800750992[77] = 0.0;
   out_5686099618800750992[78] = 0.0;
   out_5686099618800750992[79] = 0.0;
   out_5686099618800750992[80] = 0.0;
   out_5686099618800750992[81] = 0.0;
   out_5686099618800750992[82] = 0.0;
   out_5686099618800750992[83] = 0.0;
   out_5686099618800750992[84] = 0.0;
   out_5686099618800750992[85] = 0.0;
   out_5686099618800750992[86] = 0.0;
   out_5686099618800750992[87] = 0.0;
   out_5686099618800750992[88] = 0.0;
   out_5686099618800750992[89] = 0.0;
   out_5686099618800750992[90] = 0.0;
   out_5686099618800750992[91] = 0.0;
   out_5686099618800750992[92] = 0.0;
   out_5686099618800750992[93] = 0.0;
   out_5686099618800750992[94] = 0.0;
   out_5686099618800750992[95] = 1.0;
   out_5686099618800750992[96] = 0.0;
   out_5686099618800750992[97] = 0.0;
   out_5686099618800750992[98] = 0.0;
   out_5686099618800750992[99] = 0.0;
   out_5686099618800750992[100] = 0.0;
   out_5686099618800750992[101] = 0.0;
   out_5686099618800750992[102] = 0.0;
   out_5686099618800750992[103] = 0.0;
   out_5686099618800750992[104] = 0.0;
   out_5686099618800750992[105] = 0.0;
   out_5686099618800750992[106] = 0.0;
   out_5686099618800750992[107] = 0.0;
   out_5686099618800750992[108] = 0.0;
   out_5686099618800750992[109] = 0.0;
   out_5686099618800750992[110] = 0.0;
   out_5686099618800750992[111] = 0.0;
   out_5686099618800750992[112] = 0.0;
   out_5686099618800750992[113] = 0.0;
   out_5686099618800750992[114] = 1.0;
   out_5686099618800750992[115] = 0.0;
   out_5686099618800750992[116] = 0.0;
   out_5686099618800750992[117] = 0.0;
   out_5686099618800750992[118] = 0.0;
   out_5686099618800750992[119] = 0.0;
   out_5686099618800750992[120] = 0.0;
   out_5686099618800750992[121] = 0.0;
   out_5686099618800750992[122] = 0.0;
   out_5686099618800750992[123] = 0.0;
   out_5686099618800750992[124] = 0.0;
   out_5686099618800750992[125] = 0.0;
   out_5686099618800750992[126] = 0.0;
   out_5686099618800750992[127] = 0.0;
   out_5686099618800750992[128] = 0.0;
   out_5686099618800750992[129] = 0.0;
   out_5686099618800750992[130] = 0.0;
   out_5686099618800750992[131] = 0.0;
   out_5686099618800750992[132] = 0.0;
   out_5686099618800750992[133] = 1.0;
   out_5686099618800750992[134] = 0.0;
   out_5686099618800750992[135] = 0.0;
   out_5686099618800750992[136] = 0.0;
   out_5686099618800750992[137] = 0.0;
   out_5686099618800750992[138] = 0.0;
   out_5686099618800750992[139] = 0.0;
   out_5686099618800750992[140] = 0.0;
   out_5686099618800750992[141] = 0.0;
   out_5686099618800750992[142] = 0.0;
   out_5686099618800750992[143] = 0.0;
   out_5686099618800750992[144] = 0.0;
   out_5686099618800750992[145] = 0.0;
   out_5686099618800750992[146] = 0.0;
   out_5686099618800750992[147] = 0.0;
   out_5686099618800750992[148] = 0.0;
   out_5686099618800750992[149] = 0.0;
   out_5686099618800750992[150] = 0.0;
   out_5686099618800750992[151] = 0.0;
   out_5686099618800750992[152] = 1.0;
   out_5686099618800750992[153] = 0.0;
   out_5686099618800750992[154] = 0.0;
   out_5686099618800750992[155] = 0.0;
   out_5686099618800750992[156] = 0.0;
   out_5686099618800750992[157] = 0.0;
   out_5686099618800750992[158] = 0.0;
   out_5686099618800750992[159] = 0.0;
   out_5686099618800750992[160] = 0.0;
   out_5686099618800750992[161] = 0.0;
   out_5686099618800750992[162] = 0.0;
   out_5686099618800750992[163] = 0.0;
   out_5686099618800750992[164] = 0.0;
   out_5686099618800750992[165] = 0.0;
   out_5686099618800750992[166] = 0.0;
   out_5686099618800750992[167] = 0.0;
   out_5686099618800750992[168] = 0.0;
   out_5686099618800750992[169] = 0.0;
   out_5686099618800750992[170] = 0.0;
   out_5686099618800750992[171] = 1.0;
   out_5686099618800750992[172] = 0.0;
   out_5686099618800750992[173] = 0.0;
   out_5686099618800750992[174] = 0.0;
   out_5686099618800750992[175] = 0.0;
   out_5686099618800750992[176] = 0.0;
   out_5686099618800750992[177] = 0.0;
   out_5686099618800750992[178] = 0.0;
   out_5686099618800750992[179] = 0.0;
   out_5686099618800750992[180] = 0.0;
   out_5686099618800750992[181] = 0.0;
   out_5686099618800750992[182] = 0.0;
   out_5686099618800750992[183] = 0.0;
   out_5686099618800750992[184] = 0.0;
   out_5686099618800750992[185] = 0.0;
   out_5686099618800750992[186] = 0.0;
   out_5686099618800750992[187] = 0.0;
   out_5686099618800750992[188] = 0.0;
   out_5686099618800750992[189] = 0.0;
   out_5686099618800750992[190] = 1.0;
   out_5686099618800750992[191] = 0.0;
   out_5686099618800750992[192] = 0.0;
   out_5686099618800750992[193] = 0.0;
   out_5686099618800750992[194] = 0.0;
   out_5686099618800750992[195] = 0.0;
   out_5686099618800750992[196] = 0.0;
   out_5686099618800750992[197] = 0.0;
   out_5686099618800750992[198] = 0.0;
   out_5686099618800750992[199] = 0.0;
   out_5686099618800750992[200] = 0.0;
   out_5686099618800750992[201] = 0.0;
   out_5686099618800750992[202] = 0.0;
   out_5686099618800750992[203] = 0.0;
   out_5686099618800750992[204] = 0.0;
   out_5686099618800750992[205] = 0.0;
   out_5686099618800750992[206] = 0.0;
   out_5686099618800750992[207] = 0.0;
   out_5686099618800750992[208] = 0.0;
   out_5686099618800750992[209] = 1.0;
   out_5686099618800750992[210] = 0.0;
   out_5686099618800750992[211] = 0.0;
   out_5686099618800750992[212] = 0.0;
   out_5686099618800750992[213] = 0.0;
   out_5686099618800750992[214] = 0.0;
   out_5686099618800750992[215] = 0.0;
   out_5686099618800750992[216] = 0.0;
   out_5686099618800750992[217] = 0.0;
   out_5686099618800750992[218] = 0.0;
   out_5686099618800750992[219] = 0.0;
   out_5686099618800750992[220] = 0.0;
   out_5686099618800750992[221] = 0.0;
   out_5686099618800750992[222] = 0.0;
   out_5686099618800750992[223] = 0.0;
   out_5686099618800750992[224] = 0.0;
   out_5686099618800750992[225] = 0.0;
   out_5686099618800750992[226] = 0.0;
   out_5686099618800750992[227] = 0.0;
   out_5686099618800750992[228] = 1.0;
   out_5686099618800750992[229] = 0.0;
   out_5686099618800750992[230] = 0.0;
   out_5686099618800750992[231] = 0.0;
   out_5686099618800750992[232] = 0.0;
   out_5686099618800750992[233] = 0.0;
   out_5686099618800750992[234] = 0.0;
   out_5686099618800750992[235] = 0.0;
   out_5686099618800750992[236] = 0.0;
   out_5686099618800750992[237] = 0.0;
   out_5686099618800750992[238] = 0.0;
   out_5686099618800750992[239] = 0.0;
   out_5686099618800750992[240] = 0.0;
   out_5686099618800750992[241] = 0.0;
   out_5686099618800750992[242] = 0.0;
   out_5686099618800750992[243] = 0.0;
   out_5686099618800750992[244] = 0.0;
   out_5686099618800750992[245] = 0.0;
   out_5686099618800750992[246] = 0.0;
   out_5686099618800750992[247] = 1.0;
   out_5686099618800750992[248] = 0.0;
   out_5686099618800750992[249] = 0.0;
   out_5686099618800750992[250] = 0.0;
   out_5686099618800750992[251] = 0.0;
   out_5686099618800750992[252] = 0.0;
   out_5686099618800750992[253] = 0.0;
   out_5686099618800750992[254] = 0.0;
   out_5686099618800750992[255] = 0.0;
   out_5686099618800750992[256] = 0.0;
   out_5686099618800750992[257] = 0.0;
   out_5686099618800750992[258] = 0.0;
   out_5686099618800750992[259] = 0.0;
   out_5686099618800750992[260] = 0.0;
   out_5686099618800750992[261] = 0.0;
   out_5686099618800750992[262] = 0.0;
   out_5686099618800750992[263] = 0.0;
   out_5686099618800750992[264] = 0.0;
   out_5686099618800750992[265] = 0.0;
   out_5686099618800750992[266] = 1.0;
   out_5686099618800750992[267] = 0.0;
   out_5686099618800750992[268] = 0.0;
   out_5686099618800750992[269] = 0.0;
   out_5686099618800750992[270] = 0.0;
   out_5686099618800750992[271] = 0.0;
   out_5686099618800750992[272] = 0.0;
   out_5686099618800750992[273] = 0.0;
   out_5686099618800750992[274] = 0.0;
   out_5686099618800750992[275] = 0.0;
   out_5686099618800750992[276] = 0.0;
   out_5686099618800750992[277] = 0.0;
   out_5686099618800750992[278] = 0.0;
   out_5686099618800750992[279] = 0.0;
   out_5686099618800750992[280] = 0.0;
   out_5686099618800750992[281] = 0.0;
   out_5686099618800750992[282] = 0.0;
   out_5686099618800750992[283] = 0.0;
   out_5686099618800750992[284] = 0.0;
   out_5686099618800750992[285] = 1.0;
   out_5686099618800750992[286] = 0.0;
   out_5686099618800750992[287] = 0.0;
   out_5686099618800750992[288] = 0.0;
   out_5686099618800750992[289] = 0.0;
   out_5686099618800750992[290] = 0.0;
   out_5686099618800750992[291] = 0.0;
   out_5686099618800750992[292] = 0.0;
   out_5686099618800750992[293] = 0.0;
   out_5686099618800750992[294] = 0.0;
   out_5686099618800750992[295] = 0.0;
   out_5686099618800750992[296] = 0.0;
   out_5686099618800750992[297] = 0.0;
   out_5686099618800750992[298] = 0.0;
   out_5686099618800750992[299] = 0.0;
   out_5686099618800750992[300] = 0.0;
   out_5686099618800750992[301] = 0.0;
   out_5686099618800750992[302] = 0.0;
   out_5686099618800750992[303] = 0.0;
   out_5686099618800750992[304] = 1.0;
   out_5686099618800750992[305] = 0.0;
   out_5686099618800750992[306] = 0.0;
   out_5686099618800750992[307] = 0.0;
   out_5686099618800750992[308] = 0.0;
   out_5686099618800750992[309] = 0.0;
   out_5686099618800750992[310] = 0.0;
   out_5686099618800750992[311] = 0.0;
   out_5686099618800750992[312] = 0.0;
   out_5686099618800750992[313] = 0.0;
   out_5686099618800750992[314] = 0.0;
   out_5686099618800750992[315] = 0.0;
   out_5686099618800750992[316] = 0.0;
   out_5686099618800750992[317] = 0.0;
   out_5686099618800750992[318] = 0.0;
   out_5686099618800750992[319] = 0.0;
   out_5686099618800750992[320] = 0.0;
   out_5686099618800750992[321] = 0.0;
   out_5686099618800750992[322] = 0.0;
   out_5686099618800750992[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_82798064477540568) {
   out_82798064477540568[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_82798064477540568[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_82798064477540568[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_82798064477540568[3] = dt*state[12] + state[3];
   out_82798064477540568[4] = dt*state[13] + state[4];
   out_82798064477540568[5] = dt*state[14] + state[5];
   out_82798064477540568[6] = state[6];
   out_82798064477540568[7] = state[7];
   out_82798064477540568[8] = state[8];
   out_82798064477540568[9] = state[9];
   out_82798064477540568[10] = state[10];
   out_82798064477540568[11] = state[11];
   out_82798064477540568[12] = state[12];
   out_82798064477540568[13] = state[13];
   out_82798064477540568[14] = state[14];
   out_82798064477540568[15] = state[15];
   out_82798064477540568[16] = state[16];
   out_82798064477540568[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4741621776122441571) {
   out_4741621776122441571[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4741621776122441571[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4741621776122441571[2] = 0;
   out_4741621776122441571[3] = 0;
   out_4741621776122441571[4] = 0;
   out_4741621776122441571[5] = 0;
   out_4741621776122441571[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4741621776122441571[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4741621776122441571[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4741621776122441571[9] = 0;
   out_4741621776122441571[10] = 0;
   out_4741621776122441571[11] = 0;
   out_4741621776122441571[12] = 0;
   out_4741621776122441571[13] = 0;
   out_4741621776122441571[14] = 0;
   out_4741621776122441571[15] = 0;
   out_4741621776122441571[16] = 0;
   out_4741621776122441571[17] = 0;
   out_4741621776122441571[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4741621776122441571[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4741621776122441571[20] = 0;
   out_4741621776122441571[21] = 0;
   out_4741621776122441571[22] = 0;
   out_4741621776122441571[23] = 0;
   out_4741621776122441571[24] = 0;
   out_4741621776122441571[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4741621776122441571[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4741621776122441571[27] = 0;
   out_4741621776122441571[28] = 0;
   out_4741621776122441571[29] = 0;
   out_4741621776122441571[30] = 0;
   out_4741621776122441571[31] = 0;
   out_4741621776122441571[32] = 0;
   out_4741621776122441571[33] = 0;
   out_4741621776122441571[34] = 0;
   out_4741621776122441571[35] = 0;
   out_4741621776122441571[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4741621776122441571[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4741621776122441571[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4741621776122441571[39] = 0;
   out_4741621776122441571[40] = 0;
   out_4741621776122441571[41] = 0;
   out_4741621776122441571[42] = 0;
   out_4741621776122441571[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4741621776122441571[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4741621776122441571[45] = 0;
   out_4741621776122441571[46] = 0;
   out_4741621776122441571[47] = 0;
   out_4741621776122441571[48] = 0;
   out_4741621776122441571[49] = 0;
   out_4741621776122441571[50] = 0;
   out_4741621776122441571[51] = 0;
   out_4741621776122441571[52] = 0;
   out_4741621776122441571[53] = 0;
   out_4741621776122441571[54] = 0;
   out_4741621776122441571[55] = 0;
   out_4741621776122441571[56] = 0;
   out_4741621776122441571[57] = 1;
   out_4741621776122441571[58] = 0;
   out_4741621776122441571[59] = 0;
   out_4741621776122441571[60] = 0;
   out_4741621776122441571[61] = 0;
   out_4741621776122441571[62] = 0;
   out_4741621776122441571[63] = 0;
   out_4741621776122441571[64] = 0;
   out_4741621776122441571[65] = 0;
   out_4741621776122441571[66] = dt;
   out_4741621776122441571[67] = 0;
   out_4741621776122441571[68] = 0;
   out_4741621776122441571[69] = 0;
   out_4741621776122441571[70] = 0;
   out_4741621776122441571[71] = 0;
   out_4741621776122441571[72] = 0;
   out_4741621776122441571[73] = 0;
   out_4741621776122441571[74] = 0;
   out_4741621776122441571[75] = 0;
   out_4741621776122441571[76] = 1;
   out_4741621776122441571[77] = 0;
   out_4741621776122441571[78] = 0;
   out_4741621776122441571[79] = 0;
   out_4741621776122441571[80] = 0;
   out_4741621776122441571[81] = 0;
   out_4741621776122441571[82] = 0;
   out_4741621776122441571[83] = 0;
   out_4741621776122441571[84] = 0;
   out_4741621776122441571[85] = dt;
   out_4741621776122441571[86] = 0;
   out_4741621776122441571[87] = 0;
   out_4741621776122441571[88] = 0;
   out_4741621776122441571[89] = 0;
   out_4741621776122441571[90] = 0;
   out_4741621776122441571[91] = 0;
   out_4741621776122441571[92] = 0;
   out_4741621776122441571[93] = 0;
   out_4741621776122441571[94] = 0;
   out_4741621776122441571[95] = 1;
   out_4741621776122441571[96] = 0;
   out_4741621776122441571[97] = 0;
   out_4741621776122441571[98] = 0;
   out_4741621776122441571[99] = 0;
   out_4741621776122441571[100] = 0;
   out_4741621776122441571[101] = 0;
   out_4741621776122441571[102] = 0;
   out_4741621776122441571[103] = 0;
   out_4741621776122441571[104] = dt;
   out_4741621776122441571[105] = 0;
   out_4741621776122441571[106] = 0;
   out_4741621776122441571[107] = 0;
   out_4741621776122441571[108] = 0;
   out_4741621776122441571[109] = 0;
   out_4741621776122441571[110] = 0;
   out_4741621776122441571[111] = 0;
   out_4741621776122441571[112] = 0;
   out_4741621776122441571[113] = 0;
   out_4741621776122441571[114] = 1;
   out_4741621776122441571[115] = 0;
   out_4741621776122441571[116] = 0;
   out_4741621776122441571[117] = 0;
   out_4741621776122441571[118] = 0;
   out_4741621776122441571[119] = 0;
   out_4741621776122441571[120] = 0;
   out_4741621776122441571[121] = 0;
   out_4741621776122441571[122] = 0;
   out_4741621776122441571[123] = 0;
   out_4741621776122441571[124] = 0;
   out_4741621776122441571[125] = 0;
   out_4741621776122441571[126] = 0;
   out_4741621776122441571[127] = 0;
   out_4741621776122441571[128] = 0;
   out_4741621776122441571[129] = 0;
   out_4741621776122441571[130] = 0;
   out_4741621776122441571[131] = 0;
   out_4741621776122441571[132] = 0;
   out_4741621776122441571[133] = 1;
   out_4741621776122441571[134] = 0;
   out_4741621776122441571[135] = 0;
   out_4741621776122441571[136] = 0;
   out_4741621776122441571[137] = 0;
   out_4741621776122441571[138] = 0;
   out_4741621776122441571[139] = 0;
   out_4741621776122441571[140] = 0;
   out_4741621776122441571[141] = 0;
   out_4741621776122441571[142] = 0;
   out_4741621776122441571[143] = 0;
   out_4741621776122441571[144] = 0;
   out_4741621776122441571[145] = 0;
   out_4741621776122441571[146] = 0;
   out_4741621776122441571[147] = 0;
   out_4741621776122441571[148] = 0;
   out_4741621776122441571[149] = 0;
   out_4741621776122441571[150] = 0;
   out_4741621776122441571[151] = 0;
   out_4741621776122441571[152] = 1;
   out_4741621776122441571[153] = 0;
   out_4741621776122441571[154] = 0;
   out_4741621776122441571[155] = 0;
   out_4741621776122441571[156] = 0;
   out_4741621776122441571[157] = 0;
   out_4741621776122441571[158] = 0;
   out_4741621776122441571[159] = 0;
   out_4741621776122441571[160] = 0;
   out_4741621776122441571[161] = 0;
   out_4741621776122441571[162] = 0;
   out_4741621776122441571[163] = 0;
   out_4741621776122441571[164] = 0;
   out_4741621776122441571[165] = 0;
   out_4741621776122441571[166] = 0;
   out_4741621776122441571[167] = 0;
   out_4741621776122441571[168] = 0;
   out_4741621776122441571[169] = 0;
   out_4741621776122441571[170] = 0;
   out_4741621776122441571[171] = 1;
   out_4741621776122441571[172] = 0;
   out_4741621776122441571[173] = 0;
   out_4741621776122441571[174] = 0;
   out_4741621776122441571[175] = 0;
   out_4741621776122441571[176] = 0;
   out_4741621776122441571[177] = 0;
   out_4741621776122441571[178] = 0;
   out_4741621776122441571[179] = 0;
   out_4741621776122441571[180] = 0;
   out_4741621776122441571[181] = 0;
   out_4741621776122441571[182] = 0;
   out_4741621776122441571[183] = 0;
   out_4741621776122441571[184] = 0;
   out_4741621776122441571[185] = 0;
   out_4741621776122441571[186] = 0;
   out_4741621776122441571[187] = 0;
   out_4741621776122441571[188] = 0;
   out_4741621776122441571[189] = 0;
   out_4741621776122441571[190] = 1;
   out_4741621776122441571[191] = 0;
   out_4741621776122441571[192] = 0;
   out_4741621776122441571[193] = 0;
   out_4741621776122441571[194] = 0;
   out_4741621776122441571[195] = 0;
   out_4741621776122441571[196] = 0;
   out_4741621776122441571[197] = 0;
   out_4741621776122441571[198] = 0;
   out_4741621776122441571[199] = 0;
   out_4741621776122441571[200] = 0;
   out_4741621776122441571[201] = 0;
   out_4741621776122441571[202] = 0;
   out_4741621776122441571[203] = 0;
   out_4741621776122441571[204] = 0;
   out_4741621776122441571[205] = 0;
   out_4741621776122441571[206] = 0;
   out_4741621776122441571[207] = 0;
   out_4741621776122441571[208] = 0;
   out_4741621776122441571[209] = 1;
   out_4741621776122441571[210] = 0;
   out_4741621776122441571[211] = 0;
   out_4741621776122441571[212] = 0;
   out_4741621776122441571[213] = 0;
   out_4741621776122441571[214] = 0;
   out_4741621776122441571[215] = 0;
   out_4741621776122441571[216] = 0;
   out_4741621776122441571[217] = 0;
   out_4741621776122441571[218] = 0;
   out_4741621776122441571[219] = 0;
   out_4741621776122441571[220] = 0;
   out_4741621776122441571[221] = 0;
   out_4741621776122441571[222] = 0;
   out_4741621776122441571[223] = 0;
   out_4741621776122441571[224] = 0;
   out_4741621776122441571[225] = 0;
   out_4741621776122441571[226] = 0;
   out_4741621776122441571[227] = 0;
   out_4741621776122441571[228] = 1;
   out_4741621776122441571[229] = 0;
   out_4741621776122441571[230] = 0;
   out_4741621776122441571[231] = 0;
   out_4741621776122441571[232] = 0;
   out_4741621776122441571[233] = 0;
   out_4741621776122441571[234] = 0;
   out_4741621776122441571[235] = 0;
   out_4741621776122441571[236] = 0;
   out_4741621776122441571[237] = 0;
   out_4741621776122441571[238] = 0;
   out_4741621776122441571[239] = 0;
   out_4741621776122441571[240] = 0;
   out_4741621776122441571[241] = 0;
   out_4741621776122441571[242] = 0;
   out_4741621776122441571[243] = 0;
   out_4741621776122441571[244] = 0;
   out_4741621776122441571[245] = 0;
   out_4741621776122441571[246] = 0;
   out_4741621776122441571[247] = 1;
   out_4741621776122441571[248] = 0;
   out_4741621776122441571[249] = 0;
   out_4741621776122441571[250] = 0;
   out_4741621776122441571[251] = 0;
   out_4741621776122441571[252] = 0;
   out_4741621776122441571[253] = 0;
   out_4741621776122441571[254] = 0;
   out_4741621776122441571[255] = 0;
   out_4741621776122441571[256] = 0;
   out_4741621776122441571[257] = 0;
   out_4741621776122441571[258] = 0;
   out_4741621776122441571[259] = 0;
   out_4741621776122441571[260] = 0;
   out_4741621776122441571[261] = 0;
   out_4741621776122441571[262] = 0;
   out_4741621776122441571[263] = 0;
   out_4741621776122441571[264] = 0;
   out_4741621776122441571[265] = 0;
   out_4741621776122441571[266] = 1;
   out_4741621776122441571[267] = 0;
   out_4741621776122441571[268] = 0;
   out_4741621776122441571[269] = 0;
   out_4741621776122441571[270] = 0;
   out_4741621776122441571[271] = 0;
   out_4741621776122441571[272] = 0;
   out_4741621776122441571[273] = 0;
   out_4741621776122441571[274] = 0;
   out_4741621776122441571[275] = 0;
   out_4741621776122441571[276] = 0;
   out_4741621776122441571[277] = 0;
   out_4741621776122441571[278] = 0;
   out_4741621776122441571[279] = 0;
   out_4741621776122441571[280] = 0;
   out_4741621776122441571[281] = 0;
   out_4741621776122441571[282] = 0;
   out_4741621776122441571[283] = 0;
   out_4741621776122441571[284] = 0;
   out_4741621776122441571[285] = 1;
   out_4741621776122441571[286] = 0;
   out_4741621776122441571[287] = 0;
   out_4741621776122441571[288] = 0;
   out_4741621776122441571[289] = 0;
   out_4741621776122441571[290] = 0;
   out_4741621776122441571[291] = 0;
   out_4741621776122441571[292] = 0;
   out_4741621776122441571[293] = 0;
   out_4741621776122441571[294] = 0;
   out_4741621776122441571[295] = 0;
   out_4741621776122441571[296] = 0;
   out_4741621776122441571[297] = 0;
   out_4741621776122441571[298] = 0;
   out_4741621776122441571[299] = 0;
   out_4741621776122441571[300] = 0;
   out_4741621776122441571[301] = 0;
   out_4741621776122441571[302] = 0;
   out_4741621776122441571[303] = 0;
   out_4741621776122441571[304] = 1;
   out_4741621776122441571[305] = 0;
   out_4741621776122441571[306] = 0;
   out_4741621776122441571[307] = 0;
   out_4741621776122441571[308] = 0;
   out_4741621776122441571[309] = 0;
   out_4741621776122441571[310] = 0;
   out_4741621776122441571[311] = 0;
   out_4741621776122441571[312] = 0;
   out_4741621776122441571[313] = 0;
   out_4741621776122441571[314] = 0;
   out_4741621776122441571[315] = 0;
   out_4741621776122441571[316] = 0;
   out_4741621776122441571[317] = 0;
   out_4741621776122441571[318] = 0;
   out_4741621776122441571[319] = 0;
   out_4741621776122441571[320] = 0;
   out_4741621776122441571[321] = 0;
   out_4741621776122441571[322] = 0;
   out_4741621776122441571[323] = 1;
}
void h_4(double *state, double *unused, double *out_3393757207289128751) {
   out_3393757207289128751[0] = state[6] + state[9];
   out_3393757207289128751[1] = state[7] + state[10];
   out_3393757207289128751[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3052096613282238146) {
   out_3052096613282238146[0] = 0;
   out_3052096613282238146[1] = 0;
   out_3052096613282238146[2] = 0;
   out_3052096613282238146[3] = 0;
   out_3052096613282238146[4] = 0;
   out_3052096613282238146[5] = 0;
   out_3052096613282238146[6] = 1;
   out_3052096613282238146[7] = 0;
   out_3052096613282238146[8] = 0;
   out_3052096613282238146[9] = 1;
   out_3052096613282238146[10] = 0;
   out_3052096613282238146[11] = 0;
   out_3052096613282238146[12] = 0;
   out_3052096613282238146[13] = 0;
   out_3052096613282238146[14] = 0;
   out_3052096613282238146[15] = 0;
   out_3052096613282238146[16] = 0;
   out_3052096613282238146[17] = 0;
   out_3052096613282238146[18] = 0;
   out_3052096613282238146[19] = 0;
   out_3052096613282238146[20] = 0;
   out_3052096613282238146[21] = 0;
   out_3052096613282238146[22] = 0;
   out_3052096613282238146[23] = 0;
   out_3052096613282238146[24] = 0;
   out_3052096613282238146[25] = 1;
   out_3052096613282238146[26] = 0;
   out_3052096613282238146[27] = 0;
   out_3052096613282238146[28] = 1;
   out_3052096613282238146[29] = 0;
   out_3052096613282238146[30] = 0;
   out_3052096613282238146[31] = 0;
   out_3052096613282238146[32] = 0;
   out_3052096613282238146[33] = 0;
   out_3052096613282238146[34] = 0;
   out_3052096613282238146[35] = 0;
   out_3052096613282238146[36] = 0;
   out_3052096613282238146[37] = 0;
   out_3052096613282238146[38] = 0;
   out_3052096613282238146[39] = 0;
   out_3052096613282238146[40] = 0;
   out_3052096613282238146[41] = 0;
   out_3052096613282238146[42] = 0;
   out_3052096613282238146[43] = 0;
   out_3052096613282238146[44] = 1;
   out_3052096613282238146[45] = 0;
   out_3052096613282238146[46] = 0;
   out_3052096613282238146[47] = 1;
   out_3052096613282238146[48] = 0;
   out_3052096613282238146[49] = 0;
   out_3052096613282238146[50] = 0;
   out_3052096613282238146[51] = 0;
   out_3052096613282238146[52] = 0;
   out_3052096613282238146[53] = 0;
}
void h_10(double *state, double *unused, double *out_6888656723595193703) {
   out_6888656723595193703[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6888656723595193703[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6888656723595193703[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_645130077988724148) {
   out_645130077988724148[0] = 0;
   out_645130077988724148[1] = 9.8100000000000005*cos(state[1]);
   out_645130077988724148[2] = 0;
   out_645130077988724148[3] = 0;
   out_645130077988724148[4] = -state[8];
   out_645130077988724148[5] = state[7];
   out_645130077988724148[6] = 0;
   out_645130077988724148[7] = state[5];
   out_645130077988724148[8] = -state[4];
   out_645130077988724148[9] = 0;
   out_645130077988724148[10] = 0;
   out_645130077988724148[11] = 0;
   out_645130077988724148[12] = 1;
   out_645130077988724148[13] = 0;
   out_645130077988724148[14] = 0;
   out_645130077988724148[15] = 1;
   out_645130077988724148[16] = 0;
   out_645130077988724148[17] = 0;
   out_645130077988724148[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_645130077988724148[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_645130077988724148[20] = 0;
   out_645130077988724148[21] = state[8];
   out_645130077988724148[22] = 0;
   out_645130077988724148[23] = -state[6];
   out_645130077988724148[24] = -state[5];
   out_645130077988724148[25] = 0;
   out_645130077988724148[26] = state[3];
   out_645130077988724148[27] = 0;
   out_645130077988724148[28] = 0;
   out_645130077988724148[29] = 0;
   out_645130077988724148[30] = 0;
   out_645130077988724148[31] = 1;
   out_645130077988724148[32] = 0;
   out_645130077988724148[33] = 0;
   out_645130077988724148[34] = 1;
   out_645130077988724148[35] = 0;
   out_645130077988724148[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_645130077988724148[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_645130077988724148[38] = 0;
   out_645130077988724148[39] = -state[7];
   out_645130077988724148[40] = state[6];
   out_645130077988724148[41] = 0;
   out_645130077988724148[42] = state[4];
   out_645130077988724148[43] = -state[3];
   out_645130077988724148[44] = 0;
   out_645130077988724148[45] = 0;
   out_645130077988724148[46] = 0;
   out_645130077988724148[47] = 0;
   out_645130077988724148[48] = 0;
   out_645130077988724148[49] = 0;
   out_645130077988724148[50] = 1;
   out_645130077988724148[51] = 0;
   out_645130077988724148[52] = 0;
   out_645130077988724148[53] = 1;
}
void h_13(double *state, double *unused, double *out_1360105343668021628) {
   out_1360105343668021628[0] = state[3];
   out_1360105343668021628[1] = state[4];
   out_1360105343668021628[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6264370438614570947) {
   out_6264370438614570947[0] = 0;
   out_6264370438614570947[1] = 0;
   out_6264370438614570947[2] = 0;
   out_6264370438614570947[3] = 1;
   out_6264370438614570947[4] = 0;
   out_6264370438614570947[5] = 0;
   out_6264370438614570947[6] = 0;
   out_6264370438614570947[7] = 0;
   out_6264370438614570947[8] = 0;
   out_6264370438614570947[9] = 0;
   out_6264370438614570947[10] = 0;
   out_6264370438614570947[11] = 0;
   out_6264370438614570947[12] = 0;
   out_6264370438614570947[13] = 0;
   out_6264370438614570947[14] = 0;
   out_6264370438614570947[15] = 0;
   out_6264370438614570947[16] = 0;
   out_6264370438614570947[17] = 0;
   out_6264370438614570947[18] = 0;
   out_6264370438614570947[19] = 0;
   out_6264370438614570947[20] = 0;
   out_6264370438614570947[21] = 0;
   out_6264370438614570947[22] = 1;
   out_6264370438614570947[23] = 0;
   out_6264370438614570947[24] = 0;
   out_6264370438614570947[25] = 0;
   out_6264370438614570947[26] = 0;
   out_6264370438614570947[27] = 0;
   out_6264370438614570947[28] = 0;
   out_6264370438614570947[29] = 0;
   out_6264370438614570947[30] = 0;
   out_6264370438614570947[31] = 0;
   out_6264370438614570947[32] = 0;
   out_6264370438614570947[33] = 0;
   out_6264370438614570947[34] = 0;
   out_6264370438614570947[35] = 0;
   out_6264370438614570947[36] = 0;
   out_6264370438614570947[37] = 0;
   out_6264370438614570947[38] = 0;
   out_6264370438614570947[39] = 0;
   out_6264370438614570947[40] = 0;
   out_6264370438614570947[41] = 1;
   out_6264370438614570947[42] = 0;
   out_6264370438614570947[43] = 0;
   out_6264370438614570947[44] = 0;
   out_6264370438614570947[45] = 0;
   out_6264370438614570947[46] = 0;
   out_6264370438614570947[47] = 0;
   out_6264370438614570947[48] = 0;
   out_6264370438614570947[49] = 0;
   out_6264370438614570947[50] = 0;
   out_6264370438614570947[51] = 0;
   out_6264370438614570947[52] = 0;
   out_6264370438614570947[53] = 0;
}
void h_14(double *state, double *unused, double *out_8323945454987974893) {
   out_8323945454987974893[0] = state[6];
   out_8323945454987974893[1] = state[7];
   out_8323945454987974893[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7015337469621722675) {
   out_7015337469621722675[0] = 0;
   out_7015337469621722675[1] = 0;
   out_7015337469621722675[2] = 0;
   out_7015337469621722675[3] = 0;
   out_7015337469621722675[4] = 0;
   out_7015337469621722675[5] = 0;
   out_7015337469621722675[6] = 1;
   out_7015337469621722675[7] = 0;
   out_7015337469621722675[8] = 0;
   out_7015337469621722675[9] = 0;
   out_7015337469621722675[10] = 0;
   out_7015337469621722675[11] = 0;
   out_7015337469621722675[12] = 0;
   out_7015337469621722675[13] = 0;
   out_7015337469621722675[14] = 0;
   out_7015337469621722675[15] = 0;
   out_7015337469621722675[16] = 0;
   out_7015337469621722675[17] = 0;
   out_7015337469621722675[18] = 0;
   out_7015337469621722675[19] = 0;
   out_7015337469621722675[20] = 0;
   out_7015337469621722675[21] = 0;
   out_7015337469621722675[22] = 0;
   out_7015337469621722675[23] = 0;
   out_7015337469621722675[24] = 0;
   out_7015337469621722675[25] = 1;
   out_7015337469621722675[26] = 0;
   out_7015337469621722675[27] = 0;
   out_7015337469621722675[28] = 0;
   out_7015337469621722675[29] = 0;
   out_7015337469621722675[30] = 0;
   out_7015337469621722675[31] = 0;
   out_7015337469621722675[32] = 0;
   out_7015337469621722675[33] = 0;
   out_7015337469621722675[34] = 0;
   out_7015337469621722675[35] = 0;
   out_7015337469621722675[36] = 0;
   out_7015337469621722675[37] = 0;
   out_7015337469621722675[38] = 0;
   out_7015337469621722675[39] = 0;
   out_7015337469621722675[40] = 0;
   out_7015337469621722675[41] = 0;
   out_7015337469621722675[42] = 0;
   out_7015337469621722675[43] = 0;
   out_7015337469621722675[44] = 1;
   out_7015337469621722675[45] = 0;
   out_7015337469621722675[46] = 0;
   out_7015337469621722675[47] = 0;
   out_7015337469621722675[48] = 0;
   out_7015337469621722675[49] = 0;
   out_7015337469621722675[50] = 0;
   out_7015337469621722675[51] = 0;
   out_7015337469621722675[52] = 0;
   out_7015337469621722675[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3966371646564414580) {
  err_fun(nom_x, delta_x, out_3966371646564414580);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6730482852019513177) {
  inv_err_fun(nom_x, true_x, out_6730482852019513177);
}
void pose_H_mod_fun(double *state, double *out_5686099618800750992) {
  H_mod_fun(state, out_5686099618800750992);
}
void pose_f_fun(double *state, double dt, double *out_82798064477540568) {
  f_fun(state,  dt, out_82798064477540568);
}
void pose_F_fun(double *state, double dt, double *out_4741621776122441571) {
  F_fun(state,  dt, out_4741621776122441571);
}
void pose_h_4(double *state, double *unused, double *out_3393757207289128751) {
  h_4(state, unused, out_3393757207289128751);
}
void pose_H_4(double *state, double *unused, double *out_3052096613282238146) {
  H_4(state, unused, out_3052096613282238146);
}
void pose_h_10(double *state, double *unused, double *out_6888656723595193703) {
  h_10(state, unused, out_6888656723595193703);
}
void pose_H_10(double *state, double *unused, double *out_645130077988724148) {
  H_10(state, unused, out_645130077988724148);
}
void pose_h_13(double *state, double *unused, double *out_1360105343668021628) {
  h_13(state, unused, out_1360105343668021628);
}
void pose_H_13(double *state, double *unused, double *out_6264370438614570947) {
  H_13(state, unused, out_6264370438614570947);
}
void pose_h_14(double *state, double *unused, double *out_8323945454987974893) {
  h_14(state, unused, out_8323945454987974893);
}
void pose_H_14(double *state, double *unused, double *out_7015337469621722675) {
  H_14(state, unused, out_7015337469621722675);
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
