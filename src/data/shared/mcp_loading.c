PacketColor loading_logo_color[1] = {
#include "data_inc/D_L01_0024D458.inc"
};

s32 loading_logo_x[1] = {0}; /* D_L01_0024D460 */

s32 loading_logo_y[1] = {
#include "data_inc/D_L01_0024D464.inc"
};

/* Changes its sign at an edge of the screen. */
s32 loading_logo_speed_x[1] = {
#include "data_inc/D_L01_0024D468.inc"
};

/* Changes its sign at an edge of the screen. */
s32 loading_logo_speed_y[1] = {
#include "data_inc/D_L01_0024D46C.inc"
};

s32 loading_square_x[1] = {0}; /* D_L01_0024D470 */

s32 loading_square_y[1] = {
#include "data_inc/D_L01_0024D474.inc"
};

/* Changes its sign at an edge of the screen. */
s32 loading_square_speed_x[1] = {
#include "data_inc/D_L01_0024D478.inc"
};

/* Changes its sign at an edge of the screen. */
s32 loading_square_speed_y[1] = {0}; /* D_L01_0024D47C */

/* Inverted each time the square meets an edge. */
PacketColor loading_square_color[1] = {
#include "data_inc/D_L01_0024D480.inc"
};

/* The red part grows with each call. */
PacketColor loading_clear_color[1] = {
#include "data_inc/D_L01_0024D488.inc"
};

f32 loading_cube_angle_x[1] = {0}; /* D_L01_0024D490 */

f32 loading_cube_angle_z[1] = {0}; /* D_L01_0024D494 */

/* Changes its sign at the ends of the way. */
f32 loading_cube_slide_speed[1] = {
#include "data_inc/D_L01_0024D498.inc"
};

f32 loading_cube_x[1] = {0}; /* D_L01_0024D49C */

Vec4 loading_cube_corners[8] = {
#include "data_inc/D_L01_0024D4A0.inc"
};

PacketColor loading_cube_corner_colors[8] = {
#include "data_inc/D_L01_0024D520.inc"
};

/* Four corner numbers for each face. */
u8 loading_cube_faces[24] = {
#include "data_inc/D_L01_0024D560.inc"
};

/* Set while the loading screen is drawn from the interrupt. */
u8 _10McpLoading$s_InInterupt[7] = {0}; /* _10McpLoading$s_InInterupt */
