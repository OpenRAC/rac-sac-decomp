/* Names of the asset groups of a level. */
TextAddress player_asset_group_names[14] = {
#include "data_inc/D_L01_0027DD48.inc"
};

/* Keeps the player from being hurt. */
u8 player_damage_disabled[4] = {0}; /* D_L01_0027DD88 */

/* Cleared when the sounds of the player are set up. */
u32 player_sound_state[3] = {0}; /* D_L01_0027DDA8 */

/* Cleared when the sounds of the player are set up. */
s32 player_sound_state_end[1] = {0}; /* D_L01_0027DDB4 */

/* Frames left in which the action buttons are ignored. */
s32 player_action_button_debounce[1] = {0}; /* D_L01_0027DDBC */

char player_asset_group_name_default[8] = {
#include "data_inc/D_L01_002B8460.inc"
};

char player_asset_group_name_gde[8] = {
#include "data_inc/D_L01_002B8468.inc"
};

char player_asset_group_name_skies[8] = {
#include "data_inc/D_L01_002B8470.inc"
};

char player_asset_group_name_coll[8] = {
#include "data_inc/D_L01_002B8478.inc"
};

char player_asset_group_name_bog[8] = {
#include "data_inc/D_L01_002B8480.inc"
};

char player_asset_group_name_snd[8] = {
#include "data_inc/D_L01_002B8488.inc"
};

char player_asset_group_name_mobys[8] = {
#include "data_inc/D_L01_002B8490.inc"
};

char player_asset_group_name_ties[8] = {
#include "data_inc/D_L01_002B8498.inc"
};

char player_asset_group_name_shrubs[8] = {
#include "data_inc/D_L01_002B84A0.inc"
};

char player_asset_group_name_textures[16] = {
#include "data_inc/D_L01_002B84A8.inc"
};

char player_asset_group_name_particles[16] = {
#include "data_inc/D_L01_002B84B8.inc"
};

char player_asset_group_name_ui[8] = {
#include "data_inc/D_L01_002B84C8.inc"
};

char player_asset_group_name_global[8] = {
#include "data_inc/D_L01_002B84D0.inc"
};

char player_asset_group_name_nav[8] = {
#include "data_inc/D_L01_002B84D8.inc"
};

/* Where the second magnet for bolts is put before it is used. */
Vec3 secondary_magnet_far_position[1] = {
#include "data_inc/D_L01_002B85E0.inc"
};

f32 D_L01_002B85EC[5] = {
#include "data_inc/D_L01_002B85EC.inc"
};

/* Name of the bone that turns the foot placement off. */
char no_ik_bone_name[8] = {
#include "data_inc/D_L01_002B8600.inc"
};

f32 player_kill_damage[1] = {
#include "data_inc/D_L01_002B8608.inc"
};

char player_change_class_name[16] = {
#include "data_inc/D_L11_002C2888.inc"
};

char player_change_pvars_name[24] = {
#include "data_inc/D_L11_002C6970.inc"
};

BulletTrailConfig player_turret_shot_trail[1] = {
#include "data_inc/D_L14_00295E58.inc"
};

char player_turret_shot_class_name[24] = {
#include "data_inc/D_L14_002D23B8.inc"
};

ExplosionConfig player_turret_shot_explosion[1] = {
#include "data_inc/D_L14_002D7A80.inc"
};

ExplosionColorConfig player_turret_shot_explosion_colors[2] = {
#include "data_inc/D_L14_002D7B20.inc"
};

u32 player_turret_shot_sounds[2] = {
#include "data_inc/D_L14_002D7B40.inc"
};

/* Sounds of the shot in the two arena levels. */
u32 player_turret_shot_arena_sounds[2] = {
#include "data_inc/D_L14_002D7B48.inc"
};

DataAddress G_pPlayerDeathFallSound[1] = {0}; /* G_pPlayerDeathFallSound */

DataAddress G_pPlayerDoubleJumpSound[1] = {0}; /* G_pPlayerDoubleJumpSound */

DataAddress G_pPlayerJumpSound[1] = {0}; /* G_pPlayerJumpSound */

DataAddress G_pPlayerLandSound[1] = {0}; /* G_pPlayerLandSound */

DataAddress G_pPlayerSplashSound[1] = {0}; /* G_pPlayerSplashSound */

DataAddress G_pPlayerZiplineCycleSound[1] = {0}; /* G_pPlayerZiplineCycleSound */

f32 G_plr_fall_max_sp[1] = {
#include "data_inc/G_plr_fall_max_sp.inc"
};

/* Depth of water that makes the player wade. */
f32 G_plr_wade_water_height[1] = {
#include "data_inc/G_plr_wade_water_height.inc"
};

MobyTypeInfo PlayerChange_typeInfo[1] = {
#include "data_inc/PlayerChange_typeInfo.inc"
};

MobyTypeInfo PlayerTurretShot_typeInfo[1] = {
#include "data_inc/PlayerTurretShot_typeInfo.inc"
};

u8 g_player_inPrimaryUpdate[4] = {
#include "data_inc/g_player_inPrimaryUpdate.inc"
};

f32 g_plr_1of3_sp[1] = {
#include "data_inc/g_plr_1of3_sp.inc"
};

/* Height of the camera target above the player. */
f32 g_plr_cam_targ_ofs_y[1] = {
#include "data_inc/g_plr_cam_targ_ofs_y.inc"
};

/* Added to the radius of the collision sphere in a jump. */
f32 g_plr_coll_sphr_jump_rad_mod[1] = {
#include "data_inc/g_plr_coll_sphr_jump_rad_mod.inc"
};

/* Radius of the collision sphere of the player. */
f32 g_plr_coll_sphr_rad[1] = {
#include "data_inc/g_plr_coll_sphr_rad.inc"
};

/* Height of the collision sphere of the player. */
f32 g_plr_coll_sphr_y_ofs[1] = {
#include "data_inc/g_plr_coll_sphr_y_ofs.inc"
};

f32 g_plr_forward_damp_swim[1] = {
#include "data_inc/g_plr_forward_damp_swim.inc"
};

f32 g_plr_forward_gain_swim[1] = {
#include "data_inc/g_plr_forward_gain_swim.inc"
};

f32 g_plr_forward_limit_swim[1] = {
#include "data_inc/g_plr_forward_limit_swim.inc"
};

/* Height of the ground probe above the feet of the player. */
f32 g_plr_line_coll_y_ofs[1] = {
#include "data_inc/g_plr_line_coll_y_ofs.inc"
};

f32 plr_fall_min_recoil_sp[2] = {
#include "data_inc/plr_fall_min_recoil_sp.inc"
};
