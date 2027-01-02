MobyTypeInfo BoltThief_typeInfo[1] = {
#include "data_inc/BoltThief_typeInfo.inc"
};

VectorSlot bee_mine_glove_reticle_offset[1] = {
#include "data_inc/D_L03_002D65A8.inc"
};

/* Bytes that the states of a bolt thief keep between two frames. */
s32 bolt_thief_state_data_size[1] = {0}; /* D_L16_00275DC4 */

s32 bolt_thief_bomb_streak_system[2] = {
#include "data_inc/D_L16_00275DC8.inc"
};

STREAK_Config bolt_bomb_charge_sparks[1] = {
#include "data_inc/D_L16_00275DD0.inc"
};

char bolt_thief_class_name[16] = {
#include "data_inc/D_L16_002B3068.inc"
};

char bolt_thief_pvars_name[16] = {
#include "data_inc/D_L16_002B7518.inc"
};

/* Mouth of the gun that shoots first, in the space of its bone. */
VectorSlot bolt_thief_first_muzzle_offset[1] = {
#include "data_inc/D_L16_002B76F0.inc"
};

VectorSlot bolt_thief_attack_offset[1] = {
#include "data_inc/D_L16_002B7700.inc"
};

/* Mouth of the right suction beam. */
VectorSlot bolt_thief_right_nozzle_offset[1] = {
#include "data_inc/D_L16_002B7710.inc"
};

VectorSlot bolt_thief_left_nozzle_offset[1] = {
#include "data_inc/D_L16_002B7720.inc"
};

VectorSlot bolt_thief_right_suction_reach[1] = {
#include "data_inc/D_L16_002B7730.inc"
};

VectorSlot bolt_thief_left_suction_reach[1] = {
#include "data_inc/D_L16_002B7740.inc"
};

/* Glow of the form with a single antenna. */
VectorSlot bolt_thief_antenna_tip_offset[1] = {
#include "data_inc/D_L16_002B7750.inc"
};

VectorSlot bolt_thief_left_antenna_tip_offset[1] = {
#include "data_inc/D_L16_002B7760.inc"
};

VectorSlot bolt_thief_right_antenna_tip_offset[1] = {
#include "data_inc/D_L16_002B7770.inc"
};

/* Colors of the antenna glow, indexed by the alert level. */
u32 bolt_thief_antenna_colors[4] = {
#include "data_inc/D_L16_002B7780.inc"
};

TangleVineTrapConfig bolt_thief_vine_trap[1] = {0}; /* D_L16_002B7790 */

HypnotizedConfig bolt_thief_hypnotized[1] = {
#include "data_inc/D_L16_002B7798.inc"
};

CuffLinkBombConfig bolt_thief_cuff_link_bomb[1] = {
#include "data_inc/D_L16_002B77B0.inc"
};

/* Movement, turning and speed of the walk of the patrol, the respawn and the return home. */
NavigateParams bolt_thief_walk_navigation[1] = {
#include "data_inc/D_L16_002B77D0.inc"
};

/* Movement and turning while it goes for loot or takes a position to fire. */
NavigateParams bolt_thief_run_navigation[1] = {
#include "data_inc/D_L16_002B7800.inc"
};

NavigateParams bolt_thief_strafe_navigation[1] = {
#include "data_inc/D_L16_002B7830.inc"
};

AlertSuspiciousConfig bolt_thief_suspicious[1] = {
#include "data_inc/D_L16_002B7860.inc"
};

AlertDefensiveConfig bolt_thief_defensive[1] = {
#include "data_inc/D_L16_002B7878.inc"
};

PlayAnimTurnConfig bolt_thief_idle[1] = {
#include "data_inc/D_L16_002B7888.inc"
};

PlayAnimTurnConfig bolt_thief_alert_config[1] = {
#include "data_inc/D_L16_002B78A0.inc"
};

PlayAnimTurnConfig bolt_thief_suck_face[1] = {
#include "data_inc/D_L16_002B78B8.inc"
};

PlayAnimTurnConfig bolt_thief_look_around[1] = {
#include "data_inc/D_L16_002B78D0.inc"
};

FireProjectileWithTurnConfig bolt_thief_fire[1] = {
#include "data_inc/D_L16_002B78E8.inc"
};

/* Place of the glow of a charging bomb on the bone that holds it. */
VectorSlot bolt_thief_bomb_charge_offset[1] = {
#include "data_inc/D_L16_002B7938.inc"
};

ReallyBasicGetHitConfig bolt_thief_hard_get_hit[1] = {
#include "data_inc/D_L16_002B7948.inc"
};

ReallyBasicGetHitConfig bolt_thief_get_hit[1] = {
#include "data_inc/D_L16_002B7958.inc"
};

BasicKnockbackConfig bolt_thief_knockback[1] = {
#include "data_inc/D_L16_002B7968.inc"
};

/* Animation of the death of the bolt thief. */
u32 bolt_thief_death_config[2] = {
#include "data_inc/D_L16_002B79A0.inc"
};

KnucklesKnockbackConfig bolt_thief_knuckles_knockback[1] = {
#include "data_inc/D_L16_002B79A8.inc"
};

