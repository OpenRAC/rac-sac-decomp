/* Largest and smallest argument of the exponential function. */
f32 expf_wrapper_limits[2] = {
#include "data_inc/D_L01_002D4910.inc"
};

char expf_function_name[8] = {
#include "data_inc/D_L01_002D4918.inc"
};

/* Result of an overflow in one mode of the library. */
DoubleWords expf_wrapper_huge[1] = {
#include "data_inc/D_L01_002D4920.inc"
};

/* Rounding offsets for positive and negative inputs. */
f32 expf_rounding_offsets[2] = {
#include "data_inc/D_L01_002D4D10.inc"
};

/* Huge and tiny factors, then the limits of the argument. */
u32 expf_factors_and_limits[4] = {
#include "data_inc/D_L01_002D4D18.inc"
};

/* High part of the logarithm of two, by sign. */
f32 expf_log_high[2] = {
#include "data_inc/D_L01_002D4D28.inc"
};

/* Low part of the logarithm of two, by sign. */
f32 expf_log_low[2] = {
#include "data_inc/D_L01_002D4D30.inc"
};

f32 expf_inverse_log_and_coefficients[6] = {
#include "data_inc/D_L01_002D4D38.inc"
};

u32 expf_overflow_result[1] = {
#include "data_inc/D_L01_002D4D50.inc"
};
