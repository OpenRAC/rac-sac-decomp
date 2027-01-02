/* Room for the data of the largest state, worked out once. */
s32 opera_lemur_state_data_size[1] = {
#include "data_inc/D_L18_00214268.inc"
};

char opera_lemur_class_name[16] = {
#include "data_inc/D_L18_0024AEB0.inc"
};

char opera_lemur_pvars_name[16] = {
#include "data_inc/D_L18_0024BF48.inc"
};

OperaEnterConfig opera_lemur_enter[1] = {
#include "data_inc/D_L18_0024CD10.inc"
};

BasicNavigateToPointConfig opera_lemur_chase[1] = {
#include "data_inc/D_L18_0024CD48.inc"
};

TurnAndMeleeConfig opera_lemur_melee[1] = {
#include "data_inc/D_L18_0024CD58.inc"
};

ReallyBasicGetHitConfig opera_lemur_get_hit[1] = {
#include "data_inc/D_L18_0024CD98.inc"
};

OperaDeathConfig opera_lemur_death[1] = {
#include "data_inc/D_L18_0024CDA8.inc"
};

NavigateParams opera_lemur_navigation[1] = {
#include "data_inc/D_L18_0024DA40.inc"
};

DeathSparklesParams opera_lemur_death_sparkles[1] = {
#include "data_inc/D_L18_0024DA70.inc"
};

DeathSparklesGhostParamsSlot opera_lemur_death_ghosts[1] = {
#include "data_inc/D_L18_0024DAA0.inc"
};

/* Knockback speeds, indexed by the strength of the damage. */
f32 opera_lemur_death_speeds[4] = {
#include "data_inc/D_L18_0024DAD8.inc"
};

/* Knockback heights, indexed by the strength of the damage. */
f32 opera_lemur_death_heights[4] = {
#include "data_inc/D_L18_0024DAE8.inc"
};

MobyTypeInfo OperaLemur_typeInfo[1] = {
#include "data_inc/OperaLemur_typeInfo.inc"
};
