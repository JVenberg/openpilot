#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3966371646564414580);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6730482852019513177);
void pose_H_mod_fun(double *state, double *out_5686099618800750992);
void pose_f_fun(double *state, double dt, double *out_82798064477540568);
void pose_F_fun(double *state, double dt, double *out_4741621776122441571);
void pose_h_4(double *state, double *unused, double *out_3393757207289128751);
void pose_H_4(double *state, double *unused, double *out_3052096613282238146);
void pose_h_10(double *state, double *unused, double *out_6888656723595193703);
void pose_H_10(double *state, double *unused, double *out_645130077988724148);
void pose_h_13(double *state, double *unused, double *out_1360105343668021628);
void pose_H_13(double *state, double *unused, double *out_6264370438614570947);
void pose_h_14(double *state, double *unused, double *out_8323945454987974893);
void pose_H_14(double *state, double *unused, double *out_7015337469621722675);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}