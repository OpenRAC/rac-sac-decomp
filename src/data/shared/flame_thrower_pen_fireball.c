/* Particle system of the flame and smoke of a fireball. */
s32 pen_fireball_flame_system[1] = {
#include "data_inc/D_L01_0026B890.inc"
};

/* Particle system of the core of a fireball. */
s32 pen_fireball_core_system[1] = {
#include "data_inc/D_L01_0026B894.inc"
};

DUST_ConeEmitter pen_fireball_emitter[1] = {0}; /* D_L01_0026B898 */

char flame_thrower_pen_fireball_class_name[24] = {
#include "data_inc/D_L01_002A76E0.inc"
};

DUST_Config pen_fireball_flame_dust[1] = {
#include "data_inc/D_L01_002ABE30.inc"
};

DUST_Config pen_fireball_smoke_dust[1] = {
#include "data_inc/D_L01_002ABE68.inc"
};

/* How an object burns that the fireball hit. */
MobyFlameConfigSlot pen_fireball_burn[1] = {
#include "data_inc/D_L01_002ABEA0.inc"
};

MobyTypeInfo FlameThrowerPenFireball_typeInfo[1] = {
#include "data_inc/FlameThrowerPenFireball_typeInfo.inc"
};
