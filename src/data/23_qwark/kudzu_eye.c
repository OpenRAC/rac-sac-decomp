/* The eye of the boss, or null. */
MobyAddress kudzu_eye_moby[1] = {0}; /* D_L23_0020C574 */

f32 kudzu_eye_scale[1] = {
#include "data_inc/D_L23_0020C578.inc"
};

char kudzu_eye_class_name[16] = {
#include "data_inc/D_L23_002422E8.inc"
};

char kudzu_eye_pvars_name[16] = {
#include "data_inc/D_L23_002439F0.inc"
};

/* Share of the health at which each stage ends. */
f32 kudzu_eye_stage_health[4] = {
#include "data_inc/D_L23_00243A28.inc"
};

/* Place of the camera of the death scene. */
VectorSlot kudzu_eye_death_camera_offset[1] = {
#include "data_inc/D_L23_00243A38.inc"
};

/* Range of the speed of a turn of the eye. */
FloatRange kudzu_eye_turn_speeds[1] = {
#include "data_inc/D_L23_00243A48.inc"
};

/* Range of the sideways turn to a random direction. */
FloatRange kudzu_eye_yaw_range[1] = {
#include "data_inc/D_L23_00243A50.inc"
};

/* Range of the upward turn to a random direction. */
FloatRange kudzu_eye_pitch_range[1] = {
#include "data_inc/D_L23_00243A58.inc"
};

/* Seconds of each attack in the last stage. */
f32 kudzu_eye_attack_times[4] = {
#include "data_inc/D_L23_00243A60.inc"
};

u32 kudzu_eye_sounds[4] = {
#include "data_inc/D_L23_00243A70.inc"
};

MobyTypeInfo KudzuEye_typeInfo[1] = {
#include "data_inc/KudzuEye_typeInfo.inc"
};
