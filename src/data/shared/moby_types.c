MobyTypeInfo AmmoTeleporter_typeInfo[1] = {
#include "data_inc/AmmoTeleporter_typeInfo.inc"
};

MobyTypeInfo Arena4Trash_typeInfo[1] = {
#include "data_inc/Arena4Trash_typeInfo.inc"
};

MobyTypeInfo BladeSlingerShot_typeInfo[1] = {
#include "data_inc/BladeSlingerShot_typeInfo.inc"
};

MobyTypeInfo CollectionRing_typeInfo[1] = {
#include "data_inc/CollectionRing_typeInfo.inc"
};

MobyTypeInfo CollisionController_typeInfo[1] = {
#include "data_inc/CollisionController_typeInfo.inc"
};

MobyTypeInfo ContinuePoint_typeInfo[1] = {
#include "data_inc/ContinuePoint_typeInfo.inc"
};

MobyTypeInfo CrystalGroundShard_typeInfo[1] = {
#include "data_inc/CrystalGroundShard_typeInfo.inc"
};

MobyTypeInfo CutCamera_typeInfo[1] = {
#include "data_inc/CutCamera_typeInfo.inc"
};

MobyAddress active_continue_point[1] = {0}; /* D_L01_0026B608 */

u32 generic_tie_form_type[1] = {0}; /* D_L01_0026BB78 */

/* Object that the player hides in. */
MobyAddress hide_object_moby[1] = {0}; /* D_L01_0026BB7C */

s32 loom_bloom_pesticide_system[1] = {
#include "data_inc/D_L01_0026C4C0.inc"
};

/* Size of a mask beside the bone of the head. */
f32 mask_scale[1] = {
#include "data_inc/D_L01_0026C5F4.inc"
};

/* Clears the prompt of an earlier use once. */
u8 phone_booth_clears_prompt[3] = {
#include "data_inc/D_L01_0026C71C.inc"
};

s32 spitfire_spin_whip_system[1] = {0}; /* D_L01_0026CA80 */

char ammo_teleporter_class_name[16] = {
#include "data_inc/D_L01_002A68C0.inc"
};

char weapon_teleport_hint[24] = {
#include "data_inc/D_L01_002A6938.inc"
};

char mask_class_name[8] = {
#include "data_inc/D_L01_002A69F8.inc"
};

char continue_point_class_name[16] = {
#include "data_inc/D_L01_002A6F48.inc"
};

char cut_camera_class_name[16] = {
#include "data_inc/D_L01_002A7378.inc"
};

char disguise_prop_class_name[16] = {
#include "data_inc/D_L01_002A73F0.inc"
};

char fog_moby_class_name[8] = {
#include "data_inc/D_L01_002A7880.inc"
};

char generic_tie_form_class_name[16] = {
#include "data_inc/D_L01_002A7AE0.inc"
};

char hide_object_class_name[16] = {
#include "data_inc/D_L01_002A7B58.inc"
};

char intro_movie_class_name[16] = {
#include "data_inc/D_L01_002A8110.inc"
};

char loom_bloom_class_name[16] = {
#include "data_inc/D_L01_002A8710.inc"
};

u32 D_L01_002A8788[2] = {0}; /* D_L01_002A8788 */

/* Jump table of a switch. */
u32 switch_loom_bloom_update[6] = {
#include "data_inc/D_L01_002A8790.inc"
};

char matrix_moby_class_name[16] = {
#include "data_inc/D_L01_002A8B90.inc"
};

char model_moby_class_name[16] = {
#include "data_inc/D_L01_002A8C80.inc"
};

char money_clip_weapon_class_name[16] = {
#include "data_inc/D_L01_002A8D98.inc"
};

char money_clip_groovy_hint[16] = {
#include "data_inc/D_L01_002A8E10.inc"
};

char agency_vendor_hint[24] = {
#include "data_inc/D_L01_002A9008.inc"
};

/* Jump table of a switch. */
u32 switch_phone_booth_update_transistions[10] = {
#include "data_inc/D_L01_002A9020.inc"
};

