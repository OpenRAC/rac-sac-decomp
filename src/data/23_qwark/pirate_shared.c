u8 pirate_shared_initialized[4] = {0}; /* D_L23_0020CCC0 */

/* Particle system of the explosion of a pirate. */
s32 pirate_explosion_spore_system[1] = {
#include "data_inc/D_L23_0020CCC4.inc"
};

/* Particle system of the dust of the explosion. */
s32 pirate_explosion_dust_system[1] = {
#include "data_inc/D_L23_0020CCC8.inc"
};

/* Range of the distance at which the spores start. */
FloatRange pirate_explosion_radius_range[1] = {
#include "data_inc/D_L23_00244AE8.inc"
};

SporesplosionConfig pirate_explosion_spores[1] = {
#include "data_inc/D_L23_00244AF0.inc"
};

DUST_Config pirate_explosion_dust[1] = {
#include "data_inc/D_L23_00244B30.inc"
};

/* How each of the three kinds of pirate is created. */
PirateTypeEntry pirate_types[3] = {
#include "data_inc/D_L23_00244B68.inc"
};

u32 pirate_shared_sounds[2] = {
#include "data_inc/D_L23_00244B80.inc"
};
