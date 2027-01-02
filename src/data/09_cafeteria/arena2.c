MobyTypeInfo Arena2AcidFoodPile_typeInfo[1] = {
#include "data_inc/Arena2AcidFoodPile_typeInfo.inc"
};

MobyTypeInfo Arena2CartKnives_typeInfo[1] = {
#include "data_inc/Arena2CartKnives_typeInfo.inc"
};

MobyTypeInfo Arena2Cart_typeInfo[1] = {
#include "data_inc/Arena2Cart_typeInfo.inc"
};

MobyTypeInfo Arena2EnemySpawner_typeInfo[1] = {
#include "data_inc/Arena2EnemySpawner_typeInfo.inc"
};

MobyTypeInfo Arena2SwarmCap_typeInfo[1] = {
#include "data_inc/Arena2SwarmCap_typeInfo.inc"
};

MobyTypeInfo Arena2SwarmSpawner_typeInfo[1] = {
#include "data_inc/Arena2SwarmSpawner_typeInfo.inc"
};

MobyTypeInfo Arena2Trash_typeInfo[1] = {
#include "data_inc/Arena2Trash_typeInfo.inc"
};

MobyTypeInfo Arena2WaveHazards_typeInfo[1] = {
#include "data_inc/Arena2WaveHazards_typeInfo.inc"
};

/* Flight of the pieces of a broken cart. */
LWSHRAPNEL_Config arena2_cart_shrapnel[1] = {
#include "data_inc/D_L09_00292B00.inc"
};

MobyTypeAddress arena2_cart_knives_moby_type[1] = {0}; /* D_L09_00292B80 */

RIBBON_LinearSettings arena2_cart_knives_ribbon[1] = {
#include "data_inc/D_L09_00292B88.inc"
};

/* Frames since the player was poisoned last. */
f32 arena2_poison_timer[1] = {
#include "data_inc/D_L09_00292BEC.inc"
};

s32 arena2_swarm_spawner_hint_timer[2] = {0}; /* D_L09_00292BF0 */

/* Flight and bounces of trash that rolls. */
BALLPHYSICS_ConfigSlot arena2_trash_physics[1] = {
#include "data_inc/D_L09_00292BF8.inc"
};

/* Flight and bounces of the other trash models. */
BALLPHYSICS_ConfigSlot arena2_trash_other_physics[1] = {
#include "data_inc/D_L09_00292C50.inc"
};

char arena2_acid_food_pile_class_name[24] = {
#include "data_inc/D_L09_002CD888.inc"
};

char arena2_cart_class_name[16] = {
#include "data_inc/D_L09_002CD908.inc"
};

char arena2_cart_knives_class_name[24] = {
#include "data_inc/D_L09_002CD980.inc"
};

char arena2_enemy_spawner_class_name[24] = {
#include "data_inc/D_L09_002CDAA8.inc"
};

char arena2_swarm_cap_class_name[16] = {
#include "data_inc/D_L09_002CDB28.inc"
};

/* Jump table of a switch. */
u32 switch_arena2_swarm_cap_update[8] = {
#include "data_inc/D_L09_002CDBA0.inc"
};

char arena2_swarm_spawner_class_name[24] = {
#include "data_inc/D_L09_002CDBC0.inc"
};

char arena2_swarm_spawner_hint[24] = {
#include "data_inc/D_L09_002CDC40.inc"
};

char arena2_trash_class_name[16] = {
#include "data_inc/D_L09_002CDC58.inc"
};

char arena2_wave_hazards_class_name[24] = {
#include "data_inc/D_L09_002CDCD0.inc"
};

char arena2_acid_food_pile_pvars_name[24] = {
#include "data_inc/D_L09_002D20E0.inc"
};

char arena2_cart_pvars_name[16] = {
#include "data_inc/D_L09_002D20F8.inc"
};

/* Name hashes of the sounds. */
u32 arena2_cart_sounds[4] = {
#include "data_inc/D_L09_002D2120.inc"
};

/* Name hashes of the sounds. */
u32 arena2_cart_knives_sounds[2] = {
#include "data_inc/D_L09_002D2130.inc"
};

char arena2_wave_hazards_pvars_name[24] = {
#include "data_inc/D_L09_002D2180.inc"
};

char arena2_swarm_spawner_pvars_name[24] = {
#include "data_inc/D_L09_002D2198.inc"
};

char arena2_swarm_cap_pvars_name[24] = {
#include "data_inc/D_L09_002D21B0.inc"
};

char arena2_enemy_spawner_pvars_name[24] = {
#include "data_inc/D_L09_002D2200.inc"
};

/* Place of the trash along the axes of a tube. */
VectorSlot arena2_spawner_trash_offset[1] = {
#include "data_inc/D_L09_002D2218.inc"
};

/* Velocity of the trash along the axes of a tube. */
VectorSlot arena2_spawner_trash_velocity[1] = {
#include "data_inc/D_L09_002D2228.inc"
};

VirtualEntry _vt$17Arena2CartContent[9] = {
#include "data_inc/_vt$17Arena2CartContent.inc"
};

s32 g_arena2CartKnife_ribbonSys[1] = {
#include "data_inc/g_arena2CartKnife_ribbonSys.inc"
};
