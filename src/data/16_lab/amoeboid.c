MobyTypeInfo AmoeboidAggroer_typeInfo[1] = {
#include "data_inc/AmoeboidAggroer_typeInfo.inc"
};

MobyTypeInfo AmoeboidDummy_typeInfo[1] = {
#include "data_inc/AmoeboidDummy_typeInfo.inc"
};

MobyTypeInfo AmoeboidSludgeSpawner_typeInfo[1] = {
#include "data_inc/AmoeboidSludgeSpawner_typeInfo.inc"
};

MobyTypeInfo AmoeboidTubes_typeInfo[1] = {
#include "data_inc/AmoeboidTubes_typeInfo.inc"
};

MobyTypeInfo Amoeboid_typeInfo[1] = {
#include "data_inc/Amoeboid_typeInfo.inc"
};

/* Bytes that the states of an amoeboid keep between two frames. */
s32 amoeboid_state_data_size[1] = {0}; /* D_L16_00275C04 */

/* What an amoeboid sees and hears. */
Alert_Config amoeboid_alert[1] = {
#include "data_inc/D_L16_00275C08.inc"
};

FlingyGoo_SphereSectionEmitter amoeboid_goo_source[1] = {
#include "data_inc/D_L16_00275C38.inc"
};

s32 amoeboid_goo_system[1] = {
#include "data_inc/D_L16_00275C58.inc"
};

s32 amoeboid_bubble_system[1] = {
#include "data_inc/D_L16_00275C5C.inc"
};

char amoeboid_class_name[16] = {
#include "data_inc/D_L16_002B2B50.inc"
};

/* Help when a burning amoeboid bursts. */
char amoeboid_explosion_text[24] = {
#include "data_inc/D_L16_002B2BC8.inc"
};

char amoeboid_aggroer_class_name[16] = {
#include "data_inc/D_L16_002B2BE0.inc"
};

char amoeboid_dummy_class_name[16] = {
#include "data_inc/D_L16_002B2C58.inc"
};

char amoeboid_sludge_spawner_class_name[24] = {
#include "data_inc/D_L16_002B2CD0.inc"
};

char amoeboid_tubes_class_name[16] = {
#include "data_inc/D_L16_002B2DC8.inc"
};

char amoeboid_pvars_name[16] = {
#include "data_inc/D_L16_002B6EF0.inc"
};

/* Time between two bites, by difficulty. */
f32 amoeboid_bite_cooldowns[4] = {
#include "data_inc/D_L16_002B6F50.inc"
};

/* Place from which the line of sight is tested. */
VectorSlot amoeboid_spew_sight_offset[1] = {
#include "data_inc/D_L16_002B6F60.inc"
};

NavigateParams amoeboid_navigation[1] = {
#include "data_inc/D_L16_002B6F70.inc"
};

PathFollowParams amoeboid_path_follow[1] = {
#include "data_inc/D_L16_002B6FA0.inc"
};

BasicGetHitConfig amoeboid_light_hit[1] = {
#include "data_inc/D_L16_002B6FB0.inc"
};

BasicGetHitConfig amoeboid_heavy_hit[1] = {
#include "data_inc/D_L16_002B6FC8.inc"
};

BasicGetHitConfig amoeboid_death[1] = {
#include "data_inc/D_L16_002B6FE0.inc"
};

PlayAnimTurnConfig amoeboid_play_animation[1] = {
#include "data_inc/D_L16_002B6FF8.inc"
};

FireProjectileWithTurnConfig amoeboid_spew_baby[1] = {
#include "data_inc/D_L16_002B7010.inc"
};

/* Where the small amoeboids come out. */
VectorSlot amoeboid_spew_offset[1] = {
#include "data_inc/D_L16_002B7060.inc"
};

ConditionalMeleeConfig amoeboid_bite[1] = {
#include "data_inc/D_L16_002B7070.inc"
};

BackAwayConfig amoeboid_retreat[1] = {
#include "data_inc/D_L16_002B7098.inc"
};

TangleVineTrapConfig amoeboid_vine_trap[1] = {0}; /* D_L16_002B70A8 */

AmoeboidSuspiciousConfig amoeboid_suspicious[1] = {
#include "data_inc/D_L16_002B70B0.inc"
};

/* Splash of a plain amoeboid. */
GooSplashConfig amoeboid_burst_splash[1] = {
#include "data_inc/D_L16_002B70C0.inc"
};

/* Splash of a burning amoeboid. */
GooSplashConfig amoeboid_fire_splash[1] = {
#include "data_inc/D_L16_002B70D8.inc"
};

AmoeboidSuspendedConfig amoeboid_suspended[1] = {
#include "data_inc/D_L16_002B70F0.inc"
};

