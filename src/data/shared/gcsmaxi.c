/* Turned at random for each bolt. */
VectorSlot mine_bolt_start_direction[1] = {
#include "data_inc/D_L03_002D1D08.inc"
};

GCSENEMY_KnockMotorConfig gcsmaxi_knock_motor[1] = {
#include "data_inc/D_L24_00224488.inc"
};

LWANIM_StateInfo gcsmaxi_animation_states[1] = {
#include "data_inc/D_L24_0025B860.inc"
};

VectorSlot gcsmaxi_down_axis[1] = {
#include "data_inc/D_L24_0025B870.inc"
};

/* Trail of each fragment. */
s32 gcsmaxi_fragment_trails[4] = {
#include "data_inc/D_L24_0025B880.inc"
};

Vec3 gcsmaxi_jet_offsets[2] = {
#include "data_inc/D_L24_0025B890.inc"
};

GCSFRAG_Config gcsmaxi_fragment_config[1] = {
#include "data_inc/D_L24_0025B8A8.inc"
};

ThreeTurretForms gcsmaxi_turret_forms[1] = {
#include "data_inc/D_L24_0025B8D0.inc"
};

ActorStateSet gcsmaxi_state_set[1] = {
#include "data_inc/D_L24_0025BB38.inc"
};

ColliderCallbacks gcsmaxi_callbacks[1] = {
#include "data_inc/D_L24_0025BB40.inc"
};

ACTOR_Type gcsmaxi_actor_type[1] = {
#include "data_inc/D_L24_0025BB68.inc"
};

/* Appear, flee out of sight, flee to a point, idle. */
ActorState gcsmaxi_states[4] = {
#include "data_inc/D_L24_0025D208.inc"
};

GCSMAXI_Config g_gcsmaxi_defaultConfig[1] = {
#include "data_inc/g_gcsmaxi_defaultConfig.inc"
};
