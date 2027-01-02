/* Particle system of the dust. */
s32 spout_dust_system[1] = {
#include "data_inc/D_L29_0027F704.inc"
};

/* First of the two cylinders of water. */
Cylinder_Config spout_first_water[1] = {
#include "data_inc/D_L29_0027F708.inc"
};

/* Second of the two cylinders of water. */
Cylinder_Config spout_second_water[1] = {
#include "data_inc/D_L29_0027F730.inc"
};

char spout_pvars_name[16] = {
#include "data_inc/D_L29_002C1F28.inc"
};

/* Name hashes of the sounds. */
u32 spout_sounds[2] = {
#include "data_inc/D_L29_002C1F38.inc"
};

DUST_Config spout_cone_dust_config[1] = {
#include "data_inc/D_L29_002C1F40.inc"
};

DUST_Config spout_sphere_dust_config[1] = {
#include "data_inc/D_L29_002C1F78.inc"
};

MobyTypeInfo Spout_typeInfo[1] = {
#include "data_inc/Spout_typeInfo.inc"
};

/* Material of the water. */
u32 g_spout_waterMat[1] = {
#include "data_inc/g_spout_waterMat.inc"
};
