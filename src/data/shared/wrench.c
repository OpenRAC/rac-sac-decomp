/* Ring of the wrench powers with their names, icons and gadgets. */
WrenchPowerEntry wrench_power_entries[5] = {
#include "data_inc/D_L01_002670B0.inc"
};

/* Color cycle of the cursor of the wrench screen. */
tHUDCYCLEFX wrench_cursor_cycle[1] = {
#include "data_inc/D_L01_00267100.inc"
};

u8 wrench_jump_power_used[1] = {0}; /* D_L03_002967E4 */

u8 wrench_effects_started[SIZE_wrench_effects_started] = {0}; /* D_L03_002967E5 */

GENPAR_MobyFlameFireConfig wrench_first_flame[1] = {
#include "data_inc/D_L03_002967E8.inc"
};

/* Flames of the first power. */
MobyFlameEffectSlot wrench_first_flame_effect[1] = {
#include "data_inc/D_L03_00296848.inc"
};

GENPAR_MobyFlameFireConfig wrench_second_flame_0[1] = {
#include "data_inc/D_L03_00296870.inc"
};

GENPAR_MobyFlameFireConfig wrench_second_flame_1[1] = {
#include "data_inc/D_L03_002968D0.inc"
};

/* Flames of the last power. */
MobyFlameEffectSlot wrench_second_flame_effect[1] = {
#include "data_inc/D_L03_00296930.inc"
};

u32 wrench_bone_glow_min_colors[4] = {
#include "data_inc/D_L03_00296958.inc"
};

u32 wrench_bone_glow_max_colors[3] = {
#include "data_inc/D_L03_00296968.inc"
};

/* Jump table of a switch. */
u32 switch_wrench_update[40] = {
#include "data_inc/D_L03_002D3660.inc"
};

/* Jump table of a switch. */
u32 switch_wrench_post_anim_callback[22] = {
#include "data_inc/D_L03_002D3700.inc"
};

/* The places of the glows of a wrench power. */
Vec4 wrench_glow_offsets[6] = {
#include "data_inc/D_L03_002D8928.inc"
};

/* The places of the crystals that a swing raises from the floor. */
Vec3 wrench_crystal_shard_offsets[8] = {
#include "data_inc/D_L03_002D8988.inc"
};

VectorSlot wrench_first_person_offset[1] = {
#include "data_inc/D_L03_002D89E8.inc"
};

/* The fire on the wrench of a wrench power. */
MobyFlameConfigSlot wrench_flame[1] = {
#include "data_inc/D_L03_002D89F8.inc"
};

/* The sparks on the wrench of a wrench power. */
MobyShockedConfig wrench_shocked_config[1] = {
#include "data_inc/D_L03_002D8A10.inc"
};

/* The glow of a wrench power. */
MobyBoneGlowConfig wrench_bone_glow[1] = {
#include "data_inc/D_L03_002D8A30.inc"
};

/* Name hashes of the sounds. */
u32 wrench_sounds[2] = {
#include "data_inc/D_L03_002D8A50.inc"
};

WrenchSharedParams wrench_throw_params[1] = {
#include "data_inc/D_L03_002D8A58.inc"
};

/* Name hashes of the sounds. */
u32 wrench_throw_sounds[4] = {
#include "data_inc/D_L03_002D8A68.inc"
};

MobyTypeInfo Wrench_typeInfo[1] = {
#include "data_inc/Wrench_typeInfo.inc"
};

GadgetLevel g_WrenchDef0[1] = {
#include "data_inc/g_WrenchDef0.inc"
};

DataAddress g_WrenchType[1] = {0}; /* g_WrenchType */

u32 g_wrench_effectsRegistered[1] = {0}; /* g_wrench_effectsRegistered */

/* Chosen power of the wrench. */
s32 g_wrench_wrenchPower[1] = {0}; /* g_wrench_wrenchPower */
