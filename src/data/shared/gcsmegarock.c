GCSENEMY_KnockMotorConfig gcsmegarock_knock_motor[1] = {
#include "data_inc/D_L24_002245D8.inc"
};

s32 gcsmegarock_manipulator_bone[1] = {
#include "data_inc/D_L24_002247C4.inc"
};

VectorSlot gcsmegarock_counter_spin_axis[1] = {
#include "data_inc/D_L24_002594A0.inc"
};

LWANIM_StateInfo gcsmegarock_animation_states[1] = {
#include "data_inc/D_L24_0025BB90.inc"
};

VectorSlot gcsmegarock_model_offset[1] = {0}; /* D_L24_0025BBA0 */

/* Trail of each piece. */
s32 gcsmegarock_piece_trails[12] = {
#include "data_inc/D_L24_0025BBB0.inc"
};

Vec3 gcsmegarock_jet_offsets[8] = {
#include "data_inc/D_L24_0025BBE0.inc"
};

GCSFRAG_Config gcsmegarock_fragment_config[1] = {
#include "data_inc/D_L24_0025BC40.inc"
};

GCSENEMY_TurretForm gcsmegarock_turret_forms[4] = {
#include "data_inc/D_L24_0025BC68.inc"
};

GcsLauncherDoorSlot gcsmegarock_launcher_door[1] = {
#include "data_inc/D_L24_0025BF98.inc"
};

GCSSOUND_EmitterConfig gcsmegarock_explosion_sound[1] = {
#include "data_inc/D_L24_0025C010.inc"
};

ActorStateSet gcsmegarock_state_set[1] = {
#include "data_inc/D_L24_0025C040.inc"
};

ColliderCallbacks gcsmegarock_callbacks[1] = {
#include "data_inc/D_L24_0025C048.inc"
};

ACTOR_Type gcsmegarock_actor_type[1] = {
#include "data_inc/D_L24_0025C070.inc"
};

/* Appear, flee out of sight, flee to a point, idle, patrol. */
FiveActorStates gcsmegarock_states[1] = {
#include "data_inc/D_L24_0025D278.inc"
};