char plaque_popup_text_class_name[16] = {
#include "data_inc/D_L01_002A9048.inc"
};

/* Jump table of a switch. */
u32 switch_plaque_popup_text_update[32] = {
#include "data_inc/D_L01_002A90C0.inc"
};

char region_class_name[8] = {
#include "data_inc/D_L01_002A9278.inc"
};

char set_camera_class_name[16] = {
#include "data_inc/D_L01_002A95F0.inc"
};

char spitfire_class_name[16] = {
#include "data_inc/D_L01_002A9850.inc"
};

char start_continue_point_class_name[24] = {
#include "data_inc/D_L01_002A98C8.inc"
};

char therm_optic_target_class_name[24] = {
#include "data_inc/D_L01_002A9D40.inc"
};

char trigger_collection_class_name[24] = {
#include "data_inc/D_L01_002A9FF8.inc"
};

/* Jump table of a switch. */
u32 switch_uber_door_update[6] = {
#include "data_inc/D_L01_002AA0F0.inc"
};

char trigger_collection_pvars_name[24] = {
#include "data_inc/D_L01_002AAA08.inc"
};

char ammo_teleporter_pvars_name[24] = {
#include "data_inc/D_L01_002AAA48.inc"
};

TeleportConfig ammo_teleport_config[1] = {
#include "data_inc/D_L01_002AAA78.inc"
};

char continue_point_pvars_name[24] = {
#include "data_inc/D_L01_002AB538.inc"
};

char cut_camera_pvars_name[16] = {
#include "data_inc/D_L01_002ABB60.inc"
};

char fog_moby_pvars_name[16] = {
#include "data_inc/D_L01_002ABEF8.inc"
};

char hide_object_pvars_name[16] = {
#include "data_inc/D_L01_002AC110.inc"
};

/* One row for each model that the player can hide in. */
HideObjectConfig hide_object_config[4] = {
#include "data_inc/D_L01_002AC120.inc"
};

char intro_movie_pvars_name[16] = {
#include "data_inc/D_L01_002AC548.inc"
};

char uber_door_pvars_name[16] = {
#include "data_inc/D_L01_002AC648.inc"
};

PESTICIDE_Config loom_bloom_pesticide[1] = {
#include "data_inc/D_L01_002AC7B8.inc"
};

/* Place of a mask that has no placement record. */
VectorSlot mask_default_offset[1] = {0}; /* D_L01_002ACD98 */

/* How the mask sits on each enemy, by type and model. */
MaskPlacementTable mask_placements[1] = {
#include "data_inc/D_L01_002ACDA8.inc"
};

ACTOR_Type mask_actor_type[1] = {
#include "data_inc/D_L01_002AD3B0.inc"
};

/* Place of the gadget in the first person view. */
VectorSlot money_clip_weapon_first_person_offset[1] = {0}; /* D_L01_002AD448 */

/* Where its shots and its aim start. */
VectorSlot money_clip_weapon_muzzle_offset[1] = {0}; /* D_L01_002AD458 */

char phone_booth_pvars_name[16] = {
#include "data_inc/D_L01_002AD788.inc"
};

char plaque_popup_text_pvars_name[24] = {
#include "data_inc/D_L01_002AD798.inc"
};

char region_pvars_name[16] = {
#include "data_inc/D_L01_002AD9C0.inc"
};

char set_camera_pvars_name[16] = {
#include "data_inc/D_L01_002ADC60.inc"
};

char start_continue_point_pvars_name[24] = {
#include "data_inc/D_L01_002ADD18.inc"
};

char therm_optic_target_pvars_name[24] = {
#include "data_inc/D_L01_002ADE98.inc"
};

/* Texture numbers of the materials of the target. */
u32 therm_optic_target_textures[6] = {
#include "data_inc/D_L01_002ADF20.inc"
};

/* Title and description of the codes, by level and code. */
CodeText alien_code_texts[124] = {
#include "data_inc/D_L01_002ADF38.inc"
};

/* How far each model of door slides. */
DoorTravel uber_door_travels[15] = {
#include "data_inc/D_L01_002AE598.inc"
};

