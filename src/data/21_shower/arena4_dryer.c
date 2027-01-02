MobyTypeInfoSlot Arena4Dryer_typeInfo[1] = {
#include "data_inc/Arena4Dryer_typeInfo.inc"
};

/* First of the objects that the dryer breaks. */
MobyAddress arena4_dryer_first_target[1] = {0}; /* D_L21_0028D204 */

/* End of the objects that the dryer breaks. */
MobyAddress arena4_dryer_end_target[1] = {0}; /* D_L21_0028D208 */

/* Particle system of the hot air. */
s32 arena4_dryer_shimmer_system[1] = {
#include "data_inc/D_L21_0028D20C.inc"
};

/* Particle system of the dust that the dryer sucks in. */
s32 arena4_dryer_dust_system[1] = {
#include "data_inc/D_L21_0028D210.inc"
};

/* Dust particles for each frame. */
f32 arena4_dryer_dust_rate[1] = {
#include "data_inc/D_L21_0028D214.inc"
};

/* Dust that the dryer sucks in. */
DUST_Config arena4_dryer_dust[1] = {
#include "data_inc/D_L21_0028D218.inc"
};

/* Hot air of the burning dryer. */
XPAR_ShimmerParticleEmitter arena4_dryer_shimmer[1] = {
#include "data_inc/D_L21_0028D250.inc"
};

char arena4_dryer_class_name[16] = {
#include "data_inc/D_L21_002C7950.inc"
};

/* Jump table of a switch. */
u32 switch_arena4_dryer_update[12] = {
#include "data_inc/D_L21_002C79D0.inc"
};

/* Jump table of a switch. */
u32 switch_arena4_dryer_collect_enemies[12] = {
#include "data_inc/D_L21_002C7A00.inc"
};

char arena4_dryer_pvars_name[24] = {
#include "data_inc/D_L21_002CC3C0.inc"
};

u32 arena4_dryer_sounds[6] = {
#include "data_inc/D_L21_002CC3D8.inc"
};

/* Flames on the enemies in the dryer. */
MobyFlameConfigSlot arena4_dryer_flame[1] = {
#include "data_inc/D_L21_002CC3F0.inc"
};

/* Animation of a caught enemy, by kind. */
CaughtAnimation arena4_dryer_caught_animations[5] = {
#include "data_inc/D_L21_002CC408.inc"
};
