CallbackAddress experience_callback[1] = {0}; /* D_L01_00254FA4 */

CallbackAddress spawn_bolts_callback[1] = {0}; /* D_L01_00254FA8 */

/* Cleared around the preparation of the objects, and never counted. */
s32 moby_predraw_count_a[1] = {0}; /* D_L01_00254FB0 */

s32 moby_predraw_count_b[1] = {0}; /* D_L01_00254FB4 */

/* Share of the experience and of the bolts of the level for each kind of object. */
DataAddress moby_reward_shares[1] = {0}; /* D_L01_00254FC0 */

/* Row of the shares for each object type. */
DataAddress moby_reward_share_indices[1] = {0}; /* D_L01_00254FC4 */

/* Head size of the enemies; it grows and fades with the cheat. */
f32 big_head_amount_a[1] = {0}; /* D_L01_00254FC8 */

/* Head size of one character; it grows and fades with the cheat. */
f32 big_head_amount_b[1] = {0}; /* D_L01_00254FCC */

/* Head size of one character; it grows and fades with the cheat. */
f32 big_head_amount_c[1] = {0}; /* D_L01_00254FD0 */

/* Head size of one character; it grows and fades with the cheat. */
f32 big_head_amount_d[2] = {0}; /* D_L01_00254FD4 */

/* Lowers the model of one object type. */
f32 moby_height_offset_a[1] = {
#include "data_inc/D_L01_00254FDC.inc"
};

/* Lowers the model of another object type. */
f32 moby_height_offset_b[1] = {
#include "data_inc/D_L01_00254FE0.inc"
};

u8 default_animation_header_ready[4] = {0}; /* D_L01_00254FE4 */

/* Objects that have an extra color. */
u32 moby_color_count[1] = {0}; /* D_L01_0026CDC4 */

/* Objects that flash. */
u32 moby_flash_count[1] = {0}; /* D_L01_0026CDC8 */

/* Objects that have a stain. */
u32 moby_stain_count[1] = {0}; /* D_L01_0026CDCC */

DataAddress moby_color_cleanup_frame[1] = {0}; /* D_L01_0026CDD0 */

s32 moby_flash_cleanup_frame[1] = {0}; /* D_L01_0026CDD4 */

u32 moby_stain_cleanup_frame[1] = {0}; /* D_L01_0026CDD8 */

GENPAR_MobyFlameFireConfig moby_flame_default_fire[1] = {
#include "data_inc/D_L01_0026CE60.inc"
};

/* Flames that wait to be created. */
u32 moby_flame_queue_count[1] = {0}; /* D_L01_0026CEE4 */

s32 moby_glow_count[1] = {0}; /* D_L01_0026CEE8 */

s32 moby_shocked_arc_material[1] = {
#include "data_inc/D_L01_0026CEEC.inc"
};

s32 moby_shocked_spark_system[1] = {
#include "data_inc/D_L01_0026CEF0.inc"
};

/* Factor by difficulty. */
f32 enemy_projectile_speed_factors[4] = {
#include "data_inc/D_L01_00293D10.inc"
};

/* Factor by difficulty. */
f32 enemy_attack_delay_factors[4] = {
#include "data_inc/D_L01_00293D20.inc"
};

char texture_set_name_format[8] = {
#include "data_inc/D_L01_00298388.inc"
};

char moby_geom_def_allocator_name[80] = {
#include "data_inc/D_L01_00298390.inc"
};

char mesh_radius_name_message[16] = {
#include "data_inc/D_L01_00298478.inc"
};

char mesh_radius_missing_message[24] = {
#include "data_inc/D_L01_00298488.inc"
};

char moby_collection_class_name[16] = {
#include "data_inc/D_L01_002A8C08.inc"
};

char moby_collection_pvars_name[24] = {
#include "data_inc/D_L01_002AC588.inc"
};

MobyFlashParams moby_flash_quick_params[1] = {
#include "data_inc/D_L01_002AEB38.inc"
};

MobyFlashParams moby_flash_slow_params[1] = {
#include "data_inc/D_L01_002AEB48.inc"
};

u32 moby_glow_excluded_joints[2] = {
#include "data_inc/D_L01_002AEB58.inc"
};

/* Sparks that fly from the electricity. */
STREAK_ConfigSlot shocked_moby_streaks[1] = {
#include "data_inc/D_L01_002AEB60.inc"
};

ACTOR_Type moby_flame_actor_type[1] = {
#include "data_inc/D_L01_002AF308.inc"
};

ACTOR_Type moby_shocked_actor_type[1] = {
#include "data_inc/D_L01_002AF330.inc"
};

VectorSlot gun_draw_offset[1] = {0}; /* D_L01_002B89B8 */

/* Kept as the bits of three floats. */
u32 second_gun_draw_offset[3] = {0}; /* D_L01_002B89C8 */