BALLPHYSICS_Config arena4_trash_ball[1] = {
#include "data_inc/D_L03_00294A10.inc"
};

/* Id of a particle system, kept as a float. */
f32 crystal_ground_shard_debris_system[1] = {
#include "data_inc/D_L03_00295430.inc"
};

LWSHRAPNEL_Config destructible_cover_shrapnel[1] = {
#include "data_inc/D_L03_00295438.inc"
};

/* Look of one kind of wave. */
RIBBON_LinearSettings electroshock_wave_ribbon_0[1] = {
#include "data_inc/D_L03_00295568.inc"
};

RIBBON_LinearSettings electroshock_wave_ribbon_1[1] = {
#include "data_inc/D_L03_00295590.inc"
};

RIBBON_LinearSettings electroshock_wave_ribbon_2[1] = {
#include "data_inc/D_L03_002955B8.inc"
};

s32 electroshock_wave_ribbon_system[1] = {0}; /* D_L03_002955E0 */

MobyTypeAddress flat_shock_wave_moby_type[1] = {0}; /* D_L03_00295A88 */

s32 napalm_bubble_goo_system[1] = {
#include "data_inc/D_L03_00295EA8.inc"
};

s32 napalm_bubble_goo_trail_system[1] = {
#include "data_inc/D_L03_00295EAC.inc"
};

MobyTypeAddress swarm_powerup_health_moby_type[1] = {0}; /* D_L03_002966A4 */

MobyTypeAddress swarm_crate_health_moby_type[1] = {0}; /* D_L03_002966A8 */

MobyTypeAddress swarm_crate_ammo_moby_type[1] = {0}; /* D_L03_002966AC */

MobyTypeAddress swarm_powerup_ammo_moby_type[1] = {0}; /* D_L03_002966B0 */

u32 swarm_manager_count[1] = {0}; /* D_L03_002966B4 */

char arena4_trash_class_name[16] = {
#include "data_inc/D_L03_002CFC10.inc"
};

f32 arena_trash_start_axis[] = {
#include "data_inc/D_L03_002CFC88.inc"
};

char crystal_ground_shard_class_name[24] = {
#include "data_inc/D_L03_002D12D8.inc"
};

char destructible_cover_class_name[24] = {
#include "data_inc/D_L03_002D1358.inc"
};

char dual_blaster_hud_class_name[16] = {
#include "data_inc/D_L03_002D13D8.inc"
};

char electro_ball_class_name[16] = {
#include "data_inc/D_L03_002D15B8.inc"
};

char electro_ball_update_profile_name[24] = {
#include "data_inc/D_L03_002D1630.inc"
};

char electroshock_wave_class_name[24] = {
#include "data_inc/D_L03_002D1648.inc"
};

char flat_shock_wave_class_name[16] = {
#include "data_inc/D_L03_002D19B0.inc"
};

char swarm_manager_class_name[16] = {
#include "data_inc/D_L03_002D3260.inc"
};

char arena4_trash_pvars_name[24] = {
#include "data_inc/D_L03_002D4180.inc"
};

/* The pieces when a shard ends. */
DEBRIS_ConfigSlot crystal_ground_shard_debris[1] = {
#include "data_inc/D_L03_002D6D80.inc"
};

/* The plane that the pieces fly from. */
Matrix crystal_ground_shard_debris_matrix[1] = {
#include "data_inc/D_L03_002D6DB8.inc"
};

char destructible_cover_pvars_name[24] = {
#include "data_inc/D_L03_002D6DF8.inc"
};

/* One for each model. */
DestructibleCoverConfig destructible_cover_configs[2] = {
#include "data_inc/D_L03_002D6E10.inc"
};

/* The large drops when a bubble bursts. */
FlingyGooConfig napalm_bubble_large_goo[1] = {
#include "data_inc/D_L03_002D77C8.inc"
};

/* The small drops when a bubble bursts. */
FlingyGooConfig napalm_bubble_small_goo[1] = {
#include "data_inc/D_L03_002D77F0.inc"
};

