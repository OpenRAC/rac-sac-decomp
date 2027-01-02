/* Number of live time warps. */
s32 time_warp_count[1] = {0}; /* D_L03_002976E0 */

s32 time_warp_first_dust_system[1] = {
#include "data_inc/D_L03_002976E4.inc"
};

s32 time_warp_second_dust_system[1] = {
#include "data_inc/D_L03_002976E8.inc"
};

f32 time_warp_inner_radius[1] = {
#include "data_inc/D_L03_002976EC.inc"
};

f32 time_warp_outer_radius[1] = {
#include "data_inc/D_L03_002976F0.inc"
};

/* The color of a warped object flickers between this one and the next. */
u32 time_warp_first_color[1] = {
#include "data_inc/D_L03_002976F4.inc"
};

u32 time_warp_second_color[1] = {
#include "data_inc/D_L03_002976F8.inc"
};

DUST_Config time_warp_first_dust[1] = {
#include "data_inc/D_L03_002D8F18.inc"
};

DUST_Config time_warp_second_dust[1] = {
#include "data_inc/D_L03_002D8F50.inc"
};

VirtualEntry _vt$8TimeWarp[6] = {
#include "data_inc/_vt$8TimeWarp.inc"
};
