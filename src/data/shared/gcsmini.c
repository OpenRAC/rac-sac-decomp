VectorSlot gcsmini_muzzle_offset[1] = {
#include "data_inc/D_L24_0025C098.inc"
};

GCSFRAG_Config gcsmini_fragment_config[1] = {
#include "data_inc/D_L24_0025C0A8.inc"
};

VectorSlot gcsmini_jet_offset[1] = {
#include "data_inc/D_L24_0025C0D0.inc"
};

ActorStateSet gcsmini_state_set[1] = {
#include "data_inc/D_L24_0025C0E0.inc"
};

/* First state by the setting of the enemy. */
s32 gcsmini_start_states[2] = {
#include "data_inc/D_L24_0025C0E8.inc"
};

ColliderCallbacks gcsmini_callbacks[1] = {
#include "data_inc/D_L24_0025C0F0.inc"
};

ACTOR_Type gcsmini_actor_type[1] = {
#include "data_inc/D_L24_0025C118.inc"
};

/* Appear, launch, flee, idle, evade. */
FiveActorStates gcsmini_states[1] = {
#include "data_inc/D_L24_0025D308.inc"
};

GcsFighterConfig g_gcsmini_defaultConfig[1] = {
#include "data_inc/g_gcsmini_defaultConfig.inc"
};

GcsFighterConfig g_gcsmini_defaultLaunchedConfig[1] = {
#include "data_inc/g_gcsmini_defaultLaunchedConfig.inc"
};
