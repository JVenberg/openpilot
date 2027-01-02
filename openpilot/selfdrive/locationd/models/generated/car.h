#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_4612560770263500345);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2207128474742942524);
void car_H_mod_fun(double *state, double *out_7188344453142731601);
void car_f_fun(double *state, double dt, double *out_4767909582782701122);
void car_F_fun(double *state, double dt, double *out_6606748472577733038);
void car_h_25(double *state, double *unused, double *out_8562163348642711846);
void car_H_25(double *state, double *unused, double *out_691321493252701650);
void car_h_24(double *state, double *unused, double *out_8959516930890090159);
void car_H_24(double *state, double *unused, double *out_8538675504126723712);
void car_h_30(double *state, double *unused, double *out_3316895759408677184);
void car_H_30(double *state, double *unused, double *out_3836374836874906548);
void car_h_26(double *state, double *unused, double *out_4260405612310339619);
void car_H_26(double *state, double *unused, double *out_3050181825621354574);
void car_h_27(double *state, double *unused, double *out_1127019914214011033);
void car_H_27(double *state, double *unused, double *out_6011138148675331459);
void car_h_29(double *state, double *unused, double *out_6333538850034877292);
void car_H_29(double *state, double *unused, double *out_3326143492560514364);
void car_h_28(double *state, double *unused, double *out_8373668620879493);
void car_H_28(double *state, double *unused, double *out_8408542509630044938);
void car_h_31(double *state, double *unused, double *out_7512102881700856962);
void car_H_31(double *state, double *unused, double *out_3676389927854706050);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}