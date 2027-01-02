MobyTypeInfo ArenaSpiderBot_typeInfo[1] = {
#include "data_inc/ArenaSpiderBot_typeInfo.inc"
};

s32 spider_bot_step_spark_system[1] = {
#include "data_inc/D_L03_00295100.inc"
};

s32 spider_bot_step_dust_system[1] = {
#include "data_inc/D_L03_00295104.inc"
};

/* Signature of the name of an animation event. */
u32 spider_bot_metal_step_id[1] = {0}; /* D_L03_00295108 */

/* Signature of the name of an animation event. */
u32 spider_bot_stone_step_id[1] = {0}; /* D_L03_0029510C */

/* Signature of the name of an animation event. */
u32 spider_bot_sand_step_id[1] = {0}; /* D_L03_00295110 */

/* Size of the largest state of the behaviour. */
s32 arena_spider_bot_transient_data_size[1] = {0}; /* D_L03_00295114 */

s32 spider_bot_laser_dust_system[1] = {
#include "data_inc/D_L03_002951B0.inc"
};

s32 spider_bot_beam_system[1] = {
#include "data_inc/D_L03_002951B4.inc"
};

s32 spider_bot_beam_core_system[1] = {
#include "data_inc/D_L03_002951B8.inc"
};

char arena_spider_bot_class_name[16] = {
#include "data_inc/D_L03_002D0768.inc"
};

char metal_footstep_surface_name[16] = {
#include "data_inc/D_L03_002D07E0.inc"
};

char stone_footstep_surface_name[16] = {
#include "data_inc/D_L03_002D07F0.inc"
};

char sand_footstep_surface_name[16] = {
#include "data_inc/D_L03_002D0800.inc"
};

char arena_spider_bot_pvars_name[24] = {
#include "data_inc/D_L03_002D59D8.inc"
};

u32 arena_spider_bot_foot_bones[4] = {
#include "data_inc/D_L03_002D59F0.inc"
};

/* By variant, the normal one first. */
NavigateParams arena_spider_bot_navigation[2] = {
#include "data_inc/D_L03_002D5A00.inc"
};

/* By variant, the normal one first. */
NavigateParams arena_spider_bot_rush_navigation[2] = {
#include "data_inc/D_L03_002D5A60.inc"
};

/* By variant, the normal one first. */
NavSpring arena_spider_bot_nav_springs[2] = {
#include "data_inc/D_L03_002D5AC0.inc"
};

/* Name hashes of the sounds. */
u32 arena_spider_bot_sounds[4] = {
#include "data_inc/D_L03_002D5AD0.inc"
};

AnimDataSlot arena_spider_bot_idle_animation[1] = {
#include "data_inc/D_L03_002D5AE0.inc"
};

AnimDataSlot arena_spider_bot_celebrate_animation[1] = {
#include "data_inc/D_L03_002D5AF0.inc"
};

AnimDataSlot arena_spider_bot_frustrated_animation[1] = {
#include "data_inc/D_L03_002D5B00.inc"
};

AnimDataSlot arena_spider_bot_light_hit_animation[1] = {
#include "data_inc/D_L03_002D5B10.inc"
};

AnimDataSlot arena_spider_bot_heavy_hit_animation[1] = {
#include "data_inc/D_L03_002D5B20.inc"
};

AnimDataSlot arena_spider_bot_death_animation[1] = {
#include "data_inc/D_L03_002D5B30.inc"
};

/* By variant, the normal one first. */
f32 arena_spider_bot_radii[2] = {
#include "data_inc/D_L03_002D5B40.inc"
};

/* By strength of the hit. */
f32 arena_spider_bot_death_launch_speeds[4] = {
#include "data_inc/D_L03_002D5C00.inc"
};

/* By strength of the hit. */
f32 arena_spider_bot_death_launch_heights[4] = {
#include "data_inc/D_L03_002D5C10.inc"
};

/* By strength of the hit. */
f32 arena_spider_bot_launch_speeds[4] = {
#include "data_inc/D_L03_002D5C20.inc"
};

/* By strength of the hit. */
f32 arena_spider_bot_launch_heights[4] = {
#include "data_inc/D_L03_002D5C30.inc"
};

/* By strength of the hit, for one damage type of its own. */
f32 arena_spider_bot_special_launch_speeds[4] = {
#include "data_inc/D_L03_002D5C40.inc"
};

/* By strength of the hit, for one damage type of its own. */
f32 arena_spider_bot_special_launch_heights[4] = {
#include "data_inc/D_L03_002D5C50.inc"
};

