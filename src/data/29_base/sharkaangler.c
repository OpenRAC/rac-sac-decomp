FlashlightParams sharkaangler_flashlight[1] = {
#include "data_inc/D_L29_0027F3F8.inc"
};

/* Height added to the start of the ray and to the light. */
f32 sharkaangler_light_height[1] = {
#include "data_inc/D_L29_0027F414.inc"
};

/* Distance of the ray ahead of the fish. */
f32 sharkaangler_light_ray_distance[1] = {
#include "data_inc/D_L29_0027F418.inc"
};

/* End of the shift of the light along its direction. */
f32 sharkaangler_light_offset_far[1] = {
#include "data_inc/D_L29_0027F41C.inc"
};

/* Start of the shift of the light along its direction. */
f32 sharkaangler_light_offset_near[1] = {
#include "data_inc/D_L29_0027F420.inc"
};

/* Distance to the ground at which the light is fully shifted. */
f32 sharkaangler_ground_distance_far[1] = {
#include "data_inc/D_L29_0027F424.inc"
};

/* Distance to the ground at which the light begins to shift. */
f32 sharkaangler_ground_distance_near[1] = {
#include "data_inc/D_L29_0027F428.inc"
};

f32 sharkaangler_light_ray_length[1] = {
#include "data_inc/D_L29_0027F42C.inc"
};

/* Switch that records the distances to the ground and draws the ray. */
u8 sharkaangler_measure_ground[4] = {0}; /* D_L29_0027F430 */

/* Largest recorded distance to the ground. */
f32 sharkaangler_ground_distance_max[1] = {0}; /* D_L29_0027F434 */

/* Smallest recorded distance to the ground. */
f32 sharkaangler_ground_distance_min[1] = {
#include "data_inc/D_L29_0027F438.inc"
};

char sharkaangler_class_name[16] = {
#include "data_inc/D_L29_002BD560.inc"
};

char sharkaangler_pvars_name[24] = {
#include "data_inc/D_L29_002C0B90.inc"
};

/* Place of the light on the fish. */
VectorSlot sharkaangler_light_offset[1] = {
#include "data_inc/D_L29_002C1D68.inc"
};

AudioEventParams sharkaangler_attack_noise[1] = {
#include "data_inc/D_L29_002C1D78.inc"
};

/* Name hashes of the sounds. */
u32 sharkaangler_sounds[2] = {
#include "data_inc/D_L29_002C1D90.inc"
};

/* Name hashes of the sounds in the second bank. */
u32 sharkaangler_shared_sounds[2] = {
#include "data_inc/D_L29_002C1D98.inc"
};

MobyTypeInfo Sharkaangler_typeInfo[1] = {
#include "data_inc/Sharkaangler_typeInfo.inc"
};
