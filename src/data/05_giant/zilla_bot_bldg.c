/* Number of buildings that still stand. */
s32 zilla_bot_building_count[1] = {0}; /* D_L05_00203630 */

/* Ribbon system of the shock wave. */
s32 zilla_bot_building_wave_system[1] = {
#include "data_inc/D_L05_00203634.inc"
};

s32 zilla_bot_building_dust_wave_system[2] = {
#include "data_inc/D_L05_00203638.inc"
};

/* Shock wave of a building that hits the ground. */
FlatShockWave_Params zilla_bot_building_wave_params[1] = {
#include "data_inc/D_L05_00203640.inc"
};

LWSHRAPNEL_Config zilla_bot_building_shrapnel_config[1] = {
#include "data_inc/D_L05_00203698.inc"
};

char zilla_bot_bldg_pvars_name[24] = {
#include "data_inc/D_L05_00238E20.inc"
};

VectorSlot zilla_bot_building_gravity[1] = {
#include "data_inc/D_L05_00239128.inc"
};

DUST_Config zilla_bot_building_dust_config[1] = {
#include "data_inc/D_L05_00239138.inc"
};

MobyTypeInfo ZillaBotBldg_typeInfo[1] = {
#include "data_inc/ZillaBotBldg_typeInfo.inc"
};
