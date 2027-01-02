MobyTypeInfo ArenaMolotovCocktail_typeInfo[1] = {
#include "data_inc/ArenaMolotovCocktail_typeInfo.inc"
};

DataAddress arena_molotov_cocktail_first[1] = {0}; /* D_L03_00294DCC */

DataAddress arena_molotov_cocktail_end[SIZE_arena_molotov_cocktail_end] = {0}; /* D_L03_00294DD0 */

GENPAR_FireConfig molotov_bottle_flame[1] = {
#include "data_inc/D_L03_00294DD8.inc"
};

GENPAR_FireConfig molotov_explosion_burst_inner[1] = {
#include "data_inc/D_L03_00294E18.inc"
};

GENPAR_FireConfig molotov_explosion_burst_outer[1] = {
#include "data_inc/D_L03_00294E58.inc"
};

GENPAR_FireConfig molotov_ground_flame_inner[1] = {
#include "data_inc/D_L03_00294E98.inc"
};

GENPAR_FireConfig molotov_ground_flame_outer[1] = {
#include "data_inc/D_L03_00294ED8.inc"
};

GENPAR_CrateSmokeOuterConfigSlot molotov_explosion_mushroom[1] = {
#include "data_inc/D_L03_00294F18.inc"
};

char arena_molotov_cocktail_class_name[24] = {
#include "data_inc/D_L03_002D0420.inc"
};

VectorSlot arena_molotov_trigger_start_size[1] = {
#include "data_inc/D_L03_002D04A8.inc"
};

/* Factor of the three axes for one step. */
VectorSlot arena_molotov_trigger_growth[1] = {
#include "data_inc/D_L03_002D04B8.inc"
};

char arena_molotov_cocktail_pvars_name[32] = {
#include "data_inc/D_L03_002D48A8.inc"
};

/* Added to the velocity of the thrown bottle. */
VectorSlot arena_molotov_gravity_step[1] = {
#include "data_inc/D_L03_002D5438.inc"
};

VectorSlot arena_molotov_bottle_flame_velocity[1] = {0}; /* D_L03_002D5448 */

VectorSlot arena_molotov_large_inner_flame_velocity[1] = {
#include "data_inc/D_L03_002D5458.inc"
};

VectorSlot arena_molotov_large_outer_flame_velocity[1] = {
#include "data_inc/D_L03_002D5468.inc"
};

VectorSlot arena_molotov_inner_flame_velocity[1] = {
#include "data_inc/D_L03_002D5478.inc"
};

VectorSlot arena_molotov_outer_flame_velocity[1] = {
#include "data_inc/D_L03_002D5488.inc"
};

VectorSlot arena_molotov_mushroom_velocity[1] = {
#include "data_inc/D_L03_002D5498.inc"
};

/* Name hashes of the sounds. */
u32 arena_molotov_sounds[2] = {
#include "data_inc/D_L03_002D54A8.inc"
};

MobyFlameConfig g_arenaMolotovCocktail_mobyFlameConfig[1] = {
#include "data_inc/g_arenaMolotovCocktail_mobyFlameConfig.inc"
};
