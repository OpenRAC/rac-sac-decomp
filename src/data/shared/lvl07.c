/* Particle system of the falling rubble. */
s32 lvl07_lock_rubble_system[1] = {
#include "data_inc/D_L20_00206D04.inc"
};

s32 lvl07_lock_particle_system[2] = {
#include "data_inc/D_L20_00206D08.inc"
};

/* Dust of the moving lock. */
GENPAR_UVColorRotVelGravConfig lvl07_lock_dust[1] = {
#include "data_inc/D_L20_00206D10.inc"
};

char lvl07_lock_class_name[16] = {
#include "data_inc/D_L20_0023CFD8.inc"
};

char lvl07_platform_class_name[16] = {
#include "data_inc/D_L20_0023D050.inc"
};

char lvl07_platform_pvars_name[24] = {
#include "data_inc/D_L20_0023E190.inc"
};

char lvl07_lock_pvars_name[16] = {
#include "data_inc/D_L20_0023E490.inc"
};

/* Rubble that falls from the moving lock. */
DEBRIS_ConfigSlot lvl07_lock_rubble[1] = {
#include "data_inc/D_L20_0023E530.inc"
};

MobyTypeInfo Lvl07Lock_typeInfo[1] = {
#include "data_inc/Lvl07Lock_typeInfo.inc"
};

MobyTypeInfo Lvl07Platform_typeInfo[1] = {
#include "data_inc/Lvl07Platform_typeInfo.inc"
};

VirtualEntry _vt$18Lvl07CameraContent[7] = {
#include "data_inc/_vt$18Lvl07CameraContent.inc"
};