LWSHRAPNEL_Config hench_bits_shrapnel[1] = {
#include "data_inc/D_L04_00289D30.inc"
};

u32 jump_pad_on_color[1] = {
#include "data_inc/D_L04_0028A3B4.inc"
};

u32 jump_pad_off_color[2] = {
#include "data_inc/D_L04_0028A3B8.inc"
};

char collision_controller_class_name[24] = {
#include "data_inc/D_L04_002C6FE8.inc"
};

char guard_laser_class_name[16] = {
#include "data_inc/D_L04_002C81E0.inc"
};

char hench_bits_class_name[16] = {
#include "data_inc/D_L04_002C8258.inc"
};

char keycard_class_name[8] = {
#include "data_inc/D_L04_002C8900.inc"
};

u32 D_L04_002C97C8[2] = {0}; /* D_L04_002C97C8 */

char target_controller_class_name[24] = {
#include "data_inc/D_L04_002CA440.inc"
};

char collision_controller_pvars_name[32] = {
#include "data_inc/D_L04_002CC120.inc"
};

char guard_laser_pvars_name[16] = {
#include "data_inc/D_L04_002CCAA8.inc"
};

SecurityLaserParamsSlot guard_laser_params[1] = {
#include "data_inc/D_L04_002CD080.inc"
};

char jump_pad_pvars_name[16] = {
#include "data_inc/D_L04_002CD498.inc"
};

char keycard_pvars_name[16] = {
#include "data_inc/D_L04_002CD4B8.inc"
};

/* The color and the text number of each card. */
KeycardKind keycard_kinds[3] = {
#include "data_inc/D_L04_002CD4C8.inc"
};

char lvl02_bridge_pvars_name[24] = {
#include "data_inc/D_L04_002CD6C0.inc"
};

s32 collection_ring_total[1] = {0}; /* D_L08_001EFF7C */

char collection_ring_class_name[16] = {
#include "data_inc/D_L08_00222DC0.inc"
};

char dropship_henchbot_class_name[24] = {
#include "data_inc/D_L08_002230B0.inc"
};

char skier_laser_class_name[16] = {
#include "data_inc/D_L08_00223728.inc"
};

/* Shown when a shot of an enemy vehicle comes close. */
char vehicle_danger_hint[24] = {
#include "data_inc/D_L08_002237A0.inc"
};

/* Name hashes of the sounds. */
u32 collection_ring_sounds[2] = {
#include "data_inc/D_L08_00224388.inc"
};

/* Flight of the pieces of an expat. */
LWSHRAPNEL_Config expat_bits_shrapnel[1] = {
#include "data_inc/D_L10_0026D530.inc"
};

char expat_bits_class_name[16] = {
#include "data_inc/D_L10_002A9D98.inc"
};

char lightweight_system_class_name[24] = {
#include "data_inc/D_L10_002AAEB0.inc"
};

char sky_controller_class_name[16] = {
#include "data_inc/D_L10_002ABD70.inc"
};

u32 D_L10_002AC6E8[2] = {0}; /* D_L10_002AC6E8 */

char sky_controller_pvars_name[24] = {
#include "data_inc/D_L10_002AF8F0.inc"
};

char fan_wall_class_name[8] = {
#include "data_inc/D_L13_002997E8.inc"
};

char fan_wall_pvars_name[16] = {
#include "data_inc/D_L13_0029D950.inc"
};

s32 blade_slinger_shot_core_system[1] = {
#include "data_inc/D_L16_00275D10.inc"
};

s32 blade_slinger_shot_smoke_system[1] = {
#include "data_inc/D_L16_00275D14.inc"
};

s32 door_hinge_spark_system[1] = {
#include "data_inc/D_L16_002762B4.inc"
};

char blade_slinger_shot_class_name[24] = {
#include "data_inc/D_L16_002B2EC0.inc"
};

char door_hinge_class_name[16] = {
#include "data_inc/D_L16_002B3B88.inc"
};

GooSplashConfig blade_slinger_shot_splash[1] = {
#include "data_inc/D_L16_002B7528.inc"
};

