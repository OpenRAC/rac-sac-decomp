/* Frames that the entry camera still has. */
f32 arena_entry_camera_frames[1] = {0}; /* D_L15_00259864 */

/* Frames that the camera still looks at the focus point. */
f32 arena_focus_camera_frames[1] = {0}; /* D_L15_00259868 */

/* The moby that runs the arena. */
MobyAddress high_stakes_arena_controller[1] = {0}; /* D_L15_0025986C */

/* Frames until the camera may look at Clank again. */
s32 arena_focus_clank_cooldown[1] = {0}; /* D_L15_00259870 */

u8 arena_entry_camera_shown[4] = {0}; /* D_L15_00259874 */

/* Squared distance from which the camera keeps the focus point as its second target. */
f32 arena_focus_distance_squared[1] = {
#include "data_inc/D_L15_00259878.inc"
};

u32 high_stakes_russian_idle_animations[6] = {
#include "data_inc/D_L15_00259880.inc"
};

u32 high_stakes_sexy_idle_animations[4] = {
#include "data_inc/D_L15_00259898.inc"
};

u32 high_stakes_shiek_idle_animations[6] = {
#include "data_inc/D_L15_002598A8.inc"
};

char high_stakes_gb_controller_class_name[24] = {
#include "data_inc/D_L15_00295048.inc"
};

/* Jump table of a switch. */
u32 switch_high_stakes_gb_controller_update[12] = {
#include "data_inc/D_L15_002950D0.inc"
};

char high_stakes_gb_russian_class_name[24] = {
#include "data_inc/D_L15_00295100.inc"
};

char high_stakes_gb_sexy_class_name[24] = {
#include "data_inc/D_L15_00295180.inc"
};

char high_stakes_gb_shiek_class_name[24] = {
#include "data_inc/D_L15_00295200.inc"
};

char high_stakes_gb_spawner_class_name[24] = {
#include "data_inc/D_L15_00295280.inc"
};

char high_stakes_gb_controller_pvars_name[32] = {
#include "data_inc/D_L15_00296D98.inc"
};

char high_stakes_gb_spawner_pvars_name[32] = {
#include "data_inc/D_L15_00298280.inc"
};

/* Number of gadget bots, by arena. */
u32 high_stakes_arena_bot_counts[2] = {
#include "data_inc/D_L15_00298678.inc"
};

char high_stakes_gb_russian_pvars_name[32] = {
#include "data_inc/D_L15_00298680.inc"
};

char high_stakes_gb_sexy_pvars_name[24] = {
#include "data_inc/D_L15_002986A0.inc"
};

char high_stakes_gb_shiek_pvars_name[24] = {
#include "data_inc/D_L15_002986B8.inc"
};

u8 G_highStakes_ForceSuccessAnims[2] = {0}; /* G_highStakes_ForceSuccessAnims */

u8 G_highStakes_SkipCurrentArenaChallenge[4] = {0}; /* G_highStakes_SkipCurrentArenaChallenge */

u8 G_highStakes_SkipFowardToArena1[1] = {0}; /* G_highStakes_SkipFowardToArena1 */

u8 G_highStakes_SkipFowardToArena2[1] = {0}; /* G_highStakes_SkipFowardToArena2 */

MobyTypeInfoSlot HighStakesGBController_typeInfo[1] = {
#include "data_inc/HighStakesGBController_typeInfo.inc"
};

MobyTypeInfo HighStakesGBRussian_typeInfo[1] = {
#include "data_inc/HighStakesGBRussian_typeInfo.inc"
};

MobyTypeInfo HighStakesGBSexy_typeInfo[1] = {
#include "data_inc/HighStakesGBSexy_typeInfo.inc"
};

MobyTypeInfo HighStakesGBShiek_typeInfo[1] = {
#include "data_inc/HighStakesGBShiek_typeInfo.inc"
};

MobyTypeInfo HighStakesGBSpawner_typeInfo[1] = {
#include "data_inc/HighStakesGBSpawner_typeInfo.inc"
};