/* Mark at the start of a moby model. */
char moby_model_mark[8] = {
#include "data_inc/D_L01_002BB228.inc"
};

s32 moby_bone_glow_system[1] = {
#include "data_inc/D_L03_002972FC.inc"
};

GENPAR_MobyBoneGlowConfig moby_bone_glow_default_particles[1] = {
#include "data_inc/D_L03_00297300.inc"
};

s32 moby_poison_smoke_system[1] = {
#include "data_inc/D_L03_00297460.inc"
};

SmokeConfig moby_poison_smoke[1] = {
#include "data_inc/D_L03_002D8DB8.inc"
};

ACTOR_Type moby_bone_glow_actor_type[1] = {
#include "data_inc/D_L03_002DA018.inc"
};

ACTOR_Type moby_poison_actor_type[1] = {
#include "data_inc/D_L03_002DA068.inc"
};

char moby_group_class_name[16] = {
#include "data_inc/D_L04_002C9280.inc"
};

char moby_spawner_class_name[16] = {
#include "data_inc/D_L04_002C92F8.inc"
};

char moby_group_pvars_name[16] = {
#include "data_inc/D_L04_002CD6F8.inc"
};

char moby_spawner_pvars_name[24] = {
#include "data_inc/D_L04_002CDE80.inc"
};

DUST_Config moby_bone_flame_fire_config[1] = {
#include "data_inc/D_L07_0029AFE0.inc"
};

DUST_Config moby_bone_flame_smoke_config[1] = {
#include "data_inc/D_L07_0029B018.inc"
};

DUST_Config moby_bone_flame_highlight_config[1] = {
#include "data_inc/D_L07_0029B050.inc"
};

MobyFlashParams G_MobyFlash_DefaultParams[1] = {
#include "data_inc/G_MobyFlash_DefaultParams.inc"
};

MobyGlowParams G_MobyGlow_DefaultParams[1] = {
#include "data_inc/G_MobyGlow_DefaultParams.inc"
};

MobyFlameEffect G_mobyFlameDefaultEffect[1] = {
#include "data_inc/G_mobyFlameDefaultEffect.inc"
};

MobyTypeInfo MobyCollection_typeInfo[1] = {
#include "data_inc/MobyCollection_typeInfo.inc"
};

MobyTypeInfo MobyGroup_typeInfo[1] = {
#include "data_inc/MobyGroup_typeInfo.inc"
};

MobyTypeInfo MobySpawner_typeInfo[1] = {
#include "data_inc/MobySpawner_typeInfo.inc"
};

VirtualEntry _vt$10MobyPoison[6] = {
#include "data_inc/_vt$10MobyPoison.inc"
};

VirtualEntry _vt$11MobyShocked[6] = {
#include "data_inc/_vt$11MobyShocked.inc"
};

VirtualEntry _vt$12MobyBoneGlow[6] = {
#include "data_inc/_vt$12MobyBoneGlow.inc"
};

VirtualEntry _vt$12MobyGlowType[7] = {
#include "data_inc/_vt$12MobyGlowType.inc"
};

VirtualEntry _vt$13MobyBoneFlame[6] = {
#include "data_inc/_vt$13MobyBoneFlame.inc"
};

VirtualEntry _vt$13MobyFlameType[7] = {
#include "data_inc/_vt$13MobyFlameType.inc"
};

VirtualEntry _vt$14MobyPoisonType[7] = {
#include "data_inc/_vt$14MobyPoisonType.inc"
};

VirtualEntry _vt$15MobyShockedType[7] = {
#include "data_inc/_vt$15MobyShockedType.inc"
};

VirtualEntry _vt$16MobyBoneGlowType[7] = {
#include "data_inc/_vt$16MobyBoneGlowType.inc"
};

VirtualEntry _vt$23MobyColorAndFlashEffect[7] = {
#include "data_inc/_vt$23MobyColorAndFlashEffect.inc"
};

VirtualEntry _vt$8MobyGlow[6] = {
#include "data_inc/_vt$8MobyGlow.inc"
};

VirtualEntry _vt$9MobyFlame[6] = {
#include "data_inc/_vt$9MobyFlame.inc"
};

/* Set while the objects are made for the first time. */
u8 g_moby_firstInit[1] = {
#include "data_inc/g_moby_firstInit.inc"
};

DataAddress g_moby_postUpdateCB[1] = {0}; /* g_moby_postUpdateCB */

DataAddress g_moby_postUpdateMoby[1] = {0}; /* g_moby_postUpdateMoby */

/* Set while the objects are made again by a reset. */
u8 g_moby_resetInit[3] = {0}; /* g_moby_resetInit */

u32 g_moby_shadowedInstanceCount[1] = {0}; /* g_moby_shadowedInstanceCount */

DataAddress g_moby_spawnBoltsCB[1] = {0}; /* g_moby_spawnBoltsCB */
