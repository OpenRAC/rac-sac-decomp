f32 load_icon_tilt[1] = {0}; /* D_001AAD78 */

/* Moved on by one step on every frame. */
f32 load_icon_angle[1] = {0}; /* D_001AAD7C */

f32 load_icon_x[1] = {
#include "data_inc/D_001AAD84.inc"
};

f32 load_icon_y[1] = {
#include "data_inc/D_001AAD88.inc"
};

f32 load_icon_z[1] = {
#include "data_inc/D_001AAD8C.inc"
};

Vec4 load_icon_corners[4] = {
#include "data_inc/D_001AAD90.inc"
};

Vec4 load_icon_texture_corners[4] = {
#include "data_inc/D_001AADD0.inc"
};

/* Color register value of the load icon. */
u64 load_icon_color[1] = {
#include "data_inc/D_001AAE10.inc"
};

/* Corner numbers of the strip that draws the load icon. */
u8 load_icon_corner_order[4] = {
#include "data_inc/D_001AAE18.inc"
};
