MobyTypeInfo Arena4Shower_typeInfo[1] = {
#include "data_inc/Arena4Shower_typeInfo.inc"
};

s32 arena4_shower_dust_system[2] = {
#include "data_inc/D_L21_0028D280.inc"
};

/* One of the two cylinders of water. */
Cylinder_Config arena4_shower_wide_water[1] = {
#include "data_inc/D_L21_0028D288.inc"
};

/* One of the two cylinders of water. */
Cylinder_Config arena4_shower_narrow_water[1] = {
#include "data_inc/D_L21_0028D2B0.inc"
};

/* First of the objects that the shower breaks. */
MobyAddress arena4_shower_first_target[1] = {0}; /* D_L21_0028D2DC */

/* End of the objects that the shower breaks. */
MobyAddress arena4_shower_end_target[1] = {0}; /* D_L21_0028D2E0 */

char arena4_shower_class_name[16] = {
#include "data_inc/D_L21_002C7A30.inc"
};

/* Jump table of a switch. */
u32 switch_arena4_shower_update[6] = {
#include "data_inc/D_L21_002C7AC0.inc"
};

char arena4_shower_pvars_name[24] = {
#include "data_inc/D_L21_002CC1C0.inc"
};

u32 arena4_shower_sounds[4] = {
#include "data_inc/D_L21_002CC448.inc"
};

/* Drops of a shower that is off. */
DUST_Config arena4_shower_drip[1] = {
#include "data_inc/D_L21_002CC458.inc"
};

/* Mist of a charging or running shower. */
DUST_Config arena4_shower_mist[1] = {
#include "data_inc/D_L21_002CC490.inc"
};

/* Jet of a running shower. */
DUST_Config arena4_shower_jet[1] = {
#include "data_inc/D_L21_002CC4C8.inc"
};

/* Animation of a caught enemy, by kind. */
CaughtAnimation arena4_shower_caught_animations[5] = {
#include "data_inc/D_L21_002CC500.inc"
};