LaunchAnims arena_spider_bot_launch_animations[2] = {
#include "data_inc/D_L03_002D5C60.inc"
};

/* By variant, the normal one first. */
ArenaFireProjectileConfig arena_spider_bot_shot_configs[2] = {
#include "data_inc/D_L03_002D5C68.inc"
};

/* By variant, the normal one first. */
ArenaFireProjectileConfig arena_spider_bot_charge_shot_configs[2] = {
#include "data_inc/D_L03_002D5CD8.inc"
};

SpiderBot_FireLaserShotConfig arena_spider_bot_laser[1] = {
#include "data_inc/D_L03_002D5D48.inc"
};

/* By variant, the normal one first. */
ArenaRushAttackConfig arena_spider_bot_rush_configs[2] = {
#include "data_inc/D_L03_002D5D58.inc"
};

ArenaPlayAnimConfig arena_spider_bot_idle[1] = {
#include "data_inc/D_L03_002D5DB0.inc"
};

/* By variant, the normal one first. */
ArenaMeleeConfig arena_spider_bot_melee_configs[2] = {
#include "data_inc/D_L03_002D5DC8.inc"
};

/* By variant, the normal one first. */
ArenaPathFollowConfig arena_spider_bot_path_configs[2] = {
#include "data_inc/D_L03_002D5E40.inc"
};

/* By variant, the normal one first. */
ArenaPathFollowConfig arena_spider_bot_alternate_path_configs[2] = {
#include "data_inc/D_L03_002D5E80.inc"
};

/* By variant, the normal one first. */
ArenaEnterConfig arena_spider_bot_enter_configs[2] = {
#include "data_inc/D_L03_002D5EC0.inc"
};

f32 arena_spider_bot_accuracy_gains[4] = {
#include "data_inc/D_L03_002D5EF0.inc"
};

f32 arena_spider_bot_accuracy_losses[4] = {
#include "data_inc/D_L03_002D5F00.inc"
};

ArenaStunConfig arena_spider_bot_stun[1] = {
#include "data_inc/D_L03_002D5F10.inc"
};

STREAK_ConfigSlot arena_spider_bot_footstep_sparks[1] = {
#include "data_inc/D_L03_002D5F20.inc"
};

DUST_Config arena_spider_bot_footstep_dust[1] = {
#include "data_inc/D_L03_002D5F50.inc"
};

AnimDataSlot arena_spider_bot_jump_animation[1] = {
#include "data_inc/D_L03_002D94D8.inc"
};

AnimDataSlot arena_spider_bot_land_animation[1] = {
#include "data_inc/D_L03_002D94E8.inc"
};

AnimDataSlot arena_spider_bot_melee_animation[1] = {
#include "data_inc/D_L03_002D94F8.inc"
};

AnimDataSlot arena_spider_bot_rush_recover_animation[1] = {
#include "data_inc/D_L03_002D9508.inc"
};

AnimDataSlot arena_spider_bot_charge_shot_charge_animation[1] = {
#include "data_inc/D_L03_002D9518.inc"
};

AnimDataSlot arena_spider_bot_aim_animation[1] = {
#include "data_inc/D_L03_002D9528.inc"
};

AnimDataSlot arena_spider_bot_shot_fire_animation[1] = {
#include "data_inc/D_L03_002D9538.inc"
};

AnimDataSlot arena_spider_bot_charge_shot_fire_animation[1] = {
#include "data_inc/D_L03_002D9548.inc"
};

AnimDataSlot arena_spider_bot_recover_animation[1] = {
#include "data_inc/D_L03_002D9558.inc"
};

f32 arena_spider_bot_shot_times[2] = {
#include "data_inc/D_L03_002D9568.inc"
};

f32 arena_spider_bot_charge_shot_times[2] = {
#include "data_inc/D_L03_002D9570.inc"
};

ArenaFireProjectileConfig arena_spider_bot_laser_fire[1] = {
#include "data_inc/D_L03_002D9578.inc"
};

VirtualEntry _vt$20ArenaSpiderBot_Death[15] = {
#include "data_inc/_vt$20ArenaSpiderBot_Death.inc"
};

VirtualEntry _vt$23ArenaSpiderBot_FireShot[18] = {
#include "data_inc/_vt$23ArenaSpiderBot_FireShot.inc"
};

VirtualEntry _vt$24ArenaSpiderBot_Celebrate[13] = {
#include "data_inc/_vt$24ArenaSpiderBot_Celebrate.inc"
};

VirtualEntry _vt$25ArenaSpiderBot_Frustrated[13] = {
#include "data_inc/_vt$25ArenaSpiderBot_Frustrated.inc"
};
