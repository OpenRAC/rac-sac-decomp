MobyTypeInfo ArenaAmoeboid_typeInfo[1] = {
#include "data_inc/ArenaAmoeboid_typeInfo.inc"
};

/* Size of the largest state of the behaviour. */
s32 arena_amoeboid_transient_data_size[1] = {0}; /* D_L03_00294A64 */

char arena_amoeboid_class_name[16] = {
#include "data_inc/D_L03_002CFC98.inc"
};

/* Jump table of a switch. */
u32 switch_arena_amoeboid_kickoff_moby[24] = {
#include "data_inc/D_L03_002CFD10.inc"
};

char ratchet_yes_help[16] = {
#include "data_inc/D_L03_002CFD70.inc"
};

char ratchet_yeah_help[16] = {
#include "data_inc/D_L03_002CFD80.inc"
};

/* Where the crown of a dying large amoeboid appears. */
VectorSlot arena_amoeboid_crown_offset[1] = {
#include "data_inc/D_L03_002CFD90.inc"
};

char arena_amoeboid_pvars_name[24] = {
#include "data_inc/D_L03_002D4198.inc"
};

AnimDataSlot arena_amoeboid_idle_animation[1] = {
#include "data_inc/D_L03_002D41C8.inc"
};

AnimDataSlot arena_amoeboid_walk_animation[1] = {
#include "data_inc/D_L03_002D41D8.inc"
};

AnimDataSlot arena_amoeboid_melee_animation[1] = {
#include "data_inc/D_L03_002D41E8.inc"
};

AnimDataSlot arena_amoeboid_flinch_animation[1] = {
#include "data_inc/D_L03_002D41F8.inc"
};

/* Also played for the death. */
AnimDataSlot arena_amoeboid_knockback_animation[1] = {
#include "data_inc/D_L03_002D4208.inc"
};

AnimDataSlot arena_amoeboid_spew_baby_charge_animation[1] = {
#include "data_inc/D_L03_002D4218.inc"
};

AnimDataSlot arena_amoeboid_roar_animation[1] = {
#include "data_inc/D_L03_002D4228.inc"
};

/* By size. */
f32 arena_amoeboid_melee_start_times[4] = {
#include "data_inc/D_L03_002D4238.inc"
};

/* By size. */
f32 arena_amoeboid_melee_end_times[4] = {
#include "data_inc/D_L03_002D4248.inc"
};

/* By size. */
f32 arena_amoeboid_radii[4] = {
#include "data_inc/D_L03_002D4258.inc"
};

/* By size. */
NavigateParams arena_amoeboid_navigation[3] = {
#include "data_inc/D_L03_002D4268.inc"
};

/* By size. */
NavSpring arena_amoeboid_nav_springs[3] = {
#include "data_inc/D_L03_002D42F8.inc"
};

ArenaPlayAnimConfig arena_amoeboid_idle[1] = {
#include "data_inc/D_L03_002D4310.inc"
};

ArenaFireProjectileConfig arena_amoeboid_large_spew_baby[1] = {
#include "data_inc/D_L03_002D4328.inc"
};

ArenaFireProjectileConfig arena_amoeboid_spew_baby[1] = {
#include "data_inc/D_L03_002D4360.inc"
};

ArenaFireProjectileConfig arena_amoeboid_first_bud[1] = {
#include "data_inc/D_L03_002D4398.inc"
};

ArenaFireProjectileConfig arena_amoeboid_second_bud[1] = {
#include "data_inc/D_L03_002D43D0.inc"
};

/* Where small amoeboids leave the body, by size. */
ThreeVectors arena_amoeboid_spew_offsets[1] = {
#include "data_inc/D_L03_002D4408.inc"
};

/* Where buds leave the body, by size. */
ThreeVectors arena_amoeboid_bud_offsets[1] = {
#include "data_inc/D_L03_002D4430.inc"
};

/* By size. */
ArenaEnterConfig arena_amoeboid_enter_configs[3] = {
#include "data_inc/D_L03_002D4458.inc"
};

/* By size. */
ArenaPathFollowConfig arena_amoeboid_path_configs[2] = {
#include "data_inc/D_L03_002D44A0.inc"
};

/* By size. */
ArenaPathFollowConfig arena_amoeboid_alternate_path_configs[2] = {
#include "data_inc/D_L03_002D44E0.inc"
};

GooSplashConfig arena_amoeboid_death_splash[1] = {
#include "data_inc/D_L03_002D4520.inc"
};

f32 arena_amoeboid_flinch_speed[1] = {
#include "data_inc/D_L03_002D4538.inc"
};

f32 arena_amoeboid_knockback_speed[1] = {
#include "data_inc/D_L03_002D453C.inc"
};

f32 arena_amoeboid_death_speed[2] = {
#include "data_inc/D_L03_002D4540.inc"
};

/* Acid left by the largest size along its way. */
AcidFoodSplashConfig arena_amoeboid_trail_splash[1] = {
#include "data_inc/D_L03_002D4548.inc"
};

ArenaStunConfig arena_amoeboid_stun[1] = {
#include "data_inc/D_L03_002D4558.inc"
};

AnimDataSlot arena_amoeboid_jump_animation[1] = {
#include "data_inc/D_L03_002D9270.inc"
};

AnimDataSlot arena_amoeboid_land_animation[1] = {
#include "data_inc/D_L03_002D9280.inc"
};

AnimDataSlot arena_amoeboid_spew_baby_fire_animation[1] = {
#include "data_inc/D_L03_002D9290.inc"
};

AnimDataSlot arena_amoeboid_bud_aim_animation[1] = {
#include "data_inc/D_L03_002D92A0.inc"
};

AnimDataSlot arena_amoeboid_bud_fire_animation[1] = {
#include "data_inc/D_L03_002D92B0.inc"
};

AnimDataSlot arena_amoeboid_bud_recover_animation[1] = {
#include "data_inc/D_L03_002D92C0.inc"
};

f32 arena_amoeboid_large_spew_baby_times[2] = {
#include "data_inc/D_L03_002D92D0.inc"
};

f32 arena_amoeboid_spew_baby_times[2] = {
#include "data_inc/D_L03_002D92D8.inc"
};

f32 arena_amoeboid_first_bud_times[2] = {
#include "data_inc/D_L03_002D92E0.inc"
};

f32 arena_amoeboid_second_bud_times[2] = {
#include "data_inc/D_L03_002D92E8.inc"
};

VirtualEntry _vt$17ArenaAmoeboid_Bud[18] = {
#include "data_inc/_vt$17ArenaAmoeboid_Bud.inc"
};

VirtualEntry _vt$18ArenaAmoeboid_Roar[13] = {
#include "data_inc/_vt$18ArenaAmoeboid_Roar.inc"
};

VirtualEntry _vt$19ArenaAmoeboid_Death[15] = {
#include "data_inc/_vt$19ArenaAmoeboid_Death.inc"
};

VirtualEntry _vt$21ArenaAmoeboid_Retreat[14] = {
#include "data_inc/_vt$21ArenaAmoeboid_Retreat.inc"
};

VirtualEntry _vt$22ArenaAmoeboid_SpewBaby[18] = {
#include "data_inc/_vt$22ArenaAmoeboid_SpewBaby.inc"
};
