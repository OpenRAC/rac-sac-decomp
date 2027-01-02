MobyTypeInfo Arena4Camera_typeInfo[1] = {
#include "data_inc/Arena4Camera_typeInfo.inc"
};

s32 arena4_camera_extra_content_size[1] = {0}; /* D_L21_0028D100 */

/* Particle system of the rings of the engines. */
s32 arena4_camera_engine_ring_system[1] = {
#include "data_inc/D_L21_0028D104.inc"
};

s32 arena4_camera_ray_system[2] = {
#include "data_inc/D_L21_0028D108.inc"
};

char arena4_camera_class_name[16] = {
#include "data_inc/D_L21_002C7708.inc"
};

char arena4_camera_pvars_name[24] = {
#include "data_inc/D_L21_002CC058.inc"
};

/* Speeds and springs of the flying camera. */
NavigateParams arena4_camera_navigation[1] = {
#include "data_inc/D_L21_002CC0B8.inc"
};

/* The two light rays of the flying camera. */
GodRay_ParamsSlot arena4_camera_rays[1] = {
#include "data_inc/D_L21_002CC0E8.inc"
};

/* Rings of the two engines. */
EngineRing_Config arena4_camera_engine_rings[1] = {
#include "data_inc/D_L21_002CC108.inc"
};

/* Places of the two engines. */
Vec3 arena4_camera_engine_offsets[2] = {
#include "data_inc/D_L21_002CC130.inc"
};

VirtualEntry _vt$17Arena4Camera_Idle[16] = {
#include "data_inc/_vt$17Arena4Camera_Idle.inc"
};

VirtualEntry _vt$19Arena4Camera_Patrol[16] = {
#include "data_inc/_vt$19Arena4Camera_Patrol.inc"
};

VirtualEntry _vt$20Arena4Camera_Respawn[16] = {
#include "data_inc/_vt$20Arena4Camera_Respawn.inc"
};

VirtualEntry _vt$23Arena4Camera_ReturnHome[16] = {
#include "data_inc/_vt$23Arena4Camera_ReturnHome.inc"
};
