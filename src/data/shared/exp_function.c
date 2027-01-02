/* Largest and smallest argument of the exponential function. */
u64 exp_wrapper_limits[2] = {
#include "data_inc/D_L01_002D48C8.inc"
};

char exp_function_name[8] = {
#include "data_inc/D_L01_002D48D8.inc"
};

DoubleWords exp_wrapper_overflow_limit[1] = {
#include "data_inc/D_L01_002D48E0.inc"
};

/* Result of an overflow in one mode of the library. */
DoubleWords exp_wrapper_huge[1] = {
#include "data_inc/D_L01_002D48E8.inc"
};

DoubleWords exp_wrapper_underflow_limit[1] = {
#include "data_inc/D_L01_002D48F0.inc"
};

/* Rounding halves, huge and tiny factors, then the limits of the argument. */
DoubleWords exp_halves_and_limits[6] = {
#include "data_inc/D_L01_002D4950.inc"
};

/* High part of the logarithm of two, by sign. */
DoubleWords exp_log_high[2] = {
#include "data_inc/D_L01_002D4980.inc"
};

/* Low part of the logarithm of two by sign, its inverse, then the coefficients. */
DoubleWords exp_log_low_and_coefficients[8] = {
#include "data_inc/D_L01_002D4990.inc"
};

DoubleWords exp_overflow_result[1] = {
#include "data_inc/D_L01_002D49D0.inc"
};

DoubleWords exp_huge_factor[1] = {
#include "data_inc/D_L01_002D49D8.inc"
};

DoubleWords exp_tiny_factor[1] = {
#include "data_inc/D_L01_002D49E0.inc"
};

DoubleWords exp_overflow_limit[1] = {
#include "data_inc/D_L01_002D49E8.inc"
};

DoubleWords exp_underflow_limit[1] = {
#include "data_inc/D_L01_002D49F0.inc"
};

DoubleWords exp_inverse_log[1] = {
#include "data_inc/D_L01_002D49F8.inc"
};

DoubleWords exp_coefficient_5[1] = {
#include "data_inc/D_L01_002D4A00.inc"
};

DoubleWords exp_coefficient_4[1] = {
#include "data_inc/D_L01_002D4A08.inc"
};

DoubleWords exp_coefficient_3[1] = {
#include "data_inc/D_L01_002D4A10.inc"
};

DoubleWords exp_coefficient_2[1] = {
#include "data_inc/D_L01_002D4A18.inc"
};

DoubleWords exp_coefficient_1[1] = {
#include "data_inc/D_L01_002D4A20.inc"
};
