/* Number of tiles that play their hum. */
s32 electric_tile_hum_count[1] = {0}; /* D_L07_0025B1B4 */

s32 electric_tile_line_system[2] = {
#include "data_inc/D_L07_0025B1B8.inc"
};

ElectricLineConfig electric_tile_line_config[1] = {
#include "data_inc/D_L07_0025B1C0.inc"
};

/* Largest offset of a point of an arc. */
f32 electric_tile_jitter[1] = {
#include "data_inc/D_L07_0025B1E8.inc"
};

/* Frames between two arcs of a tile. */
u32 electric_tile_arc_interval[1] = {
#include "data_inc/D_L07_0025B1EC.inc"
};

/* Largest number of frames before a tile moves its arc. */
s32 electric_tile_reset_limit[1] = {
#include "data_inc/D_L07_0025B1F0.inc"
};

s32 electric_tile_dust_system[1] = {
#include "data_inc/D_L07_0025B1F4.inc"
};

char electric_tile_class_name[16] = {
#include "data_inc/D_L07_00295B58.inc"
};

DUST_Config electric_tile_cone_dust_config[1] = {
#include "data_inc/D_L07_00299248.inc"
};

DUST_Config electric_tile_sphere_dust_config[1] = {
#include "data_inc/D_L07_00299280.inc"
};

MobyTypeInfo ElectricTile_typeInfo[1] = {
#include "data_inc/ElectricTile_typeInfo.inc"
};
