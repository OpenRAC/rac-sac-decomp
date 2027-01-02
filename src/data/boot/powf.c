/* Function name in the record of a mathematics error. */
char powf_error_name[8] = {
#include "data_inc/D_00203950.inc"
};

/* Not a number, for a negative base. */
DoubleWords powf_domain_result[1] = {
#include "data_inc/D_00203958.inc"
};

/* Double returned for an overflow under the first library version. */
u64 powf_overflow_value[1] = {
#include "data_inc/D_00203960.inc"
};

/* Double returned for a negative overflow under the first library version. */
u64 powf_negative_overflow_value[1] = {
#include "data_inc/D_00203968.inc"
};

/* Point of each interval around which the logarithm is expanded. */
f32 powf_interval_bases[2] = {
#include "data_inc/D_00203CE0.inc"
};

/* High part of the logarithm of each interval point. */
f32 powf_interval_logs_high[2] = {
#include "data_inc/D_00203CE8.inc"
};

/* Low parts of the interval logarithms, then the constants of the power function. */
PowfConstants powf_constants[1] = {
#include "data_inc/D_00203CF0.inc"
};

/* Infinity returned when the result is too large. */
u32 powf_overflow_result[1] = {
#include "data_inc/D_00203D64.inc"
};
