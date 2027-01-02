MobyTypeInfo CameraFadeObject_typeInfo[1] = {
#include "data_inc/CameraFadeObject_typeInfo.inc"
};

MobyTypeInfo CameraHint_typeInfo[1] = {
#include "data_inc/CameraHint_typeInfo.inc"
};

/* Set for each frame before the projection is made. */
f32 camera_near_depth[1] = {
#include "data_inc/D_L01_0024D1A8.inc"
};

/* Set for each frame before the projection is made. */
f32 camera_far_depth[1] = {
#include "data_inc/D_L01_0024D1AC.inc"
};

/* Number of angles that the camera tries before it gives up. */
s32 camera_collision_tries[1] = {
#include "data_inc/D_L01_0024D1E8.inc"
};

/* Angle between two tries on the same side. */
f32 camera_collision_angle_step[1] = {
#include "data_inc/D_L01_0024D1EC.inc"
};

char camera_hint_class_name[16] = {
#include "data_inc/D_L01_002A6A78.inc"
};

char camera_hint_pvars_name[16] = {
#include "data_inc/D_L01_002AABC8.inc"
};

char camera_fade_object_class_name[24] = {
#include "data_inc/D_L11_002BFD20.inc"
};

char camera_fade_object_pvars_name[24] = {
#include "data_inc/D_L11_002C40E8.inc"
};
