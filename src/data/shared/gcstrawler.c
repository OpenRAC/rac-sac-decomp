GCSENEMY_KnockMotorConfig gcstrawler_knock_motor[1] = {
#include "data_inc/D_L24_00224D48.inc"
};

s32 gcstrawler_dust_system[1] = {
#include "data_inc/D_L24_00224E9C.inc"
};

s32 gcstrawler_laser_system[1] = {
#include "data_inc/D_L24_00224EA0.inc"
};

/* Dust at the trawler's end of the tractor beam. */
DUST_ConeEmitter gcstrawler_tractor_dust[1] = {
#include "data_inc/D_L24_00224EA8.inc"
};

/* Dust at the ship's end of the tractor beam. */
DUST_ConeEmitter gcstrawler_tractor_ship_dust[1] = {
#include "data_inc/D_L24_00224EF8.inc"
};

LWANIM_StateInfo gcstrawler_animation_states[1] = {
#include "data_inc/D_L24_0025C1F8.inc"
};

VectorSlot gcstrawler_model_offset[1] = {
#include "data_inc/D_L24_0025C208.inc"
};

/* Trail of each piece. */
s32 gcstrawler_piece_trails[8] = {
#include "data_inc/D_L24_0025C218.inc"
};

Vec3 gcstrawler_jet_offsets[2] = {
#include "data_inc/D_L24_0025C238.inc"
};

GCSFRAG_Config gcstrawler_fragment_config[1] = {
#include "data_inc/D_L24_0025C250.inc"
};

ThreeTurretForms gcstrawler_turret_forms[1] = {
#include "data_inc/D_L24_0025C278.inc"
};

DustyLaserConfig gcstrawler_laser_config[1] = {
#include "data_inc/D_L24_0025C540.inc"
};

GCSSOUND_EmitterConfig gcstrawler_explosion_sound[1] = {
#include "data_inc/D_L24_0025C5D8.inc"
};

ActorStateSet gcstrawler_state_set[1] = {
#include "data_inc/D_L24_0025C608.inc"
};

ColliderCallbacks gcstrawler_callbacks[1] = {
#include "data_inc/D_L24_0025C610.inc"
};

ACTOR_Type gcstrawler_actor_type[1] = {
#include "data_inc/D_L24_0025C638.inc"
};

/* Appear, flee out of sight, flee to a point, idle. */
FourActorStates gcstrawler_states[1] = {
#include "data_inc/D_L24_0025D428.inc"
};

GCSTRAWLER_Config g_gcstrawler_defaultConfig[1] = {
#include "data_inc/g_gcstrawler_defaultConfig.inc"
};
