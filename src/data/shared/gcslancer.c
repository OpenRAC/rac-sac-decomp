/* Jump table of a switch. */
u32 switch_gcslancer_animate[5] = {
#include "data_inc/D_L24_00259420.inc"
};

VectorSlot gcslancer_muzzle_offset[1] = {
#include "data_inc/D_L24_0025B6E0.inc"
};

GCSFRAG_Config gcslancer_fragment_config[1] = {
#include "data_inc/D_L24_0025B6F0.inc"
};

/* Trail of each fragment. */
s32 gcslancer_fragment_trails[8] = {
#include "data_inc/D_L24_0025B718.inc"
};

VectorSlot gcslancer_jet_offset[1] = {
#include "data_inc/D_L24_0025B738.inc"
};

Vec3 gcslancer_shield_points[4] = {
#include "data_inc/D_L24_0025B748.inc"
};

ActorStateSet gcslancer_state_set[1] = {
#include "data_inc/D_L24_0025B778.inc"
};

s32 gcslancer_start_states[2] = {0}; /* D_L24_0025B780 */

ColliderCallbacks gcslancer_callbacks[1] = {
#include "data_inc/D_L24_0025B788.inc"
};

ACTOR_Type gcslancer_actor_type[1] = {
#include "data_inc/D_L24_0025B7B0.inc"
};

/* Appear, flee, idle, strafe. */
ActorState gcslancer_states[4] = {
#include "data_inc/D_L24_0025D140.inc"
};

GCSLANCER_Config g_gcslancer_defaultConfig[1] = {
#include "data_inc/g_gcslancer_defaultConfig.inc"
};
