MobyTypeInfo Arena4CameraBottom_typeInfo[1] = {
#include "data_inc/Arena4CameraBottom_typeInfo.inc"
};

/* Size of the light on the floor and its inverse. */
FlashlightParams arena4_camera_bottom_flashlight[1] = {
#include "data_inc/D_L21_0028D110.inc"
};

/* Vertices of the cone of light. */
u32 arena4_camera_bottom_cone_vertex_count[1] = {0}; /* D_L21_0028D12C */

/* Vertices of the cone of light. */
DataAddress arena4_camera_bottom_cone_mesh[1] = {0}; /* D_L21_0028D130 */

/* System of the screen flash of a snapshot. */
s32 arena4_camera_bottom_flash_system[1] = {
#include "data_inc/D_L21_0028D134.inc"
};

/* Screen flash of a snapshot. */
FLASH_EmitterConfig arena4_camera_bottom_flash[1] = {
#include "data_inc/D_L21_0028D138.inc"
};

/* Angle at which a snapshot is drawn, kept for the faint copy. */
f32 arena4_snapshot_angle[1] = {0}; /* D_L21_0028D180 */

u32 arena4_snapshot_color[1] = {
#include "data_inc/D_L21_0028D184.inc"
};

char arena4_camera_bottom_class_name[24] = {
#include "data_inc/D_L21_002C7780.inc"
};

char arena4_camera_bottom_pvars_name[24] = {
#include "data_inc/D_L21_002CC070.inc"
};

/* Place of the lens, where the flashlight starts. */
VectorSlot arena4_camera_bottom_lens_offset[1] = {
#include "data_inc/D_L21_002CC148.inc"
};

Vec2 arena4_camera_bottom_cone_texture_scale[1] = {
#include "data_inc/D_L21_002CC158.inc"
};
