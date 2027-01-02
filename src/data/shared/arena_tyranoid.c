MobyTypeInfo ArenaTyranoid_typeInfo[1] = {
#include "data_inc/ArenaTyranoid_typeInfo.inc"
};

DataAddress arena_tyranoid_first[1] = {0}; /* D_L03_002951C8 */

DataAddress arena_tyranoid_end[1] = {0}; /* D_L03_002951CC */

/* Size of the largest state of the behaviour. */
s32 arena_tyranoid_transient_data_size[1] = {0}; /* D_L03_002951D0 */

DataAddress tyranoid_roll_sphere_vertices[1] = {0}; /* D_L03_002951D4 */

s32 tyranoid_roll_streak_system[1] = {
#include "data_inc/D_L03_002951E0.inc"
};

s32 tyranoid_roll_dust_system[2] = {
#include "data_inc/D_L03_00295230.inc"
};

char arena_tyranoid_class_name[16] = {
#include "data_inc/D_L03_002D0928.inc"
};

/* Jump table of a switch. */
u32 switch_arena_tyranoid_kickoff_moby[24] = {
#include "data_inc/D_L03_002D09A0.inc"
};

char arena_tyranoid_pvars_name[24] = {
#include "data_inc/D_L03_002D5FF8.inc"
};

/* By variant, the normal one first. */
NavigateParams arena_tyranoid_navigation[2] = {
#include "data_inc/D_L03_002D6010.inc"
};

/* By variant, the normal one first. */
NavigateParams arena_tyranoid_rush_navigation[2] = {
#include "data_inc/D_L03_002D6070.inc"
};

/* How it moves in its strongest rush. */
NavigateParams arena_tyranoid_super_rush_navigation[1] = {
#include "data_inc/D_L03_002D60D0.inc"
};

NavSpring arena_tyranoid_navigation_spring_0[1] = {
#include "data_inc/D_L03_002D6100.inc"
};

NavSpring arena_tyranoid_navigation_spring_1[1] = {
#include "data_inc/D_L03_002D6108.inc"
};

/* Name hashes of the sounds. */
u32 arena_tyranoid_sounds[2] = {
#include "data_inc/D_L03_002D6110.inc"
};

AnimDataSlot arena_tyranoid_idle_animation[1] = {
#include "data_inc/D_L03_002D6118.inc"
};

AnimDataSlot arena_tyranoid_jeer_animation[1] = {
#include "data_inc/D_L03_002D6128.inc"
};

AnimDataSlot arena_tyranoid_flinch_animation[1] = {
#include "data_inc/D_L03_002D6148.inc"
};

AnimDataSlot arena_tyranoid_death_animation[1] = {
#include "data_inc/D_L03_002D6158.inc"
};

/* The radius of each size. */
f32 arena_tyranoid_radii[2] = {
#include "data_inc/D_L03_002D6168.inc"
};

/* The animations of a body thrown to its death. */
LaunchAnimsSlot arena_tyranoid_launch_animations[1] = {
#include "data_inc/D_L03_002D61B8.inc"
};

/* By the strength of the damage. */
f32 arena_tyranoid_knockback_speeds[4] = {
#include "data_inc/D_L03_002D61C0.inc"
};

/* By the strength of the damage. */
f32 arena_tyranoid_knockback_heights[4] = {
#include "data_inc/D_L03_002D61D0.inc"
};

/* For one type of damage that throws further, by its strength. */
f32 arena_tyranoid_strong_knockback_speeds[4] = {
#include "data_inc/D_L03_002D61E0.inc"
};

/* For one type of damage that throws further, by its strength. */
f32 arena_tyranoid_strong_knockback_heights[4] = {
#include "data_inc/D_L03_002D61F0.inc"
};

ArenaPlayAnimConfig arena_tyranoid_idle[1] = {
#include "data_inc/D_L03_002D6200.inc"
};

ArenaPlayAnimConfig arena_tyranoid_taunt[1] = {
#include "data_inc/D_L03_002D6218.inc"
};

/* One for each variant. */
ArenaRushAttackConfig arena_tyranoid_rush_configs[2] = {
#include "data_inc/D_L03_002D6230.inc"
};

ArenaRushAttackConfigSlot arena_tyranoid_super_rush[1] = {
#include "data_inc/D_L03_002D6288.inc"
};

/* One for each variant. */
ArenaEnterConfig arena_tyranoid_enter_configs[2] = {
#include "data_inc/D_L03_002D62B8.inc"
};

/* One for each variant. */
ArenaMeleeConfig arena_tyranoid_melee_configs[2] = {
#include "data_inc/D_L03_002D62E8.inc"
};

/* One for each variant. */
ArenaPathFollowConfig arena_tyranoid_path_configs[2] = {
#include "data_inc/D_L03_002D6360.inc"
};

/* The same when the alternate path is asked for, one for each variant. */
ArenaPathFollowConfig arena_tyranoid_alternate_path_configs[2] = {
#include "data_inc/D_L03_002D63A0.inc"
};

ArenaStunConfig arena_tyranoid_stun[1] = {
#include "data_inc/D_L03_002D63E0.inc"
};

AnimDataSlot arena_tyranoid_taunt_animation[1] = {
#include "data_inc/D_L03_002D95B0.inc"
};

AnimDataSlot arena_tyranoid_wind_up_animation[1] = {
#include "data_inc/D_L03_002D95C0.inc"
};

AnimDataSlot arena_tyranoid_jump_animation[1] = {
#include "data_inc/D_L03_002D95D0.inc"
};

AnimDataSlot arena_tyranoid_land_animation[1] = {
#include "data_inc/D_L03_002D95E0.inc"
};

AnimDataSlot arena_tyranoid_melee_animation[1] = {
#include "data_inc/D_L03_002D95F0.inc"
};
