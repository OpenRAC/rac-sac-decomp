/* Line system of the first group of lines. */
s32 crossbow_shot_first_line_system[1] = {
#include "data_inc/D_L30_0025DF54.inc"
};

/* Line system of the second group of lines. */
s32 crossbow_shot_second_line_system[1] = {
#include "data_inc/D_L30_0025DF58.inc"
};

/* Particle system of the first and the last muzzle flare. */
s32 crossbow_shot_flare_system[1] = {
#include "data_inc/D_L30_0025DF5C.inc"
};

/* Particle system of the flares between them. */
s32 crossbow_shot_glow_system[1] = {
#include "data_inc/D_L30_0025DF60.inc"
};

MobyTypeAddress crossbow_shot_moby_type[1] = {0}; /* D_L30_0025DF64 */

char robo_ratchet_crossbow_shot_class_name[24] = {
#include "data_inc/D_L30_00296558.inc"
};

Line_ParamsSlot crossbow_shot_first_line_params[1] = {
#include "data_inc/D_L30_002998A0.inc"
};

Line_ParamsSlot crossbow_shot_second_line_params[1] = {
#include "data_inc/D_L30_002998B8.inc"
};

/* Place of the blinking light on the dart. */
VectorSlot crossbow_shot_light_offset[1] = {
#include "data_inc/D_L30_002998D0.inc"
};

BlastSpherePass crossbow_shot_blast_passes[4] = {
#include "data_inc/D_L30_002998E0.inc"
};

MobyTypeInfo RoboRatchetCrossbowShot_typeInfo[1] = {
#include "data_inc/RoboRatchetCrossbowShot_typeInfo.inc"
};
