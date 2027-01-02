FlashlightParams floating_mine2_flashlight[1] = {
#include "data_inc/D_L29_0027E3B0.inc"
};

/* Height added to the start of the ray and to the light. */
f32 floating_mine2_light_height[1] = {
#include "data_inc/D_L29_0027E3CC.inc"
};

/* Distance of the ray ahead of the mine. */
f32 floating_mine2_light_ray_distance[1] = {
#include "data_inc/D_L29_0027E3D0.inc"
};

/* End of the shift of the light along its direction. */
f32 floating_mine2_light_offset_far[1] = {
#include "data_inc/D_L29_0027E3D4.inc"
};

/* Start of the shift of the light along its direction. */
f32 floating_mine2_light_offset_near[1] = {
#include "data_inc/D_L29_0027E3D8.inc"
};

/* Distance to the ground at which the light is fully shifted. */
f32 floating_mine2_ground_distance_far[1] = {
#include "data_inc/D_L29_0027E3DC.inc"
};

/* Distance to the ground at which the light begins to shift. */
f32 floating_mine2_ground_distance_near[1] = {
#include "data_inc/D_L29_0027E3E0.inc"
};

f32 floating_mine2_light_ray_length[1] = {
#include "data_inc/D_L29_0027E3E4.inc"
};

/* Switch that records the distances to the ground and draws the ray. */
u8 floating_mine2_measure_ground[4] = {0}; /* D_L29_0027E3E8 */

/* Largest recorded distance to the ground. */
f32 floating_mine2_ground_distance_max[1] = {0}; /* D_L29_0027E3EC */

/* Smallest recorded distance to the ground. */
f32 floating_mine2_ground_distance_min[1] = {
#include "data_inc/D_L29_0027E3F0.inc"
};

char floating_mine2_class_name[16] = {
#include "data_inc/D_L29_002BBBB0.inc"
};

char spotted_by_light_hint[24] = {
#include "data_inc/D_L29_002BBC28.inc"
};

Vec3 flashlight_ray_direction[1] = {
#include "data_inc/D_L29_002BBC40.inc"
};

char floating_mine2_pvars_name[24] = {
#include "data_inc/D_L29_002C05C0.inc"
};

/* Place of the light on the mine. */
VectorSlot floating_mine2_light_offset[1] = {
#include "data_inc/D_L29_002C05E8.inc"
};

/* Name hashes of the sounds. */
u32 floating_mine2_sounds[2] = {
#include "data_inc/D_L29_002C05F8.inc"
};

MobyTypeInfo FloatingMine2_typeInfo[1] = {
#include "data_inc/FloatingMine2_typeInfo.inc"
};