DUST_Config blade_slinger_shot_core[1] = {
#include "data_inc/D_L16_002B7540.inc"
};

DUST_Config blade_slinger_shot_smoke[1] = {
#include "data_inc/D_L16_002B7578.inc"
};

char door_hinge_pvars_name[16] = {
#include "data_inc/D_L16_002B8A38.inc"
};

SPARK_Config door_hinge_hit_sparks[1] = {
#include "data_inc/D_L16_002B8A48.inc"
};

u32 door_hinge_sounds[2] = {
#include "data_inc/D_L16_002B8A70.inc"
};

MobyTypeAddress sticky_bomb_moby_type[1] = {0}; /* D_L17_001FA918 */

char expat_pedestrian_class_name[16] = {
#include "data_inc/D_L17_0022DF20.inc"
};

char sticky_bomb_help[16] = {
#include "data_inc/D_L17_0022E640.inc"
};

char sticky_bomb_pvars_name[16] = {
#include "data_inc/D_L17_0022F6F8.inc"
};

char expat_pedestrian_pvars_name[24] = {
#include "data_inc/D_L17_0022F878.inc"
};

char initial_camera_class_name[16] = {
#include "data_inc/D_L19_002B62A0.inc"
};

char initial_camera_pvars_name[24] = {
#include "data_inc/D_L19_002BB170.inc"
};

MobyTypeAddress gb_nav_area_moby_type[1] = {0}; /* D_L20_00206B3C */

char gb_nav_area_class_name[16] = {
#include "data_inc/D_L20_0023CA70.inc"
};

char gb_nav_area_pvars_name[16] = {
#include "data_inc/D_L20_0023DE28.inc"
};

MobyTypeInfo DestructibleCover_typeInfo[1] = {
#include "data_inc/DestructibleCover_typeInfo.inc"
};

MobyTypeInfo DisguiseProp_typeInfo[1] = {
#include "data_inc/DisguiseProp_typeInfo.inc"
};

MobyTypeInfo DoorHinge_typeInfo[1] = {
#include "data_inc/DoorHinge_typeInfo.inc"
};

MobyTypeInfo DropshipHenchbot_typeInfo[1] = {
#include "data_inc/DropshipHenchbot_typeInfo.inc"
};

MobyTypeInfo DualBlasterHUD_typeInfo[1] = {
#include "data_inc/DualBlasterHUD_typeInfo.inc"
};

MobyTypeInfo ElectroBall_typeInfo[1] = {
#include "data_inc/ElectroBall_typeInfo.inc"
};

MobyTypeInfo ElectroshockWave_typeInfo[1] = {
#include "data_inc/ElectroshockWave_typeInfo.inc"
};

MobyTypeInfo ExpatBits_typeInfo[1] = {
#include "data_inc/ExpatBits_typeInfo.inc"
};

MobyTypeInfo ExpatPedestrian_typeInfo[1] = {
#include "data_inc/ExpatPedestrian_typeInfo.inc"
};

MobyTypeInfo FanWall_typeInfo[1] = {
#include "data_inc/FanWall_typeInfo.inc"
};

MobyTypeInfo FlatShockWave_typeInfo[1] = {
#include "data_inc/FlatShockWave_typeInfo.inc"
};

MobyTypeInfo FogMoby_typeInfo[1] = {
#include "data_inc/FogMoby_typeInfo.inc"
};

MobyTypeInfo GBNavArea_typeInfo[1] = {
#include "data_inc/GBNavArea_typeInfo.inc"
};

MobyTypeInfo GenericTieForm_typeInfo[1] = {
#include "data_inc/GenericTieForm_typeInfo.inc"
};

MobyTypeInfo GuardLaser_typeInfo[1] = {
#include "data_inc/GuardLaser_typeInfo.inc"
};

MobyTypeInfo HenchBits_typeInfo[1] = {
#include "data_inc/HenchBits_typeInfo.inc"
};

MobyTypeInfo HideObject_typeInfo[1] = {
#include "data_inc/HideObject_typeInfo.inc"
};

