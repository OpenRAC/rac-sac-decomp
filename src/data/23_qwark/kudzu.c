s32 kudzu_arm_smoke_system[2] = {
#include "data_inc/D_L23_0020C528.inc"
};

/* Smoke from the tip of the arm. */
GENPAR_CrateSmokeOuterConfig kudzu_arm_smoke[1] = {
#include "data_inc/D_L23_0020C530.inc"
};

/* The scene that runs, or null. */
MobyAddress kudzu_scene_active_moby[1] = {0}; /* D_L23_0020C584 */

f32 kudzu_tentacle_scale[1] = {
#include "data_inc/D_L23_0020C588.inc"
};

/* How far some tentacles are moved sideways. */
f32 kudzu_tentacle_side_shift[1] = {
#include "data_inc/D_L23_0020C58C.inc"
};

/* How far some tentacles are moved forward. */
f32 kudzu_tentacle_forward_shift[1] = {
#include "data_inc/D_L23_0020C590.inc"
};

/* The tentacle scene, or null. */
MobyAddress kudzu_tentacle_scene_moby[1] = {0}; /* D_L23_0020C594 */

char kudzu_arm_class_name[16] = {
#include "data_inc/D_L23_00242188.inc"
};

char kudzu_jump_pad_class_name[16] = {
#include "data_inc/D_L23_00242570.inc"
};

char kudzu_scene_class_name[16] = {
#include "data_inc/D_L23_002425E8.inc"
};

char kudzu_tentacle_class_name[16] = {
#include "data_inc/D_L23_00242660.inc"
};

char kudzu_tentacle_scene_class_name[24] = {
#include "data_inc/D_L23_002426D8.inc"
};

char kudzu_arm_pvars_name[16] = {
#include "data_inc/D_L23_002439D0.inc"
};

char kudzu_jump_pad_pvars_name[24] = {
#include "data_inc/D_L23_00243AC8.inc"
};

char kudzu_scene_pvars_name[16] = {
#include "data_inc/D_L23_00243AE0.inc"
};

char kudzu_tentacle_pvars_name[24] = {
#include "data_inc/D_L23_00243AF0.inc"
};

char kudzu_tentacle_scene_pvars_name[24] = {
#include "data_inc/D_L23_00243B08.inc"
};

FloatRange kudzu_tentacle_animation_speeds[1] = {
#include "data_inc/D_L23_00243B20.inc"
};

VectorSlot kudzu_tentacle_scene_camera_offset[1] = {
#include "data_inc/D_L23_00243B28.inc"
};

MobyTypeInfo KudzuArm_typeInfo[1] = {
#include "data_inc/KudzuArm_typeInfo.inc"
};

MobyTypeInfo KudzuJumpPad_typeInfo[1] = {
#include "data_inc/KudzuJumpPad_typeInfo.inc"
};

MobyTypeInfo KudzuScene_typeInfo[1] = {
#include "data_inc/KudzuScene_typeInfo.inc"
};

MobyTypeInfo KudzuTentacleScene_typeInfo[1] = {
#include "data_inc/KudzuTentacleScene_typeInfo.inc"
};

MobyTypeInfo KudzuTentacle_typeInfo[1] = {
#include "data_inc/KudzuTentacle_typeInfo.inc"
};
