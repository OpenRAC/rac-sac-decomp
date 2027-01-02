FlashlightParams security_camera_flashlight[1] = {
#include "data_inc/D_L01_0026C4F0.inc"
};

u32 security_camera_cone_vertex_count[1] = {0}; /* D_L01_0026C50C */

/* Mesh of the light cone below the camera. */
DataAddress security_camera_cone_vertices[2] = {0}; /* D_L01_0026C510 */

DECAL_RampKey camera_ink_decal_keys[4] = {
#include "data_inc/D_L01_0026C518.inc"
};

DECAL_CSRampConfig security_camera_decal[1] = {
#include "data_inc/D_L01_0026C5A8.inc"
};

/* Stain under a camera that was blinded with ink. */
DECAL_CSRampConfig lvl07_camera_ink_drip_decal[1] = {
#include "data_inc/D_L01_0026C5C8.inc"
};

/* Height of the cone of light above the floor spot. */
f32 security_camera_cone_lift[1] = {
#include "data_inc/D_L01_0026C5E8.inc"
};

f32 security_camera_cone_strength[1] = {
#include "data_inc/D_L01_0026C5EC.inc"
};

f32 security_camera_cone_radius[1] = {
#include "data_inc/D_L01_0026C5F0.inc"
};

char lvl07_camera_bottom_class_name[24] = {
#include "data_inc/D_L01_002A8AA8.inc"
};

char lvl07_camera_bottom_pvars_name[24] = {
#include "data_inc/D_L01_002ABF80.inc"
};

VectorSlot lvl07_camera_bottom_flashlight_offset[1] = {
#include "data_inc/D_L01_002ACD20.inc"
};

/* Texture scale of the light cone. */
Vec2 lvl07_camera_bottom_light_cone_scale[1] = {
#include "data_inc/D_L01_002ACD30.inc"
};

Alert_Config lvl07_camera_bottom_alert[1] = {
#include "data_inc/D_L01_002ACD38.inc"
};

/* Ink that drips from a blinded camera. */
InkDripConfig lvl07_camera_bottom_ink_drip[1] = {
#include "data_inc/D_L01_002ACD68.inc"
};

MobyTypeInfo Lvl07CameraBottom_typeInfo[1] = {
#include "data_inc/Lvl07CameraBottom_typeInfo.inc"
};
