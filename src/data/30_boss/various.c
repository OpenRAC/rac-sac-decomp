/* Color and size of the first kind of stain over its life. */
DECAL_RampKey acid_splat_first_ramp[4] = {
#include "data_inc/D_L30_0025E838.inc"
};

/* Color and size of the second kind of stain over its life. */
DECAL_RampKey acid_splat_second_ramp[4] = {
#include "data_inc/D_L30_0025E8C8.inc"
};

/* Three settings for each of the two kinds of stains. */
DECAL_CSRampConfig acid_splat_decal_config[6] = {
#include "data_inc/D_L30_0025E958.inc"
};

DECAL_CircleVolume acid_splat_circle[1] = {
#include "data_inc/D_L30_0025EA18.inc"
};

char acid_bomb_vaporize_name[24] = {
#include "data_inc/D_L30_00297278.inc"
};

NavigateParams final_boss_navigation[1] = {
#include "data_inc/D_L30_0029A180.inc"
};

u32 acid_splat_spark_colors[2] = {
#include "data_inc/D_L30_0029A208.inc"
};

/* Arena of the final boss that is in use, if there is one. */
DataAddress g_baPActive[1] = {0}; /* g_baPActive */

s32 g_ww_full_ring_vert_count[1] = {
#include "data_inc/g_ww_full_ring_vert_count.inc"
};

s32 g_ww_quarter_ring_vert_count[1] = {
#include "data_inc/g_ww_quarter_ring_vert_count.inc"
};
