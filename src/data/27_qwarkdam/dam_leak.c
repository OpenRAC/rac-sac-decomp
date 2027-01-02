/* For a small and for a large leak. */
s32 dam_leak_streak_systems[2] = {
#include "data_inc/D_L27_0020B8D8.inc"
};

/* For a small and for a large leak. */
s32 dam_leak_water_quad_systems[2] = {
#include "data_inc/D_L27_0020B8E0.inc"
};

/* For a small and for a large leak. */
s32 dam_leak_spark_systems[2] = {
#include "data_inc/D_L27_0020B8E8.inc"
};

/* For a small and for a large leak. */
s32 dam_leak_dust_systems[2] = {
#include "data_inc/D_L27_0020B8F0.inc"
};

/* For a small and for a large leak. */
s32 dam_leak_drop_systems[2] = {
#include "data_inc/D_L27_0020B8F8.inc"
};

/* For a small and for a large leak. */
s32 dam_leak_splash_systems[2] = {
#include "data_inc/D_L27_0020B900.inc"
};

/* For a small and for a large leak. */
s32 dam_leak_spray_systems[2] = {
#include "data_inc/D_L27_0020B908.inc"
};

s32 dam_leak_first_hit_system[1] = {
#include "data_inc/D_L27_0020B910.inc"
};

s32 dam_leak_second_hit_system[1] = {
#include "data_inc/D_L27_0020B914.inc"
};

MobyTypeAddress dam_leak_moby_type[1] = {0}; /* D_L27_0020B918 */

s32 dam_leak_saved_checkpoint[1] = {
#include "data_inc/D_L27_0020B91C.inc"
};

s32 dam_leak_count[1] = {0}; /* D_L27_0020B920 */

f32 dam_leak_total_health[1] = {0}; /* D_L27_0020B924 */

u8 dam_has_burst[4] = {0}; /* D_L27_0020B928 */

f32 dam_leak_inverse_health[1] = {0}; /* D_L27_0020B92C */

/* Where the water lands. */
DUST_Config dam_leak_end_dust[1] = {
#include "data_inc/D_L27_0020B930.inc"
};

/* Where the water leaves the wall. */
DUST_Config dam_leak_start_dust[1] = {
#include "data_inc/D_L27_0020B968.inc"
};

GENPAR_UVColorRotVelGravConfigSlot dam_leak_hit_spray[1] = {
#include "data_inc/D_L27_0020B9A0.inc"
};

GENPAR_DamSprayConfig dam_leak_spray_config[1] = {
#include "data_inc/D_L27_0020B9F8.inc"
};

char dam_leak_class_name[8] = {
#include "data_inc/D_L27_00240FE8.inc"
};

char dam_leak_pvars_name[16] = {
#include "data_inc/D_L27_00242550.inc"
};

FloatRange dam_leak_streak_speed[1] = {
#include "data_inc/D_L27_002428B0.inc"
};

FloatRange dam_leak_water_quad_speed[1] = {
#include "data_inc/D_L27_002428B8.inc"
};

WaterSpoutStreakConfig dam_leak_streak_config[1] = {
#include "data_inc/D_L27_002428C0.inc"
};

WaterSpoutQuadConfig dam_leak_water_quad_config[1] = {
#include "data_inc/D_L27_002428E8.inc"
};

/* Water drops once the dam has burst. */
WaterSpoutQuadConfig dam_leak_burst_water_quad_config[1] = {
#include "data_inc/D_L27_00242908.inc"
};

SPARK_Config dam_leak_spark_config[1] = {
#include "data_inc/D_L27_00242928.inc"
};

SpriteFlatEmitParams dam_leak_drop_params[1] = {
#include "data_inc/D_L27_00242950.inc"
};

SpriteFlatEmitParams dam_leak_splash_params[1] = {
#include "data_inc/D_L27_00242998.inc"
};

MobyTypeInfo DamLeak_typeInfo[1] = {
#include "data_inc/DamLeak_typeInfo.inc"
};
