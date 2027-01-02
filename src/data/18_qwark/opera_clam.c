/* Room for the data of the largest state, worked out once. */
s32 opera_clam_state_data_size[1] = {
#include "data_inc/D_L18_002141F4.inc"
};

/* Height of the clam during the animation of its walk. */
f32 opera_clam_walk_height[1] = {
#include "data_inc/D_L18_002141F8.inc"
};

/* Height of the clam during all other animations. */
f32 opera_clam_height[1] = {
#include "data_inc/D_L18_002141FC.inc"
};

char opera_clam_class_name[16] = {
#include "data_inc/D_L18_0024AAD8.inc"
};

char opera_clam_pvars_name[16] = {
#include "data_inc/D_L18_0024BF08.inc"
};

OperaEnterConfig opera_clam_enter[1] = {
#include "data_inc/D_L18_0024CA18.inc"
};

BasicNavigateToPointConfig opera_clam_navigate[1] = {
#include "data_inc/D_L18_0024CA50.inc"
};

TurnAndMeleeConfig opera_clam_melee[1] = {
#include "data_inc/D_L18_0024CA60.inc"
};

ReallyBasicGetHitConfig opera_clam_get_hit[1] = {
#include "data_inc/D_L18_0024CAA0.inc"
};

OperaDeathConfig opera_clam_death[1] = {
#include "data_inc/D_L18_0024CAB0.inc"
};

DeathSparklesParams opera_clam_death_sparkles[1] = {
#include "data_inc/D_L18_0024D9B8.inc"
};

DeathSparklesGhostParamsSlot opera_clam_death_ghosts[1] = {
#include "data_inc/D_L18_0024D9E8.inc"
};

/* Knockback speeds, indexed by the strength of the damage. */
f32 opera_clam_death_speeds[4] = {
#include "data_inc/D_L18_0024DA20.inc"
};

/* Knockback heights, indexed by the strength of the damage. */
f32 opera_clam_death_heights[4] = {
#include "data_inc/D_L18_0024DA30.inc"
};

MobyTypeInfo OperaClam_typeInfo[1] = {
#include "data_inc/OperaClam_typeInfo.inc"
};
