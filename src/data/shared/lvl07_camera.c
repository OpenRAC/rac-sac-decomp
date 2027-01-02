/* Memory of the state machine of a security camera. */
s32 security_camera_states_size[1] = {0}; /* D_L01_0026C4D8 */

s32 security_camera_ring_system[1] = {
#include "data_inc/D_L01_0026C4DC.inc"
};

s32 security_camera_ray_system[1] = {
#include "data_inc/D_L01_0026C4E0.inc"
};

s32 security_camera_bottom_shadow_texture[1] = {0}; /* D_L01_0026C4E4 */

s32 security_camera_top_shadow_texture[SIZE_security_camera_top_shadow_texture] = {0}; /* D_L01_0026C4E8 */

char lvl07_camera_class_name[16] = {
#include "data_inc/D_L01_002A8A30.inc"
};

char lvl07_camera_pvars_name[24] = {
#include "data_inc/D_L01_002ACC10.inc"
};

u32 lvl07_camera_sounds[4] = {
#include "data_inc/D_L01_002ACC28.inc"
};

/* Springs and speed of the alarmed camera. */
NavigateParams lvl07_camera_alert_navigation[1] = {
#include "data_inc/D_L01_002ACC38.inc"
};

NavigateParams lvl07_camera_patrol_navigation[1] = {
#include "data_inc/D_L01_002ACC68.inc"
};

AudioEventParams lvl07_camera_explosion_noise[1] = {
#include "data_inc/D_L01_002ACC98.inc"
};

GodRay_ParamsSlot lvl07_camera_engine_rays[1] = {
#include "data_inc/D_L01_002ACCB0.inc"
};

EngineRing_Config lvl07_camera_engine_rings[1] = {
#include "data_inc/D_L01_002ACCD0.inc"
};

VectorSlot lvl07_camera_glow_offset[1] = {
#include "data_inc/D_L01_002ACCF8.inc"
};

/* Start of the light ray of each engine. */
Vec3 lvl07_camera_engine_offsets[2] = {
#include "data_inc/D_L01_002ACD08.inc"
};

MobyTypeInfo Lvl07Camera_typeInfo[1] = {
#include "data_inc/Lvl07Camera_typeInfo.inc"
};

VirtualEntry _vt$16Lvl07Camera_Idle[17] = {
#include "data_inc/_vt$16Lvl07Camera_Idle.inc"
};

VirtualEntry _vt$18Lvl07Camera_Patrol[17] = {
#include "data_inc/_vt$18Lvl07Camera_Patrol.inc"
};

VirtualEntry _vt$22Lvl07Camera_ReturnHome[17] = {
#include "data_inc/_vt$22Lvl07Camera_ReturnHome.inc"
};

VirtualEntry _vt$22Lvl07Camera_Suspicious[17] = {
#include "data_inc/_vt$22Lvl07Camera_Suspicious.inc"
};

VirtualEntry _vt$25Lvl07Camera_CapturedClank[17] = {
#include "data_inc/_vt$25Lvl07Camera_CapturedClank.inc"
};
