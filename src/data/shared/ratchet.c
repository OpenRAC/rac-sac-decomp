/* Widgets of the quick select ring. */
QuickSelectLayout ratchet_quick_select_layout[1] = {
#include "data_inc/D_L01_002636F0.inc"
};

/* Map buffer that holds the items of the arena menu. */
DataAddress ratchet_arena_buffer[1] = {0}; /* D_L01_00263758 */

/* Title text of the arena of the level. */
u32 ratchet_arena_title[1] = {0}; /* D_L01_0026375C */

u8 ratchet_arena_galactic_map_disabled[4] = {0}; /* D_L01_00263760 */

/* Menu item whose description is on display. */
DataAddress ratchet_arena_last_item[SIZE_ratchet_arena_last_item] = {0}; /* D_L01_00263764 */

char ratchet_arena_main_menu_text[16] = {
#include "data_inc/D_L01_00263768.inc"
};

f32 ratchet_glide_speed[1] = {
#include "data_inc/D_L03_00295F74.inc"
};

s32 ratchet_water_ripple_system[1] = {
#include "data_inc/D_L03_00295F7C.inc"
};

s32 ratchet_wade_splash_system[1] = {
#include "data_inc/D_L03_00295F80.inc"
};

s32 ratchet_foot_splash_system[1] = {
#include "data_inc/D_L03_00295F84.inc"
};

s32 ratchet_debug_draw_joint[1] = {0}; /* D_L03_00296050 */

f32 ratchet_float_y_vel_min[1] = {0}; /* D_L03_00296054 */

f32 ratchet_jump_curve_speed[1] = {
#include "data_inc/D_L03_00296064.inc"
};

f32 ratchet_jump_curve_angle[1] = {
#include "data_inc/D_L03_00296068.inc"
};

f32 ratchet_jump_early_time_rate[1] = {
#include "data_inc/D_L03_0029606C.inc"
};

f32 ratchet_jump_early_speed_scale[1] = {
#include "data_inc/D_L03_00296070.inc"
};

f32 ratchet_jump_middle_start[1] = {
#include "data_inc/D_L03_00296074.inc"
};

f32 ratchet_jump_middle_time_rate[1] = {
#include "data_inc/D_L03_00296078.inc"
};

f32 ratchet_jump_middle_speed_scale[1] = {
#include "data_inc/D_L03_0029607C.inc"
};

f32 ratchet_jump_late_start[1] = {
#include "data_inc/D_L03_00296080.inc"
};

f32 ratchet_jump_late_time_rate[1] = {
#include "data_inc/D_L03_00296084.inc"
};

f32 ratchet_jump_late_speed_scale[1] = {
#include "data_inc/D_L03_00296088.inc"
};

f32 ratchet_helipack_jump_forward_speed[1] = {
#include "data_inc/D_L03_0029608C.inc"
};

f32 ratchet_helipack_jump_height[1] = {
#include "data_inc/D_L03_00296090.inc"
};

f32 ratchet_helipack_jump_gravity_scale[1] = {
#include "data_inc/D_L03_00296094.inc"
};

f32 ratchet_helipack_jump_rise_time[1] = {
#include "data_inc/D_L03_00296098.inc"
};

f32 ratchet_helipack_jump_blend_time[1] = {
#include "data_inc/D_L03_0029609C.inc"
};

/* Class of the pack that the hero creates. */
char hero_clank_pack_class_name[16] = {
#include "data_inc/D_L03_002D26B8.inc"
};

/* Class of the pack that the hero creates. */
char hero_helipack_class_name[12] = {
#include "data_inc/D_L03_002D26C8.inc"
};

/* Jump table of a switch. */
u32 switch_ratchet_update[80] = {
#include "data_inc/D_L03_002D26E0.inc"
};

/* Jump table of a switch. */
u32 switch_ratchet_change_states[80] = {
#include "data_inc/D_L03_002D2820.inc"
};

/* Jump table of a switch. */
u32 switch_ratchet_exit_state[48] = {
#include "data_inc/D_L03_002D2960.inc"
};

/* Jump table of a switch. */
u32 switch_ratchet_pre_state[78] = {
#include "data_inc/D_L03_002D2A20.inc"
};

char wrench_class_name[8] = {
#include "data_inc/D_L03_002D2B58.inc"
};

char hero_wrench_form_name[16] = {
#include "data_inc/D_L03_002D2B60.inc"
};

/* Jump table of a switch. */
u32 switch_ratchet_valid_state_to_leave_wrench[40] = {
#include "data_inc/D_L03_002D2B70.inc"
};

char ratchet_class_name[8] = {
#include "data_inc/D_L03_002D2C10.inc"
};

/* The limits for guessing where he is going. */
PredictorConstraints ratchet_prediction_limits[1] = {
#include "data_inc/D_L03_002D7E78.inc"
};

PLR_VTABLE ratchet_player_callbacks[1] = {
#include "data_inc/D_L03_002D7EB8.inc"
};

/* The splash of a step in water. */
SplashParams ratchet_splash[1] = {
#include "data_inc/D_L03_002D7F00.inc"
};

/* Drops around him while he wades. */
SpriteEmitParams ratchet_wade_sprites[1] = {
#include "data_inc/D_L03_002D7F18.inc"
};

/* Drops around a step in water. */
SpriteEmitParams ratchet_foot_splash_sprites[1] = {
#include "data_inc/D_L03_002D7F68.inc"
};

/* The left and the right one. */
s32 ratchet_foot_bones[2] = {
#include "data_inc/D_L03_002D7FB8.inc"
};

MobyTypeInfo Ratchet_typeInfo[1] = {
#include "data_inc/Ratchet_typeInfo.inc"
};

GadgetLevel g_RatchetPDA0[1] = {
#include "data_inc/g_RatchetPDA0.inc"
};

DataAddress g_pRatchetPlayer[1] = {0}; /* g_pRatchetPlayer */

f32 g_ratchet_float_max_roll_ang[2] = {
#include "data_inc/g_ratchet_float_max_roll_ang.inc"
};

f32 g_ratchet_float_y_vel_max[1] = {
#include "data_inc/g_ratchet_float_y_vel_max.inc"
};

ClankGroundMoves g_ratchet_gnd_move_spds[1] = {
#include "data_inc/g_ratchet_gnd_move_spds.inc"
};

PLAYER_GROUND_MOVES g_ratchet_gnd_move_spds_strafeBack[2] = {
#include "data_inc/g_ratchet_gnd_move_spds_strafeBack.inc"
};

PLAYER_GROUND_MOVES g_ratchet_gnd_move_spds_water[2] = {
#include "data_inc/g_ratchet_gnd_move_spds_water.inc"
};

f32 g_ratchet_invulnerability_timer[1] = {
#include "data_inc/g_ratchet_invulnerability_timer.inc"
};

u32 g_ratchet_strafe_bone[1] = {
#include "data_inc/g_ratchet_strafe_bone.inc"
};

f32 g_ratchet_walloper_windup_anim_speed[1] = {
#include "data_inc/g_ratchet_walloper_windup_anim_speed.inc"
};

f32 g_ratchet_walloper_windup_start_frame[1] = {0}; /* g_ratchet_walloper_windup_start_frame */
