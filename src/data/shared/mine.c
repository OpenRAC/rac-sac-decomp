MobyTypeAddress mine_moby_type[1] = {0}; /* D_L03_00295BBC */

s32 mine_scorch_system[1] = {
#include "data_inc/D_L03_00295BC0.inc"
};

DECAL_ThreeKeyRamp mine_scorch_ramp[1] = {
#include "data_inc/D_L03_00295BC8.inc"
};

DECAL_CSRampConfig mine_scorch_marks[3] = {
#include "data_inc/D_L03_00295C38.inc"
};

DECAL_CircleVolume mine_scorch_area[1] = {
#include "data_inc/D_L03_00295C98.inc"
};

s32 mine_burning_dust_system[2] = {
#include "data_inc/D_L03_00295CA8.inc"
};

DUST_Config mine_burning_dust[1] = {
#include "data_inc/D_L03_00295CB0.inc"
};

DUST_ConeEmitter mine_burning_emitter[1] = {
#include "data_inc/D_L03_00295CE8.inc"
};

s32 mine_wait_glow_system[2] = {
#include "data_inc/D_L03_00295D38.inc"
};

FLASH_EmitterConfig mine_wait_glow[1] = {
#include "data_inc/D_L03_00295D40.inc"
};

Electric_ConfigSlot mine_prong_arc[1] = {
#include "data_inc/D_L03_00295D88.inc"
};

Electric_ConfigSlot mine_random_bolt[1] = {
#include "data_inc/D_L03_00295DF0.inc"
};

BALLPHYSICS_Config mine_bouncer_ball[1] = {
#include "data_inc/D_L03_00295E50.inc"
};

u32 D_L03_002D1CC8[2] = {0}; /* D_L03_002D1CC8 */

/* Jump table of a switch. */
u32 switch_mine_update[6] = {
#include "data_inc/D_L03_002D1CD0.inc"
};

VectorSlot mine_launch_offset[1] = {
#include "data_inc/D_L03_002D1CE8.inc"
};

VectorSlot mine_bolt_glow_offset[1] = {
#include "data_inc/D_L03_002D1CF8.inc"
};

/* The place of a mine on its thrower at a blow. */
VectorSlot mine_melee_offset[1] = {
#include "data_inc/D_L03_002D7688.inc"
};

/* How near a target sets it off, by level. */
f32 mine_trigger_radii[8] = {
#include "data_inc/D_L03_002D7698.inc"
};

/* By level. */
f32 mine_blast_radii[8] = {
#include "data_inc/D_L03_002D76B8.inc"
};

/* How far it looks for a target, by level. */
f32 mine_search_radii[8] = {
#include "data_inc/D_L03_002D76D8.inc"
};

/* Name hashes of the sounds. */
u32 mine_sounds[12] = {
#include "data_inc/D_L03_002D76F8.inc"
};

/* How near a target sets it off, by level. */
f32 mine_bouncer_trigger_radii[8] = {
#include "data_inc/D_L03_002D7728.inc"
};

/* By level. */
f32 mine_bouncer_blast_radii[8] = {
#include "data_inc/D_L03_002D7748.inc"
};

/* Name hashes of the sounds. */
u32 mine_bouncer_sounds[2] = {
#include "data_inc/D_L03_002D7768.inc"
};

GloveConfig G_mineConfig[1] = {
#include "data_inc/G_mineConfig.inc"
};

/* Used in the first person view. */
GloveConfig G_mineConfig_FP[1] = {
#include "data_inc/G_mineConfig_FP.inc"
};

MobyTypeInfo MineBouncer_typeInfo[1] = {
#include "data_inc/MineBouncer_typeInfo.inc"
};

MobyTypeInfo Mine_typeInfo[1] = {
#include "data_inc/Mine_typeInfo.inc"
};

GadgetLevel g_MineLauncherDef0[1] = {
#include "data_inc/g_MineLauncherDef0.inc"
};

GadgetLevel g_MineLauncherDef1[1] = {
#include "data_inc/g_MineLauncherDef1.inc"
};

GadgetLevel g_MineLauncherDef2[1] = {
#include "data_inc/g_MineLauncherDef2.inc"
};

GadgetLevel g_MineLauncherDef3[1] = {
#include "data_inc/g_MineLauncherDef3.inc"
};

GadgetLevel g_MineLauncherDef4[1] = {
#include "data_inc/g_MineLauncherDef4.inc"
};

GadgetLevel g_MineLauncherDef5[1] = {
#include "data_inc/g_MineLauncherDef5.inc"
};

GadgetLevel g_MineLauncherDef6[1] = {
#include "data_inc/g_MineLauncherDef6.inc"
};

GadgetLevel g_MineLauncherDef7[1] = {
#include "data_inc/g_MineLauncherDef7.inc"
};

GadgetMod g_MineLauncherOrdMod[1] = {
#include "data_inc/g_MineLauncherOrdMod.inc"
};

GadgetMod g_MineLauncherPersMod[1] = {
#include "data_inc/g_MineLauncherPersMod.inc"
};
