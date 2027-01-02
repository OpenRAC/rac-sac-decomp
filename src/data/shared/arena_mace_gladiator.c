MobyTypeInfo ArenaMaceGladiator_typeInfo[1] = {
#include "data_inc/ArenaMaceGladiator_typeInfo.inc"
};

/* Size of the largest state of the behaviour. */
s32 arena_mace_gladiator_transient_data_size[1] = {0}; /* D_L03_00294CD4 */

s32 mace_gladiator_slam_streak_system[2] = {
#include "data_inc/D_L03_00294CD8.inc"
};

char arena_mace_gladiator_class_name[24] = {
#include "data_inc/D_L03_002D02A0.inc"
};

/* Jump table of a switch. */
u32 switch_arena_mace_gladiator_kickoff_moby[24] = {
#include "data_inc/D_L03_002D0320.inc"
};

char arena_mace_gladiator_pvars_name[24] = {
#include "data_inc/D_L03_002D4DB8.inc"
};

/* Name hashes of the sounds. */
u32 arena_mace_gladiator_sounds[2] = {
#include "data_inc/D_L03_002D4DD0.inc"
};

/* By variant, the normal one first. */
NavigateParams arena_mace_gladiator_rush_navigation[2] = {
#include "data_inc/D_L03_002D4E98.inc"
};

/* By variant, the normal one first. */
NavSpring arena_mace_gladiator_nav_springs[2] = {
#include "data_inc/D_L03_002D4F58.inc"
};

AnimDataSlot arena_mace_gladiator_death_animation[1] = {
#include "data_inc/D_L03_002D4F98.inc"
};

AnimDataSlot arena_mace_gladiator_jump_animation[1] = {
#include "data_inc/D_L03_002D4FA8.inc"
};

AnimDataSlot arena_mace_gladiator_big_hit_animation[1] = {
#include "data_inc/D_L03_002D4FB8.inc"
};

AnimDataSlot arena_mace_gladiator_small_hit_animation[1] = {
#include "data_inc/D_L03_002D4FC8.inc"
};

AnimDataSlot arena_mace_gladiator_strafe_right_animation[1] = {
#include "data_inc/D_L03_002D5008.inc"
};

AnimDataSlot arena_mace_gladiator_strafe_left_animation[1] = {
#include "data_inc/D_L03_002D5018.inc"
};

AnimDataSlot arena_mace_gladiator_taunt_animation[1] = {
#include "data_inc/D_L03_002D5028.inc"
};

/* By variant, the normal one first. */
f32 arena_mace_gladiator_radii[2] = {
#include "data_inc/D_L03_002D5038.inc"
};

/* By strength of the hit. */
f32 arena_mace_gladiator_launch_speeds[4] = {
#include "data_inc/D_L03_002D5078.inc"
};

/* By strength of the hit. */
f32 arena_mace_gladiator_launch_heights[4] = {
#include "data_inc/D_L03_002D5088.inc"
};

/* By strength of the hit; without height. */
f32 arena_mace_gladiator_stagger_speeds[4] = {
#include "data_inc/D_L03_002D5098.inc"
};

/* By strength of the hit, for one damage type of its own. */
f32 arena_mace_gladiator_special_launch_speeds[4] = {
#include "data_inc/D_L03_002D50A8.inc"
};

/* By strength of the hit, for one damage type of its own. */
f32 arena_mace_gladiator_special_launch_heights[4] = {
#include "data_inc/D_L03_002D50B8.inc"
};

ArenaPlayAnimConfig arena_mace_gladiator_idle[1] = {
#include "data_inc/D_L03_002D50C8.inc"
};

ArenaPlayAnimConfig arena_mace_gladiator_first_play[1] = {
#include "data_inc/D_L03_002D50E0.inc"
};

ArenaPlayAnimConfig arena_mace_gladiator_taunt[1] = {
#include "data_inc/D_L03_002D50F8.inc"
};

/* By variant, the normal one first. */
ArenaMeleeConfig arena_mace_gladiator_melee_configs[2] = {
#include "data_inc/D_L03_002D5110.inc"
};

/* Ribbon of the flat shock wave of the slams. */
RIBBON_LinearSettings arena_mace_gladiator_shock_wave_ribbon[1] = {
#include "data_inc/D_L03_002D5188.inc"
};

/* By variant, the normal one first. */
ArenaWindUpMeleeConfig arena_mace_gladiator_slam_configs[2] = {
#include "data_inc/D_L03_002D51B0.inc"
};

ArenaWindUpMeleeConfig arena_mace_gladiator_super_slam[1] = {
#include "data_inc/D_L03_002D5230.inc"
};

/* By variant, the normal one first. */
ArenaRushAttackConfig arena_mace_gladiator_charge_slam_configs[2] = {
#include "data_inc/D_L03_002D5270.inc"
};

ArenaRushAttackParams arena_mace_gladiator_charge_slam_params[1] = {
#include "data_inc/D_L03_002D52C8.inc"
};

/* By variant, the normal one first. */
ArenaRushAttackConfig arena_mace_gladiator_jump_slam_configs[2] = {
#include "data_inc/D_L03_002D52E8.inc"
};

ArenaRushAttackParams arena_mace_gladiator_jump_slam_params[1] = {
#include "data_inc/D_L03_002D5340.inc"
};

LaunchAnims arena_mace_gladiator_death_launch_animations[2] = {
#include "data_inc/D_L03_002D5360.inc"
};

LaunchAnims arena_mace_gladiator_hit_launch_animations[2] = {
#include "data_inc/D_L03_002D5368.inc"
};

LaunchAnims arena_mace_gladiator_stagger_launch_animations[2] = {
#include "data_inc/D_L03_002D5370.inc"
};

/* By variant, the normal one first. */
ArenaEnterConfig arena_mace_gladiator_enter_configs[2] = {
#include "data_inc/D_L03_002D5378.inc"
};

/* By variant, the normal one first. */
ArenaPathFollowConfig arena_mace_gladiator_path_configs[2] = {
#include "data_inc/D_L03_002D53A8.inc"
};

/* By variant, the normal one first. */
ArenaPathFollowConfig arena_mace_gladiator_alternate_path_configs[2] = {
#include "data_inc/D_L03_002D53E8.inc"
};

ArenaStunConfig arena_mace_gladiator_stun[1] = {
#include "data_inc/D_L03_002D5428.inc"
};

AnimDataSlot arena_mace_gladiator_first_play_animation[1] = {
#include "data_inc/D_L03_002D93B8.inc"
};

AnimDataSlot arena_mace_gladiator_jump_slam_animation[1] = {
#include "data_inc/D_L03_002D93C8.inc"
};

AnimDataSlot arena_mace_gladiator_land_animation[1] = {
#include "data_inc/D_L03_002D93D8.inc"
};

AnimDataSlot arena_mace_gladiator_slam_wind_up_animation[1] = {
#include "data_inc/D_L03_002D93E8.inc"
};

AnimDataSlot arena_mace_gladiator_slam_attack_animation[1] = {
#include "data_inc/D_L03_002D93F8.inc"
};

AnimDataSlot arena_mace_gladiator_slam_start_animation[1] = {
#include "data_inc/D_L03_002D9408.inc"
};

AnimDataSlot arena_mace_gladiator_melee_animation[1] = {
#include "data_inc/D_L03_002D9418.inc"
};
