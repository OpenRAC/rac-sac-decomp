s32 robot_ninja_smoke_spiral_system[1] = {
#include "data_inc/D_L04_0028AB84.inc"
};

/* The largest data of a state. */
s32 robot_ninja_state_data_size[2] = {0}; /* D_L04_0028AB88 */

/* How he walks on patrol. */
NavigateParams robot_ninja_patrol_navigation[1] = {
#include "data_inc/D_L04_0028AB90.inc"
};

char robot_ninja_class_name[16] = {
#include "data_inc/D_L04_002C9A08.inc"
};

char robot_ninja_pvars_name[16] = {
#include "data_inc/D_L04_002CD3C0.inc"
};

/* By the strength of the damage; the last one is for the blow that kills. */
f32 robot_ninja_hit_speeds[4] = {
#include "data_inc/D_L04_002CE208.inc"
};

/* By the strength of the damage; the last one is for the blow that kills. */
f32 robot_ninja_hit_heights[4] = {
#include "data_inc/D_L04_002CE218.inc"
};

NinjaSmokeSpiralConfig robot_ninja_smoke_spiral[1] = {
#include "data_inc/D_L04_002CE228.inc"
};

/* What he sees and hears. */
Alert_Config robot_ninja_alert[1] = {
#include "data_inc/D_L04_002CE2C8.inc"
};

AlertIdleConfig robot_ninja_alert_idle[1] = {
#include "data_inc/D_L04_002CE2F8.inc"
};

EnemyPatrolConfig robot_ninja_patrol[1] = {
#include "data_inc/D_L04_002CE300.inc"
};

BasicMeleeConfig robot_ninja_attack[1] = {
#include "data_inc/D_L04_002CE320.inc"
};

BasicPlayAnimConfig robot_ninja_vanish[1] = {
#include "data_inc/D_L04_002CE358.inc"
};

BasicPlayAnimConfig robot_ninja_appear[1] = {
#include "data_inc/D_L04_002CE370.inc"
};

AlertSuspiciousConfig robot_ninja_suspicious[1] = {
#include "data_inc/D_L04_002CE388.inc"
};

BasicNavWanderConfig robot_ninja_wander[1] = {
#include "data_inc/D_L04_002CE3A0.inc"
};

BasicGetHitConfig robot_ninja_get_hit[1] = {
#include "data_inc/D_L04_002CE3C0.inc"
};

BasicGetHitConfig robot_ninja_death[1] = {
#include "data_inc/D_L04_002CE3D8.inc"
};

TangleVineTrapConfig robot_ninja_vine_trap[1] = {
#include "data_inc/D_L04_002CE3F0.inc"
};

RewardInfo robot_ninja_reward_info[1] = {
#include "data_inc/D_L04_002CE3F8.inc"
};

AlertIdleConfig robot_ninja_sleep[1] = {
#include "data_inc/D_L04_002CE408.inc"
};

EnemyTakeDownConfig robot_ninja_take_down[1] = {
#include "data_inc/D_L04_002CE458.inc"
};

HypnotizedConfig robot_ninja_hypnotized[1] = {
#include "data_inc/D_L04_002CE468.inc"
};

BasicKnockbackConfig robot_ninja_knockback[1] = {
#include "data_inc/D_L04_002CE480.inc"
};

/* Knockback speed for each damage strength. */
f32 robot_ninja_big_knockback_speeds[4] = {
#include "data_inc/D_L04_002CFBF0.inc"
};

/* Knockback height for each damage strength. */
f32 robot_ninja_big_knockback_heights[4] = {
#include "data_inc/D_L04_002CFC00.inc"
};

/* Where a cuff link bomb sticks to the robot ninja. */
CuffLinkBombConfig robot_ninja_cuff_link_bomb[1] = {
#include "data_inc/D_L04_002CFC78.inc"
};

MobyTypeInfo RobotNinja_typeInfo[1] = {
#include "data_inc/RobotNinja_typeInfo.inc"
};
