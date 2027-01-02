u32 night_watchman_cone_vertex_count[1] = {0}; /* D_L01_0026C6E8 */

/* Mesh of the light cone of a mobile watchman. */
DataAddress night_watchman_cone_vertices[1] = {0}; /* D_L01_0026C6EC */

FlashlightParams night_watchman_flashlight[1] = {
#include "data_inc/D_L01_0026C6F0.inc"
};

/* Height of the cone of light above the floor spot. */
f32 night_watchman_cone_lift[1] = {
#include "data_inc/D_L01_0026C70C.inc"
};

f32 night_watchman_cone_strength[1] = {
#include "data_inc/D_L01_0026C710.inc"
};

f32 night_watchman_cone_radius[1] = {
#include "data_inc/D_L01_0026C714.inc"
};

char night_watchman_mobile_class_name[24] = {
#include "data_inc/D_L01_002A8E20.inc"
};

char night_watchman_mobile_pvars_name[32] = {
#include "data_inc/D_L01_002AC430.inc"
};

/* Added to the place of the flashlight in the hand. */
VectorSlot night_watchman_mobile_flashlight_offset[1] = {
#include "data_inc/D_L01_002AD468.inc"
};

/* Texture scale of the light cone. */
Vec2 night_watchman_mobile_light_scale[1] = {
#include "data_inc/D_L01_002AD478.inc"
};

Alert_Config night_watchman_mobile_alert[1] = {
#include "data_inc/D_L01_002AD480.inc"
};

/* Alert settings of a watchman that sees farther. */
Alert_Config night_watchman_mobile_far_sighted_alert[1] = {
#include "data_inc/D_L01_002AD4B0.inc"
};

AlertIdleConfig night_watchman_mobile_idle[1] = {
#include "data_inc/D_L01_002AD4E0.inc"
};

AlertIdleConfig night_watchman_mobile_first_visit_idle[1] = {
#include "data_inc/D_L01_002AD4E8.inc"
};

IdleSearchConfig night_watchman_mobile_search[1] = {
#include "data_inc/D_L01_002AD4F0.inc"
};

IdleSearchConfig night_watchman_mobile_first_visit_search[1] = {
#include "data_inc/D_L01_002AD508.inc"
};

TangleVineTrapConfig night_watchman_mobile_vine_trap[1] = {0}; /* D_L01_002AD520 */

EnemyPatrolConfig night_watchman_mobile_patrol[1] = {
#include "data_inc/D_L01_002AD528.inc"
};

EnemyPatrolConfig night_watchman_mobile_first_visit_patrol[1] = {
#include "data_inc/D_L01_002AD548.inc"
};

NavigateParams night_watchman_mobile_walk_navigation[1] = {
#include "data_inc/D_L01_002AD568.inc"
};

AlertSuspiciousConfig night_watchman_mobile_suspicious[1] = {
#include "data_inc/D_L01_002AD598.inc"
};

AlertDefensiveConfig night_watchman_mobile_defensive[1] = {
#include "data_inc/D_L01_002AD5B0.inc"
};

ReallyBasicGetHitConfig night_watchman_mobile_get_hit[1] = {
#include "data_inc/D_L01_002AD5C0.inc"
};

StateAnimation night_watchman_mobile_death[1] = {
#include "data_inc/D_L01_002AD5D0.inc"
};

EnemyTakeDownConfig night_watchman_mobile_take_down[1] = {
#include "data_inc/D_L01_002AD5D8.inc"
};

MoveToValidFirePosConfig night_watchman_mobile_move_to_fire_position[1] = {
#include "data_inc/D_L01_002AD5E8.inc"
};

StateAnimation night_watchman_mobile_attack_wait[1] = {0}; /* D_L01_002AD600 */

FireProjectileLOSConfig night_watchman_mobile_fire[1] = {
#include "data_inc/D_L01_002AD608.inc"
};

BackAwayConfig night_watchman_mobile_back_away[1] = {
#include "data_inc/D_L01_002AD650.inc"
};

ConditionalMeleeConfig night_watchman_mobile_melee[1] = {
#include "data_inc/D_L01_002AD660.inc"
};

BasicChaseConfigSlot night_watchman_mobile_chase[1] = {
#include "data_inc/D_L01_002AD688.inc"
};

StateAnimation night_watchman_mobile_controller_wait[1] = {
#include "data_inc/D_L01_002AD6A8.inc"
};

AlertNoticeConfig night_watchman_mobile_notice[1] = {
#include "data_inc/D_L01_002AD6B0.inc"
};

/* Where a cuff link bomb sticks to the watchman. */
CuffLinkBombConfig night_watchman_mobile_cuff_link_bomb[1] = {
#include "data_inc/D_L01_002AD6C0.inc"
};

RewardInfo night_watchman_mobile_reward_info[1] = {
#include "data_inc/D_L01_002AD6F8.inc"
};

HypnotizedConfig night_watchman_mobile_hypnotized[1] = {
#include "data_inc/D_L01_002AD708.inc"
};

KnucklesKnockbackConfig night_watchman_mobile_knuckles_knockback[1] = {
#include "data_inc/D_L01_002AD720.inc"
};

NavigateParams night_watchman_mobile_run_navigation[1] = {
#include "data_inc/D_L01_002AF198.inc"
};

f32 night_watchman_mobile_shot_times[2] = {
#include "data_inc/D_L01_002AF1C8.inc"
};

/* Speed by strength of the hit. */
f32 night_watchman_mobile_knockback_speeds[4] = {
#include "data_inc/D_L01_002AF1D0.inc"
};

/* Height by strength of the hit. */
f32 night_watchman_mobile_knockback_heights[4] = {
#include "data_inc/D_L01_002AF1E0.inc"
};

MobyTypeInfo NightWatchmanMobile_typeInfo[1] = {
#include "data_inc/NightWatchmanMobile_typeInfo.inc"
};
