s32 acid_food_splash_decal_system[1] = {
#include "data_inc/D_L03_00296A9C.inc"
};

s32 acid_food_splash_dust_system[1] = {
#include "data_inc/D_L03_00296AA0.inc"
};

u32 acid_food_splash_smoke_material[1] = {
#include "data_inc/D_L03_00296AA4.inc"
};

/* Dust ring of an acid splash, scaled by its radius. */
DUST_Config acid_food_splash_dust[1] = {
#include "data_inc/D_L03_00296AA8.inc"
};

DECAL_RampKey acid_food_splash_ramp_keys_0[4] = {
#include "data_inc/D_L03_00296AE0.inc"
};

DECAL_RampKey acid_food_splash_ramp_keys_2[4] = {
#include "data_inc/D_L03_00296B70.inc"
};

DECAL_RampKey acid_food_splash_ramp_keys_1[4] = {
#include "data_inc/D_L03_00296C00.inc"
};

/* Decal ramps by the color of the splash. */
DECAL_CSRampConfig acid_food_splash_ramps[3] = {
#include "data_inc/D_L03_00296C90.inc"
};

DECAL_CircleVolume acid_food_splash_decal_volume[1] = {
#include "data_inc/D_L03_00296CF0.inc"
};

/* Poison of the player who stands in an acid splash. */
MobyPoisonConfig acid_food_splash_poison[1] = {
#include "data_inc/D_L03_00296D00.inc"
};

VirtualEntry _vt$14AcidFoodSplash[6] = {
#include "data_inc/_vt$14AcidFoodSplash.inc"
};
