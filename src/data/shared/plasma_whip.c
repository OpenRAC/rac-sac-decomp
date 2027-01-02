/* Ids of the particle systems of the lash, by form of the whip. */
s32 plasma_whip_line_systems[2] = {
#include "data_inc/D_L03_00295EB8.inc"
};

char whip_intro_help[16] = {
#include "data_inc/D_L03_002D2030.inc"
};

char whip_mod_pyro_help[24] = {
#include "data_inc/D_L03_002D2040.inc"
};

char whip_mod_size_help[24] = {
#include "data_inc/D_L03_002D2058.inc"
};

/* Jump table of a switch. */
u32 switch_plasma_whip_update[6] = {
#include "data_inc/D_L03_002D2070.inc"
};

/* The start of the whip on the bone of the hand. */
VectorSlot plasma_whip_base_offset[1] = {
#include "data_inc/D_L03_002D7978.inc"
};

/* Size by weapon level. */
f32 plasma_whip_scales[8] = {
#include "data_inc/D_L03_002D7988.inc"
};

/* Name hashes of the sounds. */
u32 plasma_whip_sounds[8] = {
#include "data_inc/D_L03_002D79A8.inc"
};

/* The fire on a body that it hits. */
MobyFlameConfigSlot plasma_whip_flame[1] = {
#include "data_inc/D_L03_002D79C8.inc"
};

WhipLineConfig plasma_whip_line[1] = {
#include "data_inc/D_L03_002D79E0.inc"
};

/* The points of the model that the whip follows. */
MOBY_SkinnedModelTag plasma_whip_tags[18] = {
#include "data_inc/D_L03_002D79F0.inc"
};

MobyTypeInfo PlasmaWhip_typeInfo[1] = {
#include "data_inc/PlasmaWhip_typeInfo.inc"
};
