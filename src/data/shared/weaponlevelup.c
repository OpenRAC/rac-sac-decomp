/* Particle system of the lightning around the upgraded weapon. */
s32 level_up_bolt_system[1] = {
#include "data_inc/D_L01_00254100.inc"
};

/* Particle system of the glow at the change of the weapon. */
s32 level_up_glow_system[1] = {
#include "data_inc/D_L01_00254104.inc"
};

u8 level_up_glow_started[1] = {0}; /* D_L01_00254108 */

/* Chooses the pose of the transformed weapon. */
u8 level_up_weapon_transformed[7] = {0}; /* D_L01_00254109 */

VectorSlot level_up_bolt_center[1] = {
#include "data_inc/D_L01_00254110.inc"
};

Vec3 level_up_glow_position[1] = {
#include "data_inc/D_L01_00254120.inc"
};

/* Time that the scene stays on the screen. */
f32 level_up_duration[1] = {
#include "data_inc/D_L01_0025412C.inc"
};

f32 level_up_weapon_scale[1] = {
#include "data_inc/D_L01_00254130.inc"
};

/* In degrees. */
f32 level_up_turn_angle[1] = {0}; /* D_L01_00254134 */

/* Degrees in a second. */
f32 level_up_turn_speed[1] = {
#include "data_inc/D_L01_00254138.inc"
};

/* In radians. */
f32 level_up_spin_angle[1] = {0}; /* D_L01_0025413C */

/* Two rows for each weapon: before and after its change of form. */
WeaponLevelUpPose weapon_level_up_poses[34] = {
#include "data_inc/D_L01_00294130.inc"
};

LevelUpBolt_Params level_up_inner_bolt[1] = {
#include "data_inc/D_L01_002943D8.inc"
};

/* Outer bolt by weapon level. */
LevelUpBolt_Params level_up_outer_bolts[8] = {
#include "data_inc/D_L01_002943F0.inc"
};

LevelUpBurstSettings level_up_burst[1] = {
#include "data_inc/D_L01_002944B0.inc"
};

u32 level_up_sounds[2] = {
#include "data_inc/D_L01_002944D0.inc"
};
