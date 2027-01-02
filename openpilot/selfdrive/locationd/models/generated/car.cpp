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
void err_fun(double *nom_x, double *delta_x, double *out_4612560770263500345) {
   out_4612560770263500345[0] = delta_x[0] + nom_x[0];
   out_4612560770263500345[1] = delta_x[1] + nom_x[1];
   out_4612560770263500345[2] = delta_x[2] + nom_x[2];
   out_4612560770263500345[3] = delta_x[3] + nom_x[3];
   out_4612560770263500345[4] = delta_x[4] + nom_x[4];
   out_4612560770263500345[5] = delta_x[5] + nom_x[5];
   out_4612560770263500345[6] = delta_x[6] + nom_x[6];
   out_4612560770263500345[7] = delta_x[7] + nom_x[7];
   out_4612560770263500345[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2207128474742942524) {
   out_2207128474742942524[0] = -nom_x[0] + true_x[0];
   out_2207128474742942524[1] = -nom_x[1] + true_x[1];
   out_2207128474742942524[2] = -nom_x[2] + true_x[2];
   out_2207128474742942524[3] = -nom_x[3] + true_x[3];
   out_2207128474742942524[4] = -nom_x[4] + true_x[4];
   out_2207128474742942524[5] = -nom_x[5] + true_x[5];
   out_2207128474742942524[6] = -nom_x[6] + true_x[6];
   out_2207128474742942524[7] = -nom_x[7] + true_x[7];
   out_2207128474742942524[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7188344453142731601) {
   out_7188344453142731601[0] = 1.0;
   out_7188344453142731601[1] = 0.0;
   out_7188344453142731601[2] = 0.0;
   out_7188344453142731601[3] = 0.0;
   out_7188344453142731601[4] = 0.0;
   out_7188344453142731601[5] = 0.0;
   out_7188344453142731601[6] = 0.0;
   out_7188344453142731601[7] = 0.0;
   out_7188344453142731601[8] = 0.0;
   out_7188344453142731601[9] = 0.0;
   out_7188344453142731601[10] = 1.0;
   out_7188344453142731601[11] = 0.0;
   out_7188344453142731601[12] = 0.0;
   out_7188344453142731601[13] = 0.0;
   out_7188344453142731601[14] = 0.0;
   out_7188344453142731601[15] = 0.0;
   out_7188344453142731601[16] = 0.0;
   out_7188344453142731601[17] = 0.0;
   out_7188344453142731601[18] = 0.0;
   out_7188344453142731601[19] = 0.0;
   out_7188344453142731601[20] = 1.0;
   out_7188344453142731601[21] = 0.0;
   out_7188344453142731601[22] = 0.0;
   out_7188344453142731601[23] = 0.0;
   out_7188344453142731601[24] = 0.0;
   out_7188344453142731601[25] = 0.0;
   out_7188344453142731601[26] = 0.0;
   out_7188344453142731601[27] = 0.0;
   out_7188344453142731601[28] = 0.0;
   out_7188344453142731601[29] = 0.0;
   out_7188344453142731601[30] = 1.0;
   out_7188344453142731601[31] = 0.0;
   out_7188344453142731601[32] = 0.0;
   out_7188344453142731601[33] = 0.0;
   out_7188344453142731601[34] = 0.0;
   out_7188344453142731601[35] = 0.0;
   out_7188344453142731601[36] = 0.0;
   out_7188344453142731601[37] = 0.0;
   out_7188344453142731601[38] = 0.0;
   out_7188344453142731601[39] = 0.0;
   out_7188344453142731601[40] = 1.0;
   out_7188344453142731601[41] = 0.0;
   out_7188344453142731601[42] = 0.0;
   out_7188344453142731601[43] = 0.0;
   out_7188344453142731601[44] = 0.0;
   out_7188344453142731601[45] = 0.0;
   out_7188344453142731601[46] = 0.0;
   out_7188344453142731601[47] = 0.0;
   out_7188344453142731601[48] = 0.0;
   out_7188344453142731601[49] = 0.0;
   out_7188344453142731601[50] = 1.0;
   out_7188344453142731601[51] = 0.0;
   out_7188344453142731601[52] = 0.0;
   out_7188344453142731601[53] = 0.0;
   out_7188344453142731601[54] = 0.0;
   out_7188344453142731601[55] = 0.0;
   out_7188344453142731601[56] = 0.0;
   out_7188344453142731601[57] = 0.0;
   out_7188344453142731601[58] = 0.0;
   out_7188344453142731601[59] = 0.0;
   out_7188344453142731601[60] = 1.0;
   out_7188344453142731601[61] = 0.0;
   out_7188344453142731601[62] = 0.0;
   out_7188344453142731601[63] = 0.0;
   out_7188344453142731601[64] = 0.0;
   out_7188344453142731601[65] = 0.0;
   out_7188344453142731601[66] = 0.0;
   out_7188344453142731601[67] = 0.0;
   out_7188344453142731601[68] = 0.0;
   out_7188344453142731601[69] = 0.0;
   out_7188344453142731601[70] = 1.0;
   out_7188344453142731601[71] = 0.0;
   out_7188344453142731601[72] = 0.0;
   out_7188344453142731601[73] = 0.0;
   out_7188344453142731601[74] = 0.0;
   out_7188344453142731601[75] = 0.0;
   out_7188344453142731601[76] = 0.0;
   out_7188344453142731601[77] = 0.0;
   out_7188344453142731601[78] = 0.0;
   out_7188344453142731601[79] = 0.0;
   out_7188344453142731601[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4767909582782701122) {
   out_4767909582782701122[0] = state[0];
   out_4767909582782701122[1] = state[1];
   out_4767909582782701122[2] = state[2];
   out_4767909582782701122[3] = state[3];
   out_4767909582782701122[4] = state[4];
   out_4767909582782701122[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4767909582782701122[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4767909582782701122[7] = state[7];
   out_4767909582782701122[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6606748472577733038) {
   out_6606748472577733038[0] = 1;
   out_6606748472577733038[1] = 0;
   out_6606748472577733038[2] = 0;
   out_6606748472577733038[3] = 0;
   out_6606748472577733038[4] = 0;
   out_6606748472577733038[5] = 0;
   out_6606748472577733038[6] = 0;
   out_6606748472577733038[7] = 0;
   out_6606748472577733038[8] = 0;
   out_6606748472577733038[9] = 0;
   out_6606748472577733038[10] = 1;
   out_6606748472577733038[11] = 0;
   out_6606748472577733038[12] = 0;
   out_6606748472577733038[13] = 0;
   out_6606748472577733038[14] = 0;
   out_6606748472577733038[15] = 0;
   out_6606748472577733038[16] = 0;
   out_6606748472577733038[17] = 0;
   out_6606748472577733038[18] = 0;
   out_6606748472577733038[19] = 0;
   out_6606748472577733038[20] = 1;
   out_6606748472577733038[21] = 0;
   out_6606748472577733038[22] = 0;
   out_6606748472577733038[23] = 0;
   out_6606748472577733038[24] = 0;
   out_6606748472577733038[25] = 0;
   out_6606748472577733038[26] = 0;
   out_6606748472577733038[27] = 0;
   out_6606748472577733038[28] = 0;
   out_6606748472577733038[29] = 0;
   out_6606748472577733038[30] = 1;
   out_6606748472577733038[31] = 0;
   out_6606748472577733038[32] = 0;
   out_6606748472577733038[33] = 0;
   out_6606748472577733038[34] = 0;
   out_6606748472577733038[35] = 0;
   out_6606748472577733038[36] = 0;
   out_6606748472577733038[37] = 0;
   out_6606748472577733038[38] = 0;
   out_6606748472577733038[39] = 0;
   out_6606748472577733038[40] = 1;
   out_6606748472577733038[41] = 0;
   out_6606748472577733038[42] = 0;
   out_6606748472577733038[43] = 0;
   out_6606748472577733038[44] = 0;
   out_6606748472577733038[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6606748472577733038[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6606748472577733038[47] = -dt*stiffness_front*state[0]/state[1];
   out_6606748472577733038[48] = -dt*stiffness_front*state[0]/state[1];
   out_6606748472577733038[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6606748472577733038[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6606748472577733038[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6606748472577733038[52] = dt*stiffness_front*state[0]/state[1];
   out_6606748472577733038[53] = -9.8100000000000005*dt;
   out_6606748472577733038[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6606748472577733038[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6606748472577733038[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6606748472577733038[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6606748472577733038[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6606748472577733038[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6606748472577733038[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6606748472577733038[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6606748472577733038[62] = 0;
   out_6606748472577733038[63] = 0;
   out_6606748472577733038[64] = 0;
   out_6606748472577733038[65] = 0;
   out_6606748472577733038[66] = 0;
   out_6606748472577733038[67] = 0;
   out_6606748472577733038[68] = 0;
   out_6606748472577733038[69] = 0;
   out_6606748472577733038[70] = 1;
   out_6606748472577733038[71] = 0;
   out_6606748472577733038[72] = 0;
   out_6606748472577733038[73] = 0;
   out_6606748472577733038[74] = 0;
   out_6606748472577733038[75] = 0;
   out_6606748472577733038[76] = 0;
   out_6606748472577733038[77] = 0;
   out_6606748472577733038[78] = 0;
   out_6606748472577733038[79] = 0;
   out_6606748472577733038[80] = 1;
}
void h_25(double *state, double *unused, double *out_8562163348642711846) {
   out_8562163348642711846[0] = state[6];
}
void H_25(double *state, double *unused, double *out_691321493252701650) {
   out_691321493252701650[0] = 0;
   out_691321493252701650[1] = 0;
   out_691321493252701650[2] = 0;
   out_691321493252701650[3] = 0;
   out_691321493252701650[4] = 0;
   out_691321493252701650[5] = 0;
   out_691321493252701650[6] = 1;
   out_691321493252701650[7] = 0;
   out_691321493252701650[8] = 0;
}
void h_24(double *state, double *unused, double *out_8959516930890090159) {
   out_8959516930890090159[0] = state[4];
   out_8959516930890090159[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8538675504126723712) {
   out_8538675504126723712[0] = 0;
   out_8538675504126723712[1] = 0;
   out_8538675504126723712[2] = 0;
   out_8538675504126723712[3] = 0;
   out_8538675504126723712[4] = 1;
   out_8538675504126723712[5] = 0;
   out_8538675504126723712[6] = 0;
   out_8538675504126723712[7] = 0;
   out_8538675504126723712[8] = 0;
   out_8538675504126723712[9] = 0;
   out_8538675504126723712[10] = 0;
   out_8538675504126723712[11] = 0;
   out_8538675504126723712[12] = 0;
   out_8538675504126723712[13] = 0;
   out_8538675504126723712[14] = 1;
   out_8538675504126723712[15] = 0;
   out_8538675504126723712[16] = 0;
   out_8538675504126723712[17] = 0;
}
void h_30(double *state, double *unused, double *out_3316895759408677184) {
   out_3316895759408677184[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3836374836874906548) {
   out_3836374836874906548[0] = 0;
   out_3836374836874906548[1] = 0;
   out_3836374836874906548[2] = 0;
   out_3836374836874906548[3] = 0;
   out_3836374836874906548[4] = 1;
   out_3836374836874906548[5] = 0;
   out_3836374836874906548[6] = 0;
   out_3836374836874906548[7] = 0;
   out_3836374836874906548[8] = 0;
}
void h_26(double *state, double *unused, double *out_4260405612310339619) {
   out_4260405612310339619[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3050181825621354574) {
   out_3050181825621354574[0] = 0;
   out_3050181825621354574[1] = 0;
   out_3050181825621354574[2] = 0;
   out_3050181825621354574[3] = 0;
   out_3050181825621354574[4] = 0;
   out_3050181825621354574[5] = 0;
   out_3050181825621354574[6] = 0;
   out_3050181825621354574[7] = 1;
   out_3050181825621354574[8] = 0;
}
void h_27(double *state, double *unused, double *out_1127019914214011033) {
   out_1127019914214011033[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6011138148675331459) {
   out_6011138148675331459[0] = 0;
   out_6011138148675331459[1] = 0;
   out_6011138148675331459[2] = 0;
   out_6011138148675331459[3] = 1;
   out_6011138148675331459[4] = 0;
   out_6011138148675331459[5] = 0;
   out_6011138148675331459[6] = 0;
   out_6011138148675331459[7] = 0;
   out_6011138148675331459[8] = 0;
}
void h_29(double *state, double *unused, double *out_6333538850034877292) {
   out_6333538850034877292[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3326143492560514364) {
   out_3326143492560514364[0] = 0;
   out_3326143492560514364[1] = 1;
   out_3326143492560514364[2] = 0;
   out_3326143492560514364[3] = 0;
   out_3326143492560514364[4] = 0;
   out_3326143492560514364[5] = 0;
   out_3326143492560514364[6] = 0;
   out_3326143492560514364[7] = 0;
   out_3326143492560514364[8] = 0;
}
void h_28(double *state, double *unused, double *out_8373668620879493) {
   out_8373668620879493[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8408542509630044938) {
   out_8408542509630044938[0] = 1;
   out_8408542509630044938[1] = 0;
   out_8408542509630044938[2] = 0;
   out_8408542509630044938[3] = 0;
   out_8408542509630044938[4] = 0;
   out_8408542509630044938[5] = 0;
   out_8408542509630044938[6] = 0;
   out_8408542509630044938[7] = 0;
   out_8408542509630044938[8] = 0;
}
void h_31(double *state, double *unused, double *out_7512102881700856962) {
   out_7512102881700856962[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3676389927854706050) {
   out_3676389927854706050[0] = 0;
   out_3676389927854706050[1] = 0;
   out_3676389927854706050[2] = 0;
   out_3676389927854706050[3] = 0;
   out_3676389927854706050[4] = 0;
   out_3676389927854706050[5] = 0;
   out_3676389927854706050[6] = 0;
   out_3676389927854706050[7] = 0;
   out_3676389927854706050[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4612560770263500345) {
  err_fun(nom_x, delta_x, out_4612560770263500345);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2207128474742942524) {
  inv_err_fun(nom_x, true_x, out_2207128474742942524);
}
void car_H_mod_fun(double *state, double *out_7188344453142731601) {
  H_mod_fun(state, out_7188344453142731601);
}
void car_f_fun(double *state, double dt, double *out_4767909582782701122) {
  f_fun(state,  dt, out_4767909582782701122);
}
void car_F_fun(double *state, double dt, double *out_6606748472577733038) {
  F_fun(state,  dt, out_6606748472577733038);
}
void car_h_25(double *state, double *unused, double *out_8562163348642711846) {
  h_25(state, unused, out_8562163348642711846);
}
void car_H_25(double *state, double *unused, double *out_691321493252701650) {
  H_25(state, unused, out_691321493252701650);
}
void car_h_24(double *state, double *unused, double *out_8959516930890090159) {
  h_24(state, unused, out_8959516930890090159);
}
void car_H_24(double *state, double *unused, double *out_8538675504126723712) {
  H_24(state, unused, out_8538675504126723712);
}
void car_h_30(double *state, double *unused, double *out_3316895759408677184) {
  h_30(state, unused, out_3316895759408677184);
}
void car_H_30(double *state, double *unused, double *out_3836374836874906548) {
  H_30(state, unused, out_3836374836874906548);
}
void car_h_26(double *state, double *unused, double *out_4260405612310339619) {
  h_26(state, unused, out_4260405612310339619);
}
void car_H_26(double *state, double *unused, double *out_3050181825621354574) {
  H_26(state, unused, out_3050181825621354574);
}
void car_h_27(double *state, double *unused, double *out_1127019914214011033) {
  h_27(state, unused, out_1127019914214011033);
}
void car_H_27(double *state, double *unused, double *out_6011138148675331459) {
  H_27(state, unused, out_6011138148675331459);
}
void car_h_29(double *state, double *unused, double *out_6333538850034877292) {
  h_29(state, unused, out_6333538850034877292);
}
void car_H_29(double *state, double *unused, double *out_3326143492560514364) {
  H_29(state, unused, out_3326143492560514364);
}
void car_h_28(double *state, double *unused, double *out_8373668620879493) {
  h_28(state, unused, out_8373668620879493);
}
void car_H_28(double *state, double *unused, double *out_8408542509630044938) {
  H_28(state, unused, out_8408542509630044938);
}
void car_h_31(double *state, double *unused, double *out_7512102881700856962) {
  h_31(state, unused, out_7512102881700856962);
}
void car_H_31(double *state, double *unused, double *out_3676389927854706050) {
  H_31(state, unused, out_3676389927854706050);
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
