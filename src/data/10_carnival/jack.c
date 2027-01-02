/* Largest memory that a state of the state machine needs. */
s32 jack_state_memory_size[1] = {0}; /* D_L10_0026E0B4 */

u8 jack_guard_segment_complete[4] = {0}; /* D_L10_0026E0B8 */

s32 jack_chase_hat_ribbon_system[1] = {
#include "data_inc/D_L10_0026E0BC.inc"
};

s32 jack_chase_hat_spark_system[1] = {
#include "data_inc/D_L10_0026E0C0.inc"
};

char jack_class_name[8] = {
#include "data_inc/D_L10_002AAA88.inc"
};

/* Jump table of a switch. */
u32 switch_jack_state_walk_path_update[8] = {
#include "data_inc/D_L10_002AAB00.inc"
};

char jack_chase_bomb_class_name[16] = {
#include "data_inc/D_L10_002AAB20.inc"
};

char jack_chase_hat_class_name[16] = {
#include "data_inc/D_L10_002AAB98.inc"
};

char jack_pvars_name[16] = {
#include "data_inc/D_L10_002AE8B8.inc"
};

/* Turn towards the point ahead on his path. */
SpringParamsSlot jack_path_turn_spring[1] = {
#include "data_inc/D_L10_002AE9D0.inc"
};

/* Bones of the two hands that throw the bombs. */
u32 jack_bomb_bones[2] = {
#include "data_inc/D_L10_002AE9E0.inc"
};

/* Name hashes of the sounds. */
u32 jack_chase_bomb_sounds[2] = {
#include "data_inc/D_L10_002AE9E8.inc"
};

RIBBON_LinearSettings jack_chase_hat_ribbon[1] = {
#include "data_inc/D_L10_002AE9F0.inc"
};

SPARK_Config jack_chase_hat_sparks[1] = {
#include "data_inc/D_L10_002AEA18.inc"
};

/* Name hashes of the sounds. */
u32 jack_chase_hat_sounds[4] = {
#include "data_inc/D_L10_002AEA40.inc"
};

MobyTypeInfo JackChaseBomb_typeInfo[1] = {
#include "data_inc/JackChaseBomb_typeInfo.inc"
};

MobyTypeInfo JackChaseHat_typeInfo[1] = {
#include "data_inc/JackChaseHat_typeInfo.inc"
};

MobyTypeInfoSlot Jack_typeInfo[1] = {
#include "data_inc/Jack_typeInfo.inc"
};

VirtualEntry _vt$18JackState_ThrowHat[16] = {
#include "data_inc/_vt$18JackState_ThrowHat.inc"
};

VirtualEntry _vt$18JackState_WalkPath[16] = {
#include "data_inc/_vt$18JackState_WalkPath.inc"
};