EnemyTakeDownConfig bolt_thief_take_down[1] = {
#include "data_inc/D_L16_002B79D0.inc"
};

Alert_Config bolt_thief_alert[1] = {
#include "data_inc/D_L16_002B79E0.inc"
};

u32 bolt_thief_sound_id[2] = {
#include "data_inc/D_L16_002B7A10.inc"
};

/* Sound of the other forms, which use another bank. */
u32 bolt_thief_alternate_sound_id[2] = {
#include "data_inc/D_L16_002B7A18.inc"
};

RewardInfo bolt_thief_reward_info[3] = {
#include "data_inc/D_L16_002B7A20.inc"
};

/* Accuracy gained by a hit, indexed by the attack. */
f32 bolt_thief_accuracy_steps[2] = {
#include "data_inc/D_L16_002B7A50.inc"
};

JumpDownConfig bolt_thief_jump_tuning[1] = {
#include "data_inc/D_L16_002B7A58.inc"
};

f32 bolt_thief_shot_times[2] = {
#include "data_inc/D_L16_002BB5A0.inc"
};

/* Knockback speeds, indexed by the strength of the damage. */
f32 bolt_thief_knockback_speeds[4] = {
#include "data_inc/D_L16_002BB5A8.inc"
};

/* Knockback heights, indexed by the strength of the damage. */
f32 bolt_thief_knockback_heights[4] = {
#include "data_inc/D_L16_002BB5B8.inc"
};

/* Knockback speeds of the knuckles, indexed by the strength of the damage. */
f32 bolt_thief_knuckles_speeds[4] = {
#include "data_inc/D_L16_002BB5C8.inc"
};

/* Knockback heights of the knuckles, indexed by the strength of the damage. */
f32 bolt_thief_knuckles_heights[4] = {
#include "data_inc/D_L16_002BB5D8.inc"
};

VirtualEntry _vt$14BoltThief_Idle[16] = {
#include "data_inc/_vt$14BoltThief_Idle.inc"
};

VirtualEntry _vt$15BoltThief_Alert[16] = {
#include "data_inc/_vt$15BoltThief_Alert.inc"
};

VirtualEntry _vt$15BoltThief_Death[16] = {
#include "data_inc/_vt$15BoltThief_Death.inc"
};

VirtualEntry _vt$15BoltThief_Laugh[16] = {
#include "data_inc/_vt$15BoltThief_Laugh.inc"
};

VirtualEntry _vt$16BoltThief_Attack[16] = {
#include "data_inc/_vt$16BoltThief_Attack.inc"
};

VirtualEntry _vt$16BoltThief_Hoover[16] = {
#include "data_inc/_vt$16BoltThief_Hoover.inc"
};

VirtualEntry _vt$16BoltThief_Patrol[16] = {
#include "data_inc/_vt$16BoltThief_Patrol.inc"
};

VirtualEntry _vt$17BoltThief_Respawn[16] = {
#include "data_inc/_vt$17BoltThief_Respawn.inc"
};

VirtualEntry _vt$18BoltThief_BoltBomb[20] = {
#include "data_inc/_vt$18BoltThief_BoltBomb.inc"
};

VirtualEntry _vt$18BoltThief_JumpDown[16] = {
#include "data_inc/_vt$18BoltThief_JumpDown.inc"
};

VirtualEntry _vt$18BoltThief_SuckFace[16] = {
#include "data_inc/_vt$18BoltThief_SuckFace.inc"
};

VirtualEntry _vt$18BoltThief_TakeDown[17] = {
#include "data_inc/_vt$18BoltThief_TakeDown.inc"
};

VirtualEntry _vt$19BoltThief_Defensive[16] = {
#include "data_inc/_vt$19BoltThief_Defensive.inc"
};

VirtualEntry _vt$20BoltThief_GetMadLoot[16] = {
#include "data_inc/_vt$20BoltThief_GetMadLoot.inc"
};

VirtualEntry _vt$20BoltThief_LookAround[16] = {
#include "data_inc/_vt$20BoltThief_LookAround.inc"
};

VirtualEntry _vt$20BoltThief_ReturnHome[16] = {
#include "data_inc/_vt$20BoltThief_ReturnHome.inc"
};

VirtualEntry _vt$20BoltThief_Suspicious[16] = {
#include "data_inc/_vt$20BoltThief_Suspicious.inc"
};

VirtualEntry _vt$23BoltThief_CapturedClank[16] = {
#include "data_inc/_vt$23BoltThief_CapturedClank.inc"
};

VirtualEntry _vt$24BoltThief_FallIntoCombat[16] = {
#include "data_inc/_vt$24BoltThief_FallIntoCombat.inc"
};

VirtualEntry _vt$24BoltThief_TangleVineTrap[17] = {
#include "data_inc/_vt$24BoltThief_TangleVineTrap.inc"
};

VirtualEntry _vt$27BoltThief_KnucklesKnockback[17] = {
#include "data_inc/_vt$27BoltThief_KnucklesKnockback.inc"
};

VirtualEntry _vt$28BoltThief_MoveToValidFirePos[17] = {
#include "data_inc/_vt$28BoltThief_MoveToValidFirePos.inc"
};