MobyTypeInfo InitialCamera_typeInfo[1] = {
#include "data_inc/InitialCamera_typeInfo.inc"
};

MobyTypeInfo IntroMovie_typeInfo[1] = {
#include "data_inc/IntroMovie_typeInfo.inc"
};

MobyTypeInfo JumpPad_typeInfo[1] = {
#include "data_inc/JumpPad_typeInfo.inc"
};

MobyTypeInfo Keycard_typeInfo[1] = {
#include "data_inc/Keycard_typeInfo.inc"
};

MobyTypeInfo LightweightSystem_typeInfo[1] = {
#include "data_inc/LightweightSystem_typeInfo.inc"
};

MobyTypeInfo LoomBloom_typeInfo[1] = {
#include "data_inc/LoomBloom_typeInfo.inc"
};

MobyTypeInfo Lvl02Bridge_typeInfo[1] = {
#include "data_inc/Lvl02Bridge_typeInfo.inc"
};

MobyTypeInfo Mask_typeInfo[1] = {
#include "data_inc/Mask_typeInfo.inc"
};

MobyTypeInfo MatrixMoby_typeInfo[1] = {
#include "data_inc/MatrixMoby_typeInfo.inc"
};

MobyTypeInfo ModelMoby_typeInfo[1] = {
#include "data_inc/ModelMoby_typeInfo.inc"
};

MobyTypeInfo MoneyClipWeapon_typeInfo[1] = {
#include "data_inc/MoneyClipWeapon_typeInfo.inc"
};

MobyTypeInfo NapalmBubble_typeInfo[1] = {
#include "data_inc/NapalmBubble_typeInfo.inc"
};

MobyTypeInfo PhoneBooth_typeInfo[1] = {
#include "data_inc/PhoneBooth_typeInfo.inc"
};

MobyTypeInfo PlaquePopupText_typeInfo[1] = {
#include "data_inc/PlaquePopupText_typeInfo.inc"
};

MobyTypeInfo Puddle_typeInfo[1] = {
#include "data_inc/Puddle_typeInfo.inc"
};

MobyTypeInfo Region_typeInfo[1] = {
#include "data_inc/Region_typeInfo.inc"
};

MobyTypeInfo SetCamera_typeInfo[1] = {
#include "data_inc/SetCamera_typeInfo.inc"
};

MobyTypeInfo SkierLaser_typeInfo[1] = {
#include "data_inc/SkierLaser_typeInfo.inc"
};

MobyTypeInfo SkyController_typeInfo[1] = {
#include "data_inc/SkyController_typeInfo.inc"
};

MobyTypeInfo SnowmobileMine_typeInfo[1] = {
#include "data_inc/SnowmobileMine_typeInfo.inc"
};

MobyTypeInfo Spitfire_typeInfo[1] = {
#include "data_inc/Spitfire_typeInfo.inc"
};

MobyTypeInfo StartContinuePoint_typeInfo[1] = {
#include "data_inc/StartContinuePoint_typeInfo.inc"
};

MobyTypeInfo StickyBomb_typeInfo[1] = {
#include "data_inc/StickyBomb_typeInfo.inc"
};

MobyTypeInfo SwarmManager_typeInfo[1] = {
#include "data_inc/SwarmManager_typeInfo.inc"
};

MobyTypeInfo TargetController_typeInfo[1] = {
#include "data_inc/TargetController_typeInfo.inc"
};

MobyTypeInfo ThermOpticTarget_typeInfo[1] = {
#include "data_inc/ThermOpticTarget_typeInfo.inc"
};

MobyTypeInfo TriggerCollection_typeInfo[1] = {
#include "data_inc/TriggerCollection_typeInfo.inc"
};

MobyTypeInfo TripleWaveBeacon_typeInfo[1] = {
#include "data_inc/TripleWaveBeacon_typeInfo.inc"
};

MobyTypeInfo UberDoor_typeInfo[1] = {
#include "data_inc/UberDoor_typeInfo.inc"
};

VirtualEntry _vt$4Mask[6] = {
#include "data_inc/_vt$4Mask.inc"
};
