LWSHRAPNEL_Config lvl04_barrel_shrapnel[1] = {
#include "data_inc/D_L10_0026E410.inc"
};

LWSHRAPNEL_Config lvl04_barrel_holder_shrapnel[1] = {
#include "data_inc/D_L10_0026E490.inc"
};

s32 lvl04_egg_building_dust_system[2] = {0}; /* D_L10_0026E510 */

LWSHRAPNEL_Config lvl04_egg_support_shrapnel[1] = {
#include "data_inc/D_L10_0026E518.inc"
};

/* Flight and bounces of trash that rolls. */
BALLPHYSICS_ConfigSlot lvl04_trash_physics[1] = {
#include "data_inc/D_L10_0026E5F0.inc"
};

/* Flight and bounces of the other trash models. */
BALLPHYSICS_Config lvl04_trash_other_physics[1] = {
#include "data_inc/D_L10_0026E648.inc"
};

MobyAddress lvl04_trash_can_hit_last[1] = {0}; /* D_L10_0026E69C */

LWSHRAPNEL_Config lvl04_trash_can_shrapnel[1] = {
#include "data_inc/D_L10_0026E6A0.inc"
};

char lvl04_carn_skill_points_class_name[24] = {
#include "data_inc/D_L10_002AB0C0.inc"
};

char lvl04_disguise_cart_hint[16] = {
#include "data_inc/D_L10_002AB1C0.inc"
};

char lvl04_kingpin_chase_event_class_name[24] = {
#include "data_inc/D_L10_002AB3C0.inc"
};

char lvl04_level_end_cutscene_class_name[24] = {
#include "data_inc/D_L10_002AB440.inc"
};

/* Jump table of a switch. */
u32 switch_lvl04_level_end_cutscene_update[6] = {
#include "data_inc/D_L10_002AB4C0.inc"
};

char lvl04_start_cam_class_name[16] = {
#include "data_inc/D_L10_002AB558.inc"
};

char lvl04_barrel_holder_pvars_name[24] = {
#include "data_inc/D_L10_002AE9A0.inc"
};

char lvl04_egg_support_pvars_name[24] = {
#include "data_inc/D_L10_002AE9B8.inc"
};

SpringParamsSlot lvl04_barrel_steering_spring[1] = {
#include "data_inc/D_L10_002AECF0.inc"
};

/* Corner of the box that hurts the player. */
VectorSlot lvl04_barrel_box_max[1] = {
#include "data_inc/D_L10_002AED00.inc"
};

/* Corner of the box that hurts the player. */
VectorSlot lvl04_barrel_box_min[1] = {
#include "data_inc/D_L10_002AED10.inc"
};

GooSplashConfig lvl04_barrel_goo_splash[1] = {
#include "data_inc/D_L10_002AED20.inc"
};

/* Name hashes of the sounds. */
u32 lvl04_barrel_sounds[2] = {
#include "data_inc/D_L10_002AED38.inc"
};

char lvl04_carn_skill_points_pvars_name[32] = {
#include "data_inc/D_L10_002AED40.inc"
};

char lvl04_disguise_cart_pvars_name[24] = {
#include "data_inc/D_L10_002AED60.inc"
};

/* Place of the player at the cart for each disguise. */
Vec4 lvl04_disguise_cart_player_offsets[3] = {
#include "data_inc/D_L10_002AED78.inc"
};

/* Animations of each disguise. */
ClankDisguiseParams lvl04_disguises[3] = {
#include "data_inc/D_L10_002AEDA8.inc"
};

/* Form of the prop of each disguise. */
u32 lvl04_disguise_prop_forms[4] = {
#include "data_inc/D_L10_002AEDF0.inc"
};

char lvl04_egg_building_pvars_name[24] = {
#include "data_inc/D_L10_002AEE00.inc"
};

/* Name hashes of the sounds. */
u32 lvl04_egg_building_sounds[2] = {
#include "data_inc/D_L10_002AEE18.inc"
};

DUST_Config lvl04_egg_building_dust[1] = {
#include "data_inc/D_L10_002AEE20.inc"
};

char lvl04_level_end_cutscene_pvars_name[32] = {
#include "data_inc/D_L10_002AEEF0.inc"
};

VectorSlot lvl04_start_camera_position[1] = {
#include "data_inc/D_L10_002AEF30.inc"
};

Vec3 lvl04_start_camera_target[1] = {
#include "data_inc/D_L10_002AEF40.inc"
};

/* Noise of a hit that others can hear. */
AudioEventParams lvl04_trash_can_noise[1] = {
#include "data_inc/D_L10_002AEF50.inc"
};

/* Place where the trash flies out. */
VectorSlot lvl04_trash_can_opening_offset[1] = {
#include "data_inc/D_L10_002AEF68.inc"
};

/* Name hashes of the sounds. */
u32 lvl04_trash_can_sounds[2] = {
#include "data_inc/D_L10_002AEF78.inc"
};

MobyTypeInfo Lvl04BarrelHolder_typeInfo[1] = {
#include "data_inc/Lvl04BarrelHolder_typeInfo.inc"
};

MobyTypeInfo Lvl04Barrel_typeInfo[1] = {
#include "data_inc/Lvl04Barrel_typeInfo.inc"
};

MobyTypeInfo Lvl04CarnSkillPoints_typeInfo[1] = {
#include "data_inc/Lvl04CarnSkillPoints_typeInfo.inc"
};

MobyTypeInfo Lvl04DisguiseCart_typeInfo[1] = {
#include "data_inc/Lvl04DisguiseCart_typeInfo.inc"
};

MobyTypeInfo Lvl04EggBuildingRubble_typeInfo[1] = {
#include "data_inc/Lvl04EggBuildingRubble_typeInfo.inc"
};

MobyTypeInfo Lvl04EggBuilding_typeInfo[1] = {
#include "data_inc/Lvl04EggBuilding_typeInfo.inc"
};

MobyTypeInfo Lvl04EggSupport_typeInfo[1] = {
#include "data_inc/Lvl04EggSupport_typeInfo.inc"
};

MobyTypeInfo Lvl04KingpinChaseEvent_typeInfo[1] = {
#include "data_inc/Lvl04KingpinChaseEvent_typeInfo.inc"
};

MobyTypeInfo Lvl04LevelEndCutscene_typeInfo[1] = {
#include "data_inc/Lvl04LevelEndCutscene_typeInfo.inc"
};

MobyTypeInfo Lvl04StartCam_typeInfo[1] = {
#include "data_inc/Lvl04StartCam_typeInfo.inc"
};

MobyTypeInfo Lvl04TrashCan_typeInfo[1] = {
#include "data_inc/Lvl04TrashCan_typeInfo.inc"
};

MobyTypeInfo Lvl04Trash_typeInfo[1] = {
#include "data_inc/Lvl04Trash_typeInfo.inc"
};
