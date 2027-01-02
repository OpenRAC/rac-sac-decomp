/* Address of the sphere of the eye. */
DataAddress opera_eye_ball_vertices[1] = {0}; /* D_L18_00214238 */

/* Address of the sphere of the lids. */
DataAddress opera_eye_lid_vertices[1] = {0}; /* D_L18_0021423C */

s32 opera_eye_ball_vertex_count[1] = {
#include "data_inc/D_L18_00214240.inc"
};

s32 opera_eye_lid_vertex_count[1] = {
#include "data_inc/D_L18_00214244.inc"
};

char opera_eye_class_name[16] = {
#include "data_inc/D_L18_0024ACC8.inc"
};

Vec2 opera_eye_texture_scale[1] = {
#include "data_inc/D_L18_0024AD40.inc"
};

char opera_eye_pvars_name[16] = {
#include "data_inc/D_L18_0024CC98.inc"
};

/* Least and greatest time between two openings of an eye. */
f32 opera_eye_delay_range[2] = {
#include "data_inc/D_L18_0024CCA8.inc"
};

MobyTypeInfo OperaEye_typeInfo[1] = {
#include "data_inc/OperaEye_typeInfo.inc"
};
