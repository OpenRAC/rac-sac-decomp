GCSENEMY_KnockMotorConfig gcsbomber_knock_motor[1] = {
#include "data_inc/D_L24_00223FC0.inc"
};

DataAddress gcsbomber_jet_effects[6] = {
#include "data_inc/D_L24_00224118.inc"
};

VectorSlot gcsbomber_muzzle_offset[1] = {
#include "data_inc/D_L24_0025AEA0.inc"
};

GCSFRAG_Config gcsbomber_fragment_config[1] = {
#include "data_inc/D_L24_0025AEB0.inc"
};

/* Trail of each fragment. */
s32 gcsbomber_fragment_trails[4] = {
#include "data_inc/D_L24_0025AED8.inc"
};

FiveVectors gcsbomber_jet_offsets[1] = {
#include "data_inc/D_L24_0025AEE8.inc"
};

ActorStateSet gcsbomber_state_set[1] = {
#include "data_inc/D_L24_0025AF28.inc"
};

s32 gcsbomber_start_states[2] = {0}; /* D_L24_0025AF30 */

ColliderCallbacks gcsbomber_callbacks[1] = {
#include "data_inc/D_L24_0025AF38.inc"
};

ACTOR_Type gcsbomber_actor_type[1] = {
#include "data_inc/D_L24_0025AF60.inc"
};

/* Appear, flee, idle, evade. */
ActorState gcsbomber_states[4] = {
#include "data_inc/D_L24_0025D078.inc"
};

GCSBOMBER_Config g_gcsbomber_defaultConfig[1] = {
#include "data_inc/g_gcsbomber_defaultConfig.inc"
};
