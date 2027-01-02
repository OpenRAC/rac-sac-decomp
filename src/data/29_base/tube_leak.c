/* Particle systems of the streaks, for the small and for the large leak. */
s32 tube_leak_streak_system[2] = {
#include "data_inc/D_L29_0027F868.inc"
};

/* Particle systems of the water drops, for the small and for the large leak. */
s32 tube_leak_water_quad_system[2] = {
#include "data_inc/D_L29_0027F870.inc"
};

/* Particle systems of the sparks, for the small and for the large leak. */
s32 tube_leak_spark_system[2] = {
#include "data_inc/D_L29_0027F878.inc"
};

/* Particle systems of the spray, for the small and for the large leak. */
s32 tube_leak_dust_system[2] = {
#include "data_inc/D_L29_0027F880.inc"
};

/* Particle systems of the flat sprites, for the small and for the large leak. */
s32 tube_leak_sprite_system[2] = {
#include "data_inc/D_L29_0027F888.inc"
};

/* First particle system of the splash when the tube cracks. */
s32 tube_leak_splash_system[1] = {
#include "data_inc/D_L29_0027F890.inc"
};

/* Second particle system of the splash when the tube cracks. */
s32 tube_leak_second_splash_system[1] = {
#include "data_inc/D_L29_0027F894.inc"
};

/* Set while a tube bursts. */
u8 tube_leak_bursting[4] = {0}; /* D_L29_0027F898 */

/* Material of the front of the rising water. */
u32 tube_leak_water_fill_material[1] = {0}; /* D_L29_0027F89C */

/* Material of the surface of the rising water. */
u32 tube_leak_water_top_material[2] = {0}; /* D_L29_0027F8A0 */

/* Spray at the end of the jet. */
DUST_Config tube_leak_end_dust_config[1] = {
#include "data_inc/D_L29_0027F8A8.inc"
};

/* Spray at the start of the jet. */
DUST_Config tube_leak_start_dust_config[1] = {
#include "data_inc/D_L29_0027F8E0.inc"
};

GENPAR_UVColorRotVelGravConfig tube_leak_splash_config[1] = {
#include "data_inc/D_L29_0027F918.inc"
};

char tube_leak_class_name[16] = {
#include "data_inc/D_L29_002BE1B0.inc"
};

char tube_leak_run_hint[24] = {
#include "data_inc/D_L29_002BE228.inc"
};

char tube_leak_pvars_name[16] = {
#include "data_inc/D_L29_002C05D8.inc"
};

FloatRange tube_leak_streak_speed[1] = {
#include "data_inc/D_L29_002C2868.inc"
};

FloatRange tube_leak_water_quad_speed[1] = {
#include "data_inc/D_L29_002C2870.inc"
};

WaterSpoutStreakConfig tube_leak_streak_config[1] = {
#include "data_inc/D_L29_002C2878.inc"
};

WaterSpoutQuadConfig tube_leak_water_quad_config[1] = {
#include "data_inc/D_L29_002C28A0.inc"
};

WaterSpoutQuadConfig tube_leak_burst_water_quad_config[1] = {
#include "data_inc/D_L29_002C28C0.inc"
};

SPARK_Config tube_leak_spark_config[1] = {
#include "data_inc/D_L29_002C28E0.inc"
};

SpriteFlatEmitParams tube_leak_sprite_params[1] = {
#include "data_inc/D_L29_002C2908.inc"
};

/* Name hashes of the sounds. */
u32 tube_leak_sounds[4] = {
#include "data_inc/D_L29_002C2950.inc"
};

MobyTypeInfo TubeLeak_typeInfo[1] = {
#include "data_inc/TubeLeak_typeInfo.inc"
};
