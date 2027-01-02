/* Mesh that the collision tests walk. */
DataAddress active_collision_mesh[1] = {0}; /* D_L01_0027DEAC */

/* Mark at the start of a collision mesh. */
char collision_mesh_mark[8] = {
#include "data_inc/D_L01_002BA858.inc"
};

/* Kept as the bits of floats. */
u32 default_collision_mesh_corner_value[2] = {
#include "data_inc/D_L01_002BA860.inc"
};

VectorSlot capsule_up_axis[1] = {
#include "data_inc/D_L01_002BA868.inc"
};

/* How many axes each set of axes has. */
u8 axis_counts[8] = {
#include "data_inc/D_L01_002BA888.inc"
};

/* Start value of the search. */
f32 closest_floor_start_distance[1] = {
#include "data_inc/D_L01_002BA890.inc"
};

/* Start value of the search. */
f32 ray_triangle_start_distance[1] = {
#include "data_inc/D_L01_002BA894.inc"
};

/* Start value of the search. */
f32 closest_sphere_start_distance[1] = {
#include "data_inc/D_L01_002BA898.inc"
};

/* Start value of the search. */
f32 axis_ray_start_distance[1] = {
#include "data_inc/D_L01_002BA89C.inc"
};

/* Mark at the start of a standard collision file. */
char standard_collision_mark[8] = {
#include "data_inc/D_L01_002BA8A0.inc"
};

/* Start values of the search. */
f32 grid_ray_start_times[2] = {
#include "data_inc/D_L01_002BA8A8.inc"
};
