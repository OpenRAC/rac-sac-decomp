DoubleWords kernel_cos_coefficient_6[1] = {
#include "data_inc/D_L01_002D5168.inc"
};

DoubleWords kernel_cos_coefficient_5[1] = {
#include "data_inc/D_L01_002D5170.inc"
};

DoubleWords kernel_cos_coefficient_4[1] = {
#include "data_inc/D_L01_002D5178.inc"
};

DoubleWords kernel_cos_coefficient_3[1] = {
#include "data_inc/D_L01_002D5180.inc"
};

DoubleWords kernel_cos_coefficient_2[1] = {
#include "data_inc/D_L01_002D5188.inc"
};

DoubleWords kernel_cos_coefficient_1[1] = {
#include "data_inc/D_L01_002D5190.inc"
};

/* Double values: the parts of a quarter turn and the scale factors, then the first constants of the sine. */
u64 kernel_rem_pio2_constants[12] = {
#include "data_inc/D_L01_002D51A8.inc"
};

/* One, then the coefficients of the cosine. */
f32 kernel_cosf_constants[8] = {
#include "data_inc/D_L01_002D5278.inc"
};

/* How many terms each precision starts with. */
s32 kernel_rem_pio2f_term_counts[4] = {
#include "data_inc/D_L01_002D5298.inc"
};

/* The parts of a quarter turn and the scale factors, then the constants of the float sine and tangent. */
f32 kernel_rem_pio2f_constants[15] = {
#include "data_inc/D_L01_002D52A8.inc"
};

/* One half, then the coefficients of the sine. */
f32 kernel_sinf_constants[7] = {
#include "data_inc/D_L01_002D52E4.inc"
};

/* One and a quarter of pi in two parts. */
f32 kernel_tanf_constants[4] = {
#include "data_inc/D_L01_002D5300.inc"
};

/* Coefficients of the tangent polynomial. */
f32 kernel_tanf_coefficients[14] = {
#include "data_inc/D_L01_002D5310.inc"
};