/* Speed of the push of a light hit. */
f32 amoeboid_flinch_speed[1] = {
#include "data_inc/D_L16_002B7108.inc"
};

/* Speed of the push of a heavy hit. */
f32 amoeboid_knockback_speed[1] = {
#include "data_inc/D_L16_002B710C.inc"
};

f32 amoeboid_death_speed[2] = {
#include "data_inc/D_L16_002B7110.inc"
};

HypnotizedConfig amoeboid_hypnotized[1] = {
#include "data_inc/D_L16_002B7118.inc"
};

/* Where a cuff link bomb sticks to an amoeboid. */
CuffLinkBombConfig amoeboid_cuff_link_bomb[1] = {
#include "data_inc/D_L16_002B7130.inc"
};

KnucklesKnockbackConfig amoeboid_knuckles_knockback[1] = {
#include "data_inc/D_L16_002B7150.inc"
};

RewardInfo amoeboid_reward_info[1] = {
#include "data_inc/D_L16_002B7178.inc"
};

FlingyGooConfig amoeboid_goo[1] = {
#include "data_inc/D_L16_002B7188.inc"
};

char amoeboid_aggroer_pvars_name[24] = {
#include "data_inc/D_L16_002B71B0.inc"
};

PathFollowParams amoeboid_dummy_path_follow[1] = {
#include "data_inc/D_L16_002B71C8.inc"
};

GooSplashConfig amoeboid_dummy_splash[1] = {
#include "data_inc/D_L16_002B71D8.inc"
};

char amoeboid_sludge_spawner_pvars_name[32] = {
#include "data_inc/D_L16_002B71F0.inc"
};

char amoeboid_tubes_pvars_name[24] = {
#include "data_inc/D_L16_002B74C0.inc"
};

/* Height at which the small amoeboids leave the tubes. */
VectorSlot amoeboid_tubes_bud_offset[1] = {
#include "data_inc/D_L16_002B74D8.inc"
};

/* Splash of plain tubes. */
GooSplashConfig amoeboid_tubes_splash[1] = {
#include "data_inc/D_L16_002B74E8.inc"
};

/* Splash of tubes with burning amoeboids. */
GooSplashConfig amoeboid_tubes_fire_splash[1] = {
#include "data_inc/D_L16_002B7500.inc"
};

f32 amoeboid_spew_baby_times[2] = {
#include "data_inc/D_L16_002BB558.inc"
};

/* Speeds of the throw, by strength of the hit. */
f32 amoeboid_knuckles_speeds[4] = {
#include "data_inc/D_L16_002BB560.inc"
};

/* Heights of the throw, by strength of the hit. */
f32 amoeboid_knuckles_heights[4] = {
#include "data_inc/D_L16_002BB570.inc"
};

VirtualEntry _vt$13Amoeboid_Bite[17] = {
#include "data_inc/_vt$13Amoeboid_Bite.inc"
};

VirtualEntry _vt$13Amoeboid_Path[17] = {
#include "data_inc/_vt$13Amoeboid_Path.inc"
};

VirtualEntry _vt$13Amoeboid_Roar[16] = {
#include "data_inc/_vt$13Amoeboid_Roar.inc"
};

VirtualEntry _vt$14Amoeboid_Death[17] = {
#include "data_inc/_vt$14Amoeboid_Death.inc"
};

VirtualEntry _vt$15AmoeboidContent[7] = {
#include "data_inc/_vt$15AmoeboidContent.inc"
};

VirtualEntry _vt$15Amoeboid_Pursue[16] = {
#include "data_inc/_vt$15Amoeboid_Pursue.inc"
};

VirtualEntry _vt$16Amoeboid_Retreat[16] = {
#include "data_inc/_vt$16Amoeboid_Retreat.inc"
};

VirtualEntry _vt$17Amoeboid_SpewBaby[20] = {
#include "data_inc/_vt$17Amoeboid_SpewBaby.inc"
};

VirtualEntry _vt$18Amoeboid_Suspended[16] = {
#include "data_inc/_vt$18Amoeboid_Suspended.inc"
};

VirtualEntry _vt$19Amoeboid_Suspicious[16] = {
#include "data_inc/_vt$19Amoeboid_Suspicious.inc"
};

VirtualEntry _vt$20AmoeboidSmallContent[8] = {
#include "data_inc/_vt$20AmoeboidSmallContent.inc"
};

VirtualEntry _vt$22Amoeboid_MoveToFirePos[16] = {
#include "data_inc/_vt$22Amoeboid_MoveToFirePos.inc"
};

VirtualEntry _vt$26Amoeboid_KnucklesKnockback[17] = {
#include "data_inc/_vt$26Amoeboid_KnucklesKnockback.inc"
};
