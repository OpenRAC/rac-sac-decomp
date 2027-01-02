/* Distance between two joints of the flame. */
f32 flamethrower_pen_joint_distance[1] = {
#include "data_inc/D_L01_0026B704.inc"
};

f32 flamethrower_pen_flame_size[1] = {
#include "data_inc/D_L01_0026B708.inc"
};

/* Fraction of dripping fire that is still to emit. */
f32 flamethrower_pen_fire_count[2] = {0}; /* D_L01_0026B770 */

f32 flamethrower_pen_flame_radius[1] = {
#include "data_inc/D_L01_0026B7A8.inc"
};

DECAL_CSRampEmitter flamethrower_pen_scorch_emitter[1] = {
#include "data_inc/D_L01_0026B870.inc"
};

/* Widest angle of a fireball beside the nozzle. */
f32 flamethrower_pen_fireball_spread[1] = {
#include "data_inc/D_L01_0026B88C.inc"
};

char flamethrower_pen_class_name[16] = {
#include "data_inc/D_L01_002A7668.inc"
};

VectorSlot flamethrower_gun_offset[1] = {
#include "data_inc/D_L01_002ABB88.inc"
};

char flamethrower_flavor1_hint[24] = {
#include "data_inc/D_L01_002ABB98.inc"
};

char flamethrower_flavor2_hint[24] = {
#include "data_inc/D_L01_002ABBB0.inc"
};

char flamethrower_flavor3_hint[24] = {
#include "data_inc/D_L01_002ABBC8.inc"
};

HelpMessage flamethrower_hints[3] = {
#include "data_inc/D_L01_002ABBE0.inc"
};

DRIPPYFIRE_Config flamethrower_drops[1] = {
#include "data_inc/D_L01_002ABC10.inc"
};

DUST_Config flamethrower_flames[1] = {
#include "data_inc/D_L01_002ABC40.inc"
};

DUST_Config flamethrower_upgraded_flames[1] = {
#include "data_inc/D_L01_002ABC78.inc"
};

DUST_Config flamethrower_smoke[1] = {
#include "data_inc/D_L01_002ABCB0.inc"
};

DUST_Config flamethrower_pen_upgraded_smoke_dust[1] = {
#include "data_inc/D_L01_002ABCE8.inc"
};

DUST_Config flamethrower_pen_spark_dust[1] = {
#include "data_inc/D_L01_002ABD20.inc"
};

DUST_Config flamethrower_pen_upgraded_spark_dust[1] = {
#include "data_inc/D_L01_002ABD58.inc"
};

/* How a hit object burns, by level of the gadget. */
MobyFlameConfig flamethrower_pen_burns[8] = {
#include "data_inc/D_L01_002ABD90.inc"
};

MobyTypeInfo FlamethrowerPen_typeInfo[1] = {
#include "data_inc/FlamethrowerPen_typeInfo.inc"
};
