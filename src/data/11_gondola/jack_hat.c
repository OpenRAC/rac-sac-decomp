s32 jack_hat_ribbon_system[1] = {
#include "data_inc/D_L11_00284E40.inc"
};

s32 jack_hat_spark_system[1] = {
#include "data_inc/D_L11_00284E44.inc"
};

f32 jack_hat_damage[1] = {
#include "data_inc/D_L11_00284E48.inc"
};

char jack_hat_class_name[8] = {
#include "data_inc/D_L11_002C1918.inc"
};

/* Progress along the path in a frame, by the number of the bounce. */
f32 jack_hat_path_rates[4] = {
#include "data_inc/D_L11_002C5A70.inc"
};

/* Length of the start tangent of the path, by the number of the bounce. */
f32 jack_hat_start_reaches[4] = {
#include "data_inc/D_L11_002C5A80.inc"
};

/* Length of the end tangent of the path, by the number of the bounce. */
f32 jack_hat_end_reaches[4] = {
#include "data_inc/D_L11_002C5A90.inc"
};

f32 D_L11_002C5AA0[1] = {
#include "data_inc/D_L11_002C5AA0.inc"
};

f32 jack_hat_spark_floor[1] = {0}; /* D_L11_002C5AA4 */

f32 D_L11_002C5AA8[2] = {
#include "data_inc/D_L11_002C5AA8.inc"
};

/* Name hashes of the sounds. */
u32 jack_hat_sounds[4] = {
#include "data_inc/D_L11_002C5AB0.inc"
};

SPARK_Config jack_hat_sparks[1] = {
#include "data_inc/D_L11_002C5AC0.inc"
};

RIBBON_LinearSettings jack_hat_ribbon[1] = {
#include "data_inc/D_L11_002C5AE8.inc"
};

MobyTypeInfo JackHat_typeInfo[1] = {
#include "data_inc/JackHat_typeInfo.inc"
};
