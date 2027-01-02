/* One of the two fires around an exploded tank. */
GENPAR_FireConfig explosive_tank_first_fire[1] = {
#include "data_inc/D_L22_0027C320.inc"
};

/* One of the two fires around an exploded tank. */
GENPAR_FireConfig explosive_tank_second_fire[1] = {
#include "data_inc/D_L22_0027C360.inc"
};

/* Smoke mushroom of the explosion. */
GENPAR_CrateSmokeOuterConfig explosive_tank_mushroom[1] = {
#include "data_inc/D_L22_0027C3A0.inc"
};

char explosive_tank_class_name[16] = {
#include "data_inc/D_L22_002B5F38.inc"
};

/* Growth of the blast in each frame. */
VectorSlot explosive_tank_growth[1] = {
#include "data_inc/D_L22_002B5FB0.inc"
};

/* Size of the blast when the tank bursts. */
VectorSlot explosive_tank_first_scale[1] = {
#include "data_inc/D_L22_002B5FC0.inc"
};

char explosive_tank_pvars_name[24] = {
#include "data_inc/D_L22_002BA6C8.inc"
};

VectorSlot explosive_tank_first_fire_velocity[1] = {
#include "data_inc/D_L22_002BA6E0.inc"
};

VectorSlot explosive_tank_second_fire_velocity[1] = {
#include "data_inc/D_L22_002BA6F0.inc"
};

VectorSlot explosive_tank_mushroom_velocity[1] = {
#include "data_inc/D_L22_002BA700.inc"
};

/* Flames on what the explosion hits. */
MobyFlameConfigSlot explosive_tank_flame[1] = {
#include "data_inc/D_L22_002BA710.inc"
};

MobyTypeInfo ExplosiveTank_typeInfo[1] = {
#include "data_inc/ExplosiveTank_typeInfo.inc"
};
