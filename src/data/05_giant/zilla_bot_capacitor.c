s32 zilla_bot_capacitor_spiral_system[1] = {
#include "data_inc/D_L05_00203718.inc"
};

s32 zilla_bot_capacitor_electric_line_system[1] = {
#include "data_inc/D_L05_0020371C.inc"
};

ElectricLineCylinderParams zilla_bot_capacitor_electric_line_params[1] = {
#include "data_inc/D_L05_00203720.inc"
};

s32 zilla_bot_capacitor_streak_system[1] = {
#include "data_inc/D_L05_00203784.inc"
};

LWSHRAPNEL_Config zilla_bot_capacitor_shrapnel_config[1] = {
#include "data_inc/D_L05_00203788.inc"
};

/* Scale of a capacitor before it appears. */
f32 zilla_bot_capacitor_initial_scale[2] = {
#include "data_inc/D_L05_00237B20.inc"
};

char zilla_bot_capacitor_pvars_name[24] = {
#include "data_inc/D_L05_00238DC8.inc"
};

/* Number of hits that end each stage of a capacitor. */
s32 zilla_bot_capacitor_stage_hits[4] = {
#include "data_inc/D_L05_00239170.inc"
};

EnergySpiralParticleEmitter zilla_bot_capacitor_spiral_config[1] = {
#include "data_inc/D_L05_00239180.inc"
};

ElectricLineConfig zilla_bot_capacitor_electric_line_config[1] = {
#include "data_inc/D_L05_002391D0.inc"
};

/* Form of the capacitor in each stage. */
u32 zilla_bot_capacitor_stage_forms[4] = {
#include "data_inc/D_L05_002391F8.inc"
};

/* How far the capacitor leans for each amount of damage. */
f32 zilla_bot_capacitor_wobble_amounts[4] = {
#include "data_inc/D_L05_00239208.inc"
};

/* Step of the wobble angle for each amount of damage. */
f32 zilla_bot_capacitor_wobble_steps[4] = {
#include "data_inc/D_L05_00239218.inc"
};

MobyTypeInfo ZillaBotCapacitor_typeInfo[1] = {
#include "data_inc/ZillaBotCapacitor_typeInfo.inc"
};
