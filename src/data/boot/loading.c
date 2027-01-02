/* Scaled to the color range before it is sent to the vector unit. */
Vec4 loading_first_color[1] = {
#include "data_inc/D_001AAB50.inc"
};

/* Scaled to the color range before it is sent to the vector unit. */
Vec4 loading_second_color[1] = {
#include "data_inc/D_001AAB60.inc"
};

/* Sent to the vector unit behind the two colors without a scale. */
Vec4 loading_direction[1] = {
#include "data_inc/D_001AAB70.inc"
};

/* Vector unit programs that the loading screen uploads by number. */
LoadingProgram loading_programs[9] = {
#include "data_inc/D_001AAB80.inc"
};

f32 loading_background_x[1] = {0}; /* D_001AAC10 */

f32 loading_background_y[1] = {0}; /* D_001AAC14 */

f32 loading_background_z[1] = {
#include "data_inc/D_001AAC18.inc"
};

/* Angle of the second rotation of the background, moved by the transition. */
f32 loading_background_turn[1] = {0}; /* D_001AAC1C */

/* Angle of the first rotation of the background. */
f32 loading_background_tilt[2] = {
#include "data_inc/D_001AAC20.inc"
};

/* Viewport, projection and clipping numbers sent to the vector unit. */
LoadingView loading_view[1] = {
#include "data_inc/D_001AAC28.inc"
};
