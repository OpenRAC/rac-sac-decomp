MobyTypeInfo AmoeboidSmall_typeInfo[1] = {
#include "data_inc/AmoeboidSmall_typeInfo.inc"
};

s32 small_amoeboid_streak_system[1] = {
#include "data_inc/D_L16_00275C60.inc"
};

/* Bytes that the states of a small amoeboid keep between two frames. */
s32 small_amoeboid_state_data_size[1] = {0}; /* D_L16_00275C64 */

/* What a small amoeboid sees and hears. */
Alert_Config small_amoeboid_alert[1] = {
#include "data_inc/D_L16_00275C68.inc"
};

FlingyGoo_SphereSectionEmitter small_amoeboid_goo_source[1] = {
#include "data_inc/D_L16_00275C98.inc"
};

s32 small_amoeboid_goo_system[1] = {
#include "data_inc/D_L16_00275CB8.inc"
};

s32 small_amoeboid_bubble_system[1] = {
#include "data_inc/D_L16_00275CBC.inc"
};

char amoeboid_small_class_name[16] = {
#include "data_inc/D_L16_002B2D50.inc"
};

char amoeboid_small_pvars_name[24] = {
#include "data_inc/D_L16_002B6F00.inc"
};

STREAK_ConfigSlot small_amoeboid_spew_trail[1] = {
#include "data_inc/D_L16_002B7230.inc"
};

STREAK_ConfigSlot small_amoeboid_spew_streaks[1] = {
#include "data_inc/D_L16_002B7260.inc"
};

/* Time between two attacks, by difficulty. */
f32 small_amoeboid_melee_cooldowns[4] = {
#include "data_inc/D_L16_002B7290.inc"
};

NavigateParams small_amoeboid_navigation[1] = {
#include "data_inc/D_L16_002B72A0.inc"
};

PathFollowParams small_amoeboid_path_follow[1] = {
#include "data_inc/D_L16_002B72D0.inc"
};

ConditionalMeleeConfig small_amoeboid_melee[1] = {
#include "data_inc/D_L16_002B72E0.inc"
};

BasicGetHitConfig small_amoeboid_light_hit[1] = {
#include "data_inc/D_L16_002B7308.inc"
};

BasicGetHitConfig small_amoeboid_heavy_hit[1] = {
#include "data_inc/D_L16_002B7320.inc"
};

BasicGetHitConfig small_amoeboid_death[1] = {
#include "data_inc/D_L16_002B7338.inc"
};

PlayAnimTurnConfig small_amoeboid_play_animation[1] = {
#include "data_inc/D_L16_002B7350.inc"
};

TangleVineTrapConfig small_amoeboid_vine_trap[1] = {0}; /* D_L16_002B7368 */

AmoeboidSuspiciousConfig small_amoeboid_suspicious[1] = {
#include "data_inc/D_L16_002B7370.inc"
};

BasicChaseConfigSlot small_amoeboid_kamikaze[1] = {
#include "data_inc/D_L16_002B7380.inc"
};

AmoeboidSuspendedConfig small_amoeboid_suspended[1] = {
#include "data_inc/D_L16_002B73A0.inc"
};

/* Speed of the push of a light hit. */
f32 small_amoeboid_flinch_speed[1] = {
#include "data_inc/D_L16_002B73B8.inc"
};

/* Speed of the push of a heavy hit. */
f32 small_amoeboid_knockback_speed[1] = {
#include "data_inc/D_L16_002B73BC.inc"
};

f32 small_amoeboid_death_speed[2] = {
#include "data_inc/D_L16_002B73C0.inc"
};

/* Splash of a small amoeboid that splits off. */
GooSplashConfig small_amoeboid_bud_splash[1] = {
#include "data_inc/D_L16_002B73C8.inc"
};

/* Splash of a burning small amoeboid that splits off. */
GooSplashConfig small_amoeboid_bud_fire_splash[1] = {
#include "data_inc/D_L16_002B73E0.inc"
};

/* Splash of a plain small amoeboid. */
GooSplashConfig small_amoeboid_burst_splash[1] = {
#include "data_inc/D_L16_002B73F8.inc"
};

/* Splash of a burning small amoeboid. */
GooSplashConfig small_amoeboid_fire_splash[1] = {
#include "data_inc/D_L16_002B7410.inc"
};

HypnotizedConfig small_amoeboid_hypnotized[1] = {
#include "data_inc/D_L16_002B7428.inc"
};

RewardInfo amoeboid_small_reward_info[1] = {
#include "data_inc/D_L16_002B7440.inc"
};

KnucklesKnockbackConfig small_amoeboid_knuckles_knockback[1] = {
#include "data_inc/D_L16_002B7450.inc"
};

/* Where a cuff link bomb sticks to a small amoeboid. */
CuffLinkBombConfig small_amoeboid_cuff_link_bomb[1] = {
#include "data_inc/D_L16_002B7478.inc"
};

FlingyGooConfig small_amoeboid_goo[1] = {
#include "data_inc/D_L16_002B7498.inc"
};

/* Speeds of the throw, by strength of the hit. */
f32 small_amoeboid_knuckles_speeds[4] = {
#include "data_inc/D_L16_002BB580.inc"
};

/* Heights of the throw, by strength of the hit. */
f32 small_amoeboid_knuckles_heights[4] = {
#include "data_inc/D_L16_002BB590.inc"
};

VirtualEntry _vt$18AmoeboidSmall_Path[17] = {
#include "data_inc/_vt$18AmoeboidSmall_Path.inc"
};

VirtualEntry _vt$19AmoeboidSmall_Death[17] = {
#include "data_inc/_vt$19AmoeboidSmall_Death.inc"
};

VirtualEntry _vt$19AmoeboidSmall_Melee[17] = {
#include "data_inc/_vt$19AmoeboidSmall_Melee.inc"
};

VirtualEntry _vt$20AmoeboidSmall_Budded[17] = {
#include "data_inc/_vt$20AmoeboidSmall_Budded.inc"
};

VirtualEntry _vt$20AmoeboidSmall_Spewed[17] = {
#include "data_inc/_vt$20AmoeboidSmall_Spewed.inc"
};

VirtualEntry _vt$22AmoeboidSmall_Kamikaze[16] = {
#include "data_inc/_vt$22AmoeboidSmall_Kamikaze.inc"
};

VirtualEntry _vt$23AmoeboidSmall_Suspended[16] = {
#include "data_inc/_vt$23AmoeboidSmall_Suspended.inc"
};

VirtualEntry _vt$24AmoeboidSmall_Suspicious[16] = {
#include "data_inc/_vt$24AmoeboidSmall_Suspicious.inc"
};

VirtualEntry _vt$29AmoeboidSmall_MoveToAttackPos[16] = {
#include "data_inc/_vt$29AmoeboidSmall_MoveToAttackPos.inc"
};

VirtualEntry _vt$31AmoeboidSmall_KnucklesKnockback[17] = {
#include "data_inc/_vt$31AmoeboidSmall_KnucklesKnockback.inc"
};
