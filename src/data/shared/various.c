/* Greatest fall in one frame, relative to the radius. */
f32 launch_fall_limit[1] = {
#include "data_inc/D_L01_0024D190.inc"
};

/* Height at which the floor is looked for, relative to the radius. */
f32 launch_floor_probe_height[3] = {
#include "data_inc/D_L01_0024D194.inc"
};

s32 session_number[1] = {
#include "data_inc/D_L01_002535AC.inc"
};

u8 chalice_cheat_done[4] = {0}; /* D_L01_00253EA4 */

/* Buttons of the sequence pressed so far. */
u32 chalice_cheat_step[1] = {0}; /* D_L01_00253EA8 */

/* Switches weapons as the cheat does, without the cheat. */
u8 fake_weapon_switching[4] = {0}; /* D_L01_00253EAC */

/* Function called when a cheat is switched. */
CheatEntry cheat_entries[14] = {
#include "data_inc/D_L01_00253EB0.inc"
};

/* The next update starts the clocks again. */
u8 timer_reset_pending[1] = {0}; /* D_L01_002540FC */

/* The next update drops the time that has passed. */
u8 timer_halted[3] = {0}; /* D_L01_002540FD */

/* Names of the asset groups of a level. */
TextAddress animation_asset_group_names[14] = {
#include "data_inc/D_L01_00254EC8.inc"
};

u32 controller_active_context[1] = {0}; /* D_L01_00254F6C */

/* Frames of unchanged input after which the start button is pressed by itself. */
u32 controller_idle_limit[1] = {
#include "data_inc/D_L01_00254F78.inc"
};

/* Address of the fast memory that the vertices are built in. */
DataAddress particle_vertex_scratch[1] = {
#include "data_inc/D_L01_00254FE8.inc"
};

DataAddress default_particle_material[1] = {0}; /* D_L01_00254FEC */

/* By level number. */
s32 particle_memory_sizes[33] = {
#include "data_inc/D_L01_00254FF0.inc"
};

/* Where the search for a system registered after the setup begins. */
s32 late_particle_system_cursor[1] = {0}; /* D_L01_00255074 */

u32 texmgr_current_texture[SIZE_texmgr_current_texture] = {0}; /* D_L01_002551E8 */

/* Set until the render callback of the hot spots is registered. */
u8 hot_spot_callback_pending[3] = {
#include "data_inc/D_L01_00256711.inc"
};

/* Names of the asset groups of a level. */
TextAddress mem_card_asset_group_names[14] = {
#include "data_inc/D_L01_00256910.inc"
};

s32 health_bar_off_screen_style[1] = {0}; /* D_L01_0025CB74 */

u32 round_counter_frames_left[1] = {0}; /* D_L01_0025CC30 */

s32 round_counter_label_id[1] = {0}; /* D_L01_0025CC34 */

u32 round_counter_current[1] = {0}; /* D_L01_0025CC38 */

u32 round_counter_total[1] = {0}; /* D_L01_0025CC3C */

s32 round_counter_alpha[1] = {0}; /* D_L01_0025CC40 */

TextAddress round_counter_text[1] = {0}; /* D_L01_0025CC44 */

s32 sniper_range_texture[1] = {
#include "data_inc/D_L01_0025CC48.inc"
};

u32 sniper_range_frames_left[1] = {0}; /* D_L01_0025CC4C */

s32 sniper_range_alpha[1] = {0}; /* D_L01_0025CC50 */

u32 timer_bar_frames_left[1] = {0}; /* D_L01_0025CCFC */

f32 timer_bar_fraction[1] = {
#include "data_inc/D_L01_0025CD00.inc"
};

s32 timer_bar_alpha[1] = {0}; /* D_L01_0025CD04 */

f32 timer_bar_width[1] = {0}; /* D_L01_0025CD08 */

s32 one_liner_box_widget[1] = {0}; /* D_L01_0025CE7C */

u8 pause_menu_scissoring_enabled[1] = {0}; /* D_L01_0025CE8C */

tPAUSEMENU_NODESlot simple_menu_map_item[1] = {
#include "data_inc/D_L01_0025E3A0.inc"
};

tPAUSEMENU_NODESlot simple_menu_options_item[1] = {
#include "data_inc/D_L01_0025E488.inc"
};

tPAUSEMENU_NODESlot simple_menu_restart_item[1] = {
#include "data_inc/D_L01_0025E570.inc"
};

tPAUSEMENU_NODESlot simple_menu_galactic_map_item[1] = {
#include "data_inc/D_L01_0025E658.inc"
};

tPAUSEMENU_NODESlot simple_menu_special_item[1] = {
#include "data_inc/D_L01_0025E740.inc"
};

PauseMenuNodeAddress simple_menu_items[6] = {
#include "data_inc/D_L01_0025E828.inc"
};

tPAUSEMENUSlot simple_menu[1] = {
#include "data_inc/D_L01_0025E840.inc"
};

/* Texts of the stages of the mission type. */
u32 first_mission_type_stages[6] = {
#include "data_inc/D_L01_0025EE78.inc"
};

/* Texts of the stages of the mission type. */
u32 second_mission_type_stages[10] = {
#include "data_inc/D_L01_0025EE90.inc"
};

/* Texts of the stages of the mission type. */
u32 third_mission_type_stages[6] = {
#include "data_inc/D_L01_0025EEB8.inc"
};

/* Texts of the stages of the mission type. */
u32 fourth_mission_type_stages[4] = {
#include "data_inc/D_L01_0025EED0.inc"
};

/* Texts of the stages of the mission type. */
u32 fifth_mission_type_stages[8] = {
#include "data_inc/D_L01_0025EEE0.inc"
};

/* Place of a cursor piece on its circle. */
u32 planet_cursor_first_step[1] = {0}; /* D_L01_002623A0 */

/* Place of a cursor piece on its circle. */
u32 planet_cursor_second_step[1] = {
#include "data_inc/D_L01_002623A4.inc"
};

/* Place of a cursor piece on its circle. */
u32 planet_cursor_third_step[1] = {
#include "data_inc/D_L01_002623A8.inc"
};

/* Place of a cursor piece on its circle. */
u32 planet_cursor_fourth_step[1] = {
#include "data_inc/D_L01_002623AC.inc"
};

u32 galactic_map_mission_count[2] = {0}; /* D_L01_002623B0 */

DataAddress help_log_menu_buffer[1] = {0}; /* D_L01_00262928 */

s32 help_log_repeat_delay[1] = {
#include "data_inc/D_L01_0026292C.inc"
};

DataAddress help_log_last_item[1] = {0}; /* D_L01_00262930 */

u8 loading_can_proceed[1] = {0}; /* D_L01_00262934 */

DataAddress missions_menu_buffer[1] = {0}; /* D_L01_0026305C */

s32 missions_page[1] = {
#include "data_inc/D_L01_00263060.inc"
};

DataAddress missions_last_item[1] = {0}; /* D_L01_00263064 */

s32 in_game_save_state[1] = {0}; /* D_L01_002630F8 */

s32 old_save_step[1] = {0}; /* D_L01_00263694 */

CallbackAddress no_screen_condition_callback[1] = {0}; /* D_L01_00263698 */

CallbackAddress no_screen_action_callback[1] = {0}; /* D_L01_0026369C */

CallbackAddress no_screen_render_callback[1] = {0}; /* D_L01_002636A0 */

DataAddress prompt_queue_controller_context[1] = {0}; /* D_L01_002636A4 */

TextAddress paused_prompt_text[1] = {0}; /* D_L01_002636AC */

TextAddress paused_prompt_second_text[1] = {0}; /* D_L01_002636B0 */

s32 paused_prompt_active[1] = {0}; /* D_L01_002636B4 */

u8 paused_prompt_done[4] = {0}; /* D_L01_002636B8 */

CallbackAddress paused_prompt_exit_callback[1] = {0}; /* D_L01_002636BC */

u8 quick_select_screen_enabled[8] = {0}; /* D_L01_002636C8 */

/* Icons of the four directions of the quick select ring. */
u32 quick_select_icons[4] = {
#include "data_inc/D_L01_00263710.inc"
};

/* Name texts of the four directions of the quick select ring. */
s32 quick_select_names[4] = {
#include "data_inc/D_L01_00263720.inc"
};

/* Color cycle of the cursor on the quick select ring. */
tHUDCYCLEFX quick_select_color_cycle[1] = {
#include "data_inc/D_L01_00263730.inc"
};

/* Map buffer that holds the items of the cheats menu. */
DataAddress game_cheats_buffer[1] = {0}; /* D_L01_00263DE8 */

/* Updates to wait before a held direction repeats. */
s32 game_cheats_repeat_delay[1] = {
#include "data_inc/D_L01_00263DEC.inc"
};

/* Map buffer that holds the items of the skill point menu. */
DataAddress skill_points_buffer[1] = {0}; /* D_L01_00265460 */

/* Updates to wait before a held direction repeats. */
s32 skill_points_repeat_delay[1] = {
#include "data_inc/D_L01_00265464.inc"
};

/* Menu item whose description is on display. */
DataAddress skill_points_last_item[1] = {0}; /* D_L01_00265468 */

u8 skill_points_show_all[1] = {0}; /* D_L01_0026546C */

/* Map buffer that holds the items of the movie menu. */
DataAddress cinematics_buffer[2] = {0}; /* D_L01_00265470 */

/* Title, level and picture of each movie. */
CinematicInfo cinematic_infos[49] = {
#include "data_inc/D_L01_00265478.inc"
};

/* Updates that the memory card picture stays on screen. */
u32 memory_card_overlay_frames[1] = {0}; /* D_L01_0026A5E0 */

/* Opacity of the memory card picture. */
u32 memory_card_overlay_alpha[1] = {0}; /* D_L01_0026A5E4 */

/* Value that the rotating picture is drawn with. */
f32 memory_card_overlay_angle[SIZE_memory_card_overlay_angle] = {0}; /* D_L01_0026A5F0 */

/* Widgets of the two memory card pictures. */
s32 memory_card_overlay_widgets[2] = {
#include "data_inc/D_L01_0026A5F8.inc"
};

/* Names of the asset groups of a level. */
TextAddress asset_group_names[14] = {
#include "data_inc/D_L01_0026A620.inc"
};

/* Instance that was found for the definition. */
DataAddress light_model_last_instance[1] = {0}; /* D_L01_0026A664 */

/* Definition whose instance was searched last. */
DataAddress light_model_last_definition[2] = {0}; /* D_L01_0026A668 */

/* Largest drop of a character below the line. */
s32 font_max_drop[2] = {0}; /* D_L01_0026A740 */

u8 mcp_font_textures_registered[4] = {0}; /* D_L01_0026AF48 */

/* Color that the text starts with and returns to. */
u32 mcp_font_color[1] = {
#include "data_inc/D_L01_0026AF4C.inc"
};

/* Color and size of an ink mark over its life. */
DECAL_RampKey ink_decal_keys[4] = {
#include "data_inc/D_L01_0026BA88.inc"
};

/* Stain that a small blob leaves. */
DECAL_CSRampConfig cone_ink_blob_decal[1] = {
#include "data_inc/D_L01_0026BB58.inc"
};

DataAddress flashlight_sphere_vertices[1] = {0}; /* D_L01_0026CB90 */

s32 flashlight_sphere_vertex_count[1] = {0}; /* D_L01_0026CB94 */

/* Requests the render callback of the flashlight code. */
u8 flashlight_callback_pending[1] = {
#include "data_inc/D_L01_0026CB98.inc"
};

u8 splash_is_ready[SIZE_splash_is_ready] = {0}; /* D_L01_0026CB99 */

u32 spotlight_cylinder_vertices[1] = {0}; /* D_L01_0026CB9C */

s32 spotlight_cylinder_vertex_count[1] = {0}; /* D_L01_0026CBA0 */

/* Strip that closes the cylinders. */
u32 spotlight_end_vertices[1] = {0}; /* D_L01_0026CBA4 */

s32 spotlight_end_vertex_count[1] = {0}; /* D_L01_0026CBA8 */

/* Requests the render callback of the spotlight code. */
u8 spotlight_callback_pending[1] = {
#include "data_inc/D_L01_0026CBAC.inc"
};

/* Switch that replaces the random buttons of a takedown. */
s32 stealth_take_down_same_buttons[1] = {0}; /* D_L01_0026CC2C */

s32 laser_bolt_troupe_count[1] = {0}; /* D_L01_0026CD60 */

u32 night_watchman_light_material[1] = {0}; /* D_L01_0026D0BC */

/* Distance behind the light radius where the cone starts to fade. */
f32 night_watchman_light_fade_margin[1] = {
#include "data_inc/D_L01_0026D0C0.inc"
};

/* Distance where the cone is faded. */
f32 night_watchman_light_fade_end[1] = {
#include "data_inc/D_L01_0026D0C4.inc"
};

/* Types that are tracked as projectiles. */
u32 projectile_type_count[1] = {0}; /* D_L01_0026D0C8 */

/* Blobs that were emitted so far. */
s32 ink_blob_count[SIZE_ink_blob_count] = {0}; /* D_L01_0026D0CC */

/* Particle and decal systems of the ink. */
s32 ink_systems[4] = {
#include "data_inc/D_L01_0026D0D0.inc"
};

DECAL_CircleVolume ink_decal_circle[1] = {
#include "data_inc/D_L01_0026D0E0.inc"
};

/* Number of the audio events in use. */
s32 audio_event_count[1] = {0}; /* D_L01_00279720 */

FIRECRACKER_SortedTrailConfig firecracker_trail_config_0[1] = {
#include "data_inc/D_L01_0027D868.inc"
};

FIRECRACKER_SortedTrailConfig firecracker_trail_config_1[1] = {
#include "data_inc/D_L01_0027D9A0.inc"
};

FIRECRACKER_SortedTrailConfig firecracker_trail_config_2[1] = {
#include "data_inc/D_L01_0027DAD8.inc"
};

/* Settings of a built-in trail. */
FIRECRACKER_SortedTrailConfig firecracker_trail_config_3[1] = {
#include "data_inc/D_L01_0027DC10.inc"
};

s32 healthup_init_guard[1] = {0}; /* D_L01_0027DE24 */

/* Lets the changes of the right arm animation go to the log. */
u8 right_arm_animation_log_enabled[8] = {0}; /* D_L01_0027DE48 */

/* Next slot of the ring of name buffers. */
u32 bog_signature_name_index[1] = {0}; /* D_L01_0027DE64 */

/* Expression of the recorded error, or null without a position. */
TextAddress errmsg_failed_expression[1] = {0}; /* D_L01_0027DEB4 */

/* Name of the default log file. */
char log_file_name[256] = {
#include "data_inc/D_L01_0027DEB8.inc"
};

/* File that the archive loader has open. */
DataAddress wad_load_file[2] = {0}; /* D_L01_0027DFB8 */

/* Returned for a positive number when the help texts have negative ones. */
char help_text_wrong_sign[16] = {
#include "data_inc/D_L01_0027E2A8.inc"
};

u8 on_screen_keyboard_error[4] = {0}; /* D_L01_0027E2D0 */

s32 on_screen_keyboard_state[1] = {0}; /* D_L01_0027E2D4 */

/* Set at the first update of a request. */
u8 on_screen_keyboard_started[SIZE_on_screen_keyboard_started] = {0}; /* D_L01_0027E2D8 */

/* Next entry of the list of destructors. */
DataAddress global_destructor_cursor[] = {
#include "data_inc/D_L01_0027E2E0.inc"
};

/* Function that gives the state of the exception handling. */
CallbackAddress exception_context_getter[1] = {
#include "data_inc/D_L01_0027E2E8.inc"
};

TextAddress texture_border_mode_name[1] = {
#include "data_inc/D_L01_0027E90C.inc"
};

/* Center of each face of a box of size one. */
Vec3 box_face_centers[6] = {
#include "data_inc/D_L01_00280270.inc"
};

/* Kind of disc, or a negative number before the first look. */
s32 disc_media_mode[1] = {
#include "data_inc/D_L01_00280300.inc"
};

u32 pad_library_started[1] = {0}; /* D_L01_00280318 */

/* Names of the exceptions of the processor. */
TextAddress cpu_exception_names[14] = {
#include "data_inc/D_L01_00280438.inc"
};

char graph_library_identifier[16] = {
#include "data_inc/D_L01_002805C0.inc"
};

char dma_library_identifier[16] = {
#include "data_inc/D_L01_002805F0.inc"
};

char pad_library_identifier[16] = {
#include "data_inc/D_L01_00280628.inc"
};

/* Identifier of the console, read once. */
s8 module_scf_identifier[16] = {0}; /* D_L01_002823D0 */

/* Names of the members of the animation records. */
char animation_member_names[648] = {
#include "data_inc/D_L01_0028D7F0.inc"
};

/* Path of the source file and the name of a function. */
char movie_base_source_path[120] = {
#include "data_inc/D_L01_0028DCC8.inc"
};

char create_allocator_name[16] = {
#include "data_inc/D_L01_0028E478.inc"
};

/* Spring that turns a launched character. */
SpringParamsSlot launch_turn_spring[1] = {
#include "data_inc/D_L01_0028FF80.inc"
};

char command_line_apctl_option[8] = {
#include "data_inc/D_L01_002919E8.inc"
};

char command_line_adhoc_option[8] = {
#include "data_inc/D_L01_002919F0.inc"
};

char command_line_im_option[8] = {
#include "data_inc/D_L01_002919F8.inc"
};

char command_line_dm_option[8] = {
#include "data_inc/D_L01_00291A00.inc"
};

char command_line_ctf_option[8] = {
#include "data_inc/D_L01_00291A08.inc"
};

/* Path of the source file and the names of its functions. */
char input_source_path[232] = {
#include "data_inc/D_L01_00291A70.inc"
};

/* Names of the members of the animation records. */
char animation_level_member_names[536] = {
#include "data_inc/D_L01_00291CD8.inc"
};

char init_event[8] = {
#include "data_inc/D_L01_00292500.inc"
};

char overlay_render_target_name[24] = {
#include "data_inc/D_L01_00292508.inc"
};

char init_animation_event[24] = {
#include "data_inc/D_L01_00292520.inc"
};

char init_level_def_event[24] = {
#include "data_inc/D_L01_00292538.inc"
};

char load_level_xml_event[8] = {
#include "data_inc/D_L01_00292550.inc"
};

char levels_xml_path[24] = {
#include "data_inc/D_L01_00292558.inc"
};

char init_draw_objects_event[16] = {
#include "data_inc/D_L01_00292588.inc"
};

char init_memory_card_event[16] = {
#include "data_inc/D_L01_00292598.inc"
};

char load_global_archive_event[16] = {
#include "data_inc/D_L01_002925A8.inc"
};

char load_level_archive_event[24] = {
#include "data_inc/D_L01_002925B8.inc"
};

char init_audio_event[16] = {
#include "data_inc/D_L01_002925D0.inc"
};

char load_level_event[16] = {
#include "data_inc/D_L01_002925E0.inc"
};

/* Turns the first axis of the projection and clip matrices. */
Matrix clip_mirror_matrix[1] = {
#include "data_inc/D_L01_002933D8.inc"
};

/* Buttons of the cheat in their order. */
u32 dallas_cheat_buttons[8] = {
#include "data_inc/D_L01_00293E70.inc"
};

CursorMotion cursor_motion[1] = {
#include "data_inc/D_L01_002945C0.inc"
};

u32 global_sounds[12] = {
#include "data_inc/D_L01_002945D0.inc"
};

char mesh_radius_source_text[72] = {
#include "data_inc/D_L01_00298430.inc"
};

/* Largest float; the minimum of the bounds starts with it. */
f32 shrub_bounds_start_minimum[1] = {
#include "data_inc/D_L01_00298548.inc"
};

/* Lowest float; the maximum of the bounds starts with it. */
f32 shrub_bounds_start_maximum[1] = {
#include "data_inc/D_L01_0029854C.inc"
};

char load_bank_source_text[48] = {
#include "data_inc/D_L01_00298798.inc"
};

char hot_spot_render_target_name[16] = {
#include "data_inc/D_L01_0029C050.inc"
};

/* Names of the steps of the spotlight drawing. */
char spotlight_step_names[64] = {
#include "data_inc/D_L01_0029C060.inc"
};

char fixed_list_insert_source_text[192] = {
#include "data_inc/D_L01_0029C558.inc"
};

char fixed_list_full_message[56] = {
#include "data_inc/D_L01_0029C618.inc"
};

char fixed_list_remove_source_text[144] = {
#include "data_inc/D_L01_0029C650.inc"
};

char fixed_list_empty_message[80] = {
#include "data_inc/D_L01_0029C6E0.inc"
};

char fixed_list_iterator_message[72] = {
#include "data_inc/D_L01_0029C730.inc"
};

char signature_map_name[96] = {
#include "data_inc/D_L01_0029C7E0.inc"
};

char bank_file_map_name[96] = {
#include "data_inc/D_L01_0029C840.inc"
};

char bank_sound_map_name[120] = {
#include "data_inc/D_L01_0029C8A0.inc"
};

/* Bytes of a particle block by block mode. */
s32 particle_block_sizes[4] = {
#include "data_inc/D_L01_0029C968.inc"
};

/* Priority of a particle system by drawing layer group. */
s32 particle_layer_priorities[4] = {
#include "data_inc/D_L01_0029C978.inc"
};

char default_screen_title[24] = {
#include "data_inc/D_L01_0029FBF8.inc"
};

char default_screen_prompt[24] = {
#include "data_inc/D_L01_0029FC10.inc"
};

char default_screen_placeholder[48] = {
#include "data_inc/D_L01_0029FC28.inc"
};

char default_screen_debug_prompt[32] = {
#include "data_inc/D_L01_0029FC58.inc"
};

char default_screen_debug_buttons[] = {
#include "data_inc/D_L01_0029FC78.inc"
};

char old_save_format[16] = {
#include "data_inc/D_L01_002A0200.inc"
};

char label_number_format[8] = {
#include "data_inc/D_L01_002A0250.inc"
};

char skin_compositor_allocator_name[104] = {
#include "data_inc/D_L01_002A07A0.inc"
};

/* Names of the three mod slots before a mod is found. */
s32 mod_shop_empty_names[4] = {
#include "data_inc/D_L01_002A0D58.inc"
};

char battery_percent_format[8] = {
#include "data_inc/D_L01_002A1148.inc"
};

char map_tr0_name[8] = {
#include "data_inc/D_L01_002A1150.inc"
};

char map_tr1_name[8] = {
#include "data_inc/D_L01_002A1158.inc"
};

char map_tr2_name[8] = {
#include "data_inc/D_L01_002A1160.inc"
};

RoundCounterColors round_counter_colors[1] = {
#include "data_inc/D_L01_002A1298.inc"
};

CheatRow cheat_rows[11] = {
#include "data_inc/D_L01_002A1350.inc"
};

char lwmodel_instance_allocator_name[96] = {
#include "data_inc/D_L01_002A2EA8.inc"
};

char lwmodel_def_allocator_name[80] = {
#include "data_inc/D_L01_002A2F08.inc"
};

char lwmodel_dummy_geom_name[16] = {
#include "data_inc/D_L01_002A2F58.inc"
};

ACTOR_Type shrapnel_actor_type[1] = {
#include "data_inc/D_L01_002A2F70.inc"
};

char uber_door_class_name[16] = {
#include "data_inc/D_L01_002AA078.inc"
};

Vec2 splash_ring_uv_end[1] = {
#include "data_inc/D_L01_002AA248.inc"
};

/* Lowest float; the search for the highest object starts with it. */
f32 no_height_found[1] = {
#include "data_inc/D_L01_002AA260.inc"
};

/* Screen height of the button. */
s32 take_down_button_y[1] = {
#include "data_inc/D_L01_002AA2B4.inc"
};

char sleep_job_hint[16] = {
#include "data_inc/D_L01_002AA2B8.inc"
};

char cashout_hint[16] = {
#include "data_inc/D_L01_002AA2C8.inc"
};

char roundhouse_hint[16] = {
#include "data_inc/D_L01_002AA2D8.inc"
};

char bedtime_hint[16] = {
#include "data_inc/D_L01_002AA2E8.inc"
};

char getting_started_hint[24] = {
#include "data_inc/D_L01_002AA2F8.inc"
};

char goodnight_hint[16] = {
#include "data_inc/D_L01_002AA310.inc"
};

char sleep_tight_hint[16] = {
#include "data_inc/D_L01_002AA320.inc"
};

char bolt1_form_name[8] = {
#include "data_inc/D_L01_002AA5B8.inc"
};

char nut1_form_name[8] = {
#include "data_inc/D_L01_002AA5C0.inc"
};

char spring_form_name[8] = {
#include "data_inc/D_L01_002AA5C8.inc"
};

char micro_bot_form_name[16] = {
#include "data_inc/D_L01_002AA730.inc"
};

char wad_name_format[8] = {
#include "data_inc/D_L01_002AA9D0.inc"
};

ACTOR_Type flying_car_actor_type[1] = {
#include "data_inc/D_L01_002ABED0.inc"
};

InkBlobConfig cone_ink_blob[1] = {
#include "data_inc/D_L01_002AC058.inc"
};

ACTOR_Type flashlight_actor_type[1] = {
#include "data_inc/D_L01_002AE878.inc"
};

ACTOR_Type splash_actor_type[1] = {
#include "data_inc/D_L01_002AE8A0.inc"
};

ACTOR_Type spotlight_actor_type[1] = {
#include "data_inc/D_L01_002AE8C8.inc"
};

/* Pad button and picture of each prompt. */
ButtonIcon take_down_buttons[4] = {
#include "data_inc/D_L01_002AE988.inc"
};

ACTOR_Type laser_bolt_actor_type[1] = {
#include "data_inc/D_L01_002AEAA0.inc"
};

VectorSlot night_watchman_spotlight_offset[1] = {
#include "data_inc/D_L01_002AED00.inc"
};

VectorSlot night_watchman_card_offset[1] = {
#include "data_inc/D_L01_002AED10.inc"
};

ACTOR_Type kaboom_actor_type[1] = {
#include "data_inc/D_L01_002AED20.inc"
};

ACTOR_Type kaboom_directed_actor_type[1] = {
#include "data_inc/D_L01_002AED48.inc"
};

InkDripConfig cone_ink_drip[1] = {
#include "data_inc/D_L01_002AF068.inc"
};

/* Assert texts of the inline functions of the input device. */
char input_device_static_text[232] = {
#include "data_inc/D_L01_002B4D58.inc"
};

ACTOR_Type firecracker_actor_type[1] = {
#include "data_inc/D_L01_002B69E8.inc"
};

ACTOR_Type firecracker_directed_actor_type[1] = {
#include "data_inc/D_L01_002B6A10.inc"
};

ACTOR_Type firecracker_trail_actor_type[1] = {
#include "data_inc/D_L01_002B6A60.inc"
};

char disable_arm_debug_text[16] = {
#include "data_inc/D_L01_002B8958.inc"
};

char new_arm_anim_debug_text[16] = {
#include "data_inc/D_L01_002B8968.inc"
};

char enable_arm_debug_text[16] = {
#include "data_inc/D_L01_002B8990.inc"
};

char bounce_name[8] = {
#include "data_inc/D_L01_002B89A0.inc"
};

/* Place of the second gadget in the hand of the player. */
VectorSlot second_gun_offset[1] = {
#include "data_inc/D_L01_002B89A8.inc"
};

/* Text for a signature that has no name. */
char signature_hex_format[16] = {
#include "data_inc/D_L01_002BA7B8.inc"
};

/* Mark at the start of a signature name file. */
char bog_file_mark[8] = {
#include "data_inc/D_L01_002BA7C8.inc"
};

char binary_read_mode[8] = {
#include "data_inc/D_L01_002BA850.inc"
};

/* Next corner of a triangle; the front end has the same words for the start points of a file seek. */
s32 next_corner_order[4] = {
#include "data_inc/D_L01_002BA878.inc"
};

char config_integer_scan_format[8] = {
#include "data_inc/D_L01_002BA8B0.inc"
};

/* Where an error message comes from: text, file, line and function. */
char error_location_format[24] = {
#include "data_inc/D_L01_002BAFD0.inc"
};

char log_erase_mode[8] = {
#include "data_inc/D_L01_002BAFE8.inc"
};

char log_append_mode[8] = {
#include "data_inc/D_L01_002BAFF0.inc"
};

char log_line_format[8] = {
#include "data_inc/D_L01_002BAFF8.inc"
};

char wad_unpack_buffer_log_format[48] = {
#include "data_inc/D_L01_002BB138.inc"
};

/* Mark at the start of a compressed file. */
char wad_compressed_mark[8] = {
#include "data_inc/D_L01_002BB168.inc"
};

char wad_alloc_buffer_log_format[40] = {
#include "data_inc/D_L01_002BB170.inc"
};

char global_wad_path[32] = {
#include "data_inc/D_L01_002BB198.inc"
};

char single_player_text[16] = {
#include "data_inc/D_L01_002BB1B8.inc"
};

char single_player_wad_path[40] = {
#include "data_inc/D_L01_002BB1C8.inc"
};

/* Names of the five effects that are drawn over the picture. */
char post_process_effect_names[56] = {
#include "data_inc/D_L01_002BB1F0.inc"
};

char texture_set_map_signature[104] = {
#include "data_inc/D_L01_002BB5E0.inc"
};

/* Turns end points and tangents into the terms of a cubic curve. */
Matrix hermite_basis_matrix[1] = {
#include "data_inc/D_L01_002BB648.inc"
};

char disc_file_read_mode[8] = {
#include "data_inc/D_L01_002BD0E8.inc"
};

/* Mark at the start of a packed file. */
char file_packer_mark[8] = {
#include "data_inc/D_L01_002BD0F0.inc"
};

/* Empty augmentation text of an exception frame. */
s8 eh_frame_plain_augmentation[8] = {0}; /* D_L01_002BD2C0 */

/* Augmentation text of the old exception frames. */
s8 eh_frame_old_augmentation[8] = {
#include "data_inc/D_L01_002BD2C8.inc"
};

/* Name of the exception for a failed allocation. */
char bad_alloc_name[16] = {
#include "data_inc/D_L01_002BD390.inc"
};

/* Source file and signature for the messages of the bitmap reader. */
char texture_parse_bmp_assert_text[168] = {
#include "data_inc/D_L01_002BE9B0.inc"
};

/* Marker names of the render target code; no code names them. */
char render_target_marker_texts[56] = {
#include "data_inc/D_L01_002BFF68.inc"
};

/* Marker names of the stencil shadow passes; no code names them. */
char stencil_shadow_marker_texts[64] = {
#include "data_inc/D_L01_002C0100.inc"
};

char opaque_render_list_name[8] = {
#include "data_inc/D_L01_002C0150.inc"
};

char panorama_render_list_name[16] = {
#include "data_inc/D_L01_002C0158.inc"
};

char pre_shadow_render_list_name[16] = {
#include "data_inc/D_L01_002C0168.inc"
};

char first_translucent_render_list_name[16] = {
#include "data_inc/D_L01_002C0178.inc"
};

char second_translucent_render_list_name[16] = {
#include "data_inc/D_L01_002C0188.inc"
};

char first_effects_render_list_name[16] = {
#include "data_inc/D_L01_002C0198.inc"
};

char post_shadow_render_list_name[16] = {
#include "data_inc/D_L01_002C01A8.inc"
};

char interface_render_list_name[8] = {
#include "data_inc/D_L01_002C01B8.inc"
};

char post_primitive_render_list_name[16] = {
#include "data_inc/D_L01_002C01C0.inc"
};

/* Names of post processes that no code names. */
char post_process_names[48] = {
#include "data_inc/D_L01_002C1E58.inc"
};

char vector_log_first_word_format[8] = {
#include "data_inc/D_L01_002C1E88.inc"
};

char vector_log_middle_word_format[8] = {
#include "data_inc/D_L01_002C1E90.inc"
};

char vector_log_last_word_format[16] = {
#include "data_inc/D_L01_002C1E98.inc"
};

char vector_log_line_end[8] = {
#include "data_inc/D_L01_002C1EA8.inc"
};

/* Code of a compressed texture format, compared as one word. */
char dxt1_format_code[8] = {
#include "data_inc/D_L01_002C24E0.inc"
};

/* Code of a compressed texture format, compared as one word. */
char dxt2_format_code[8] = {
#include "data_inc/D_L01_002C24E8.inc"
};

/* Code of a compressed texture format, compared as one word. */
char dxt3_format_code[8] = {
#include "data_inc/D_L01_002C24F0.inc"
};

/* Code of a compressed texture format, compared as one word. */
char dxt4_format_code[8] = {
#include "data_inc/D_L01_002C24F8.inc"
};

/* Code of a compressed texture format, compared as one word. */
char dxt5_format_code[8] = {
#include "data_inc/D_L01_002C2500.inc"
};

/* Code at the start of a texture file, compared as one word. */
char dds_file_code[8] = {
#include "data_inc/D_L01_002C2508.inc"
};

/* Mask of each pixel in a row of color indices. */
s32 dxt_index_masks[4] = {
#include "data_inc/D_L01_002C2510.inc"
};

/* Shift of each pixel in a row of color indices. */
s32 dxt_index_shifts[4] = {
#include "data_inc/D_L01_002C2520.inc"
};

/* Names of sub mesh fields that no code names. */
char sub_mesh_field_names[208] = {
#include "data_inc/D_L01_002C26B0.inc"
};

/* Text whose hash the renderer keeps to know the profile. */
char shadow_profile_key[8] = {
#include "data_inc/D_L01_002C2BE0.inc"
};

char diffuse_profile_key[8] = {
#include "data_inc/D_L01_002C2BE8.inc"
};

char debug_profile_key[8] = {
#include "data_inc/D_L01_002C2BF0.inc"
};

char prim_txr_profile_key[8] = {
#include "data_inc/D_L01_002C2BF8.inc"
};

char env_map_profile_key[8] = {
#include "data_inc/D_L01_002C2C00.inc"
};

/* Marker name that no code names. */
char animation_marker_text[16] = {
#include "data_inc/D_L01_002C47E8.inc"
};

char animation_library_map_name[104] = {
#include "data_inc/D_L01_002C4C90.inc"
};

char avec3_dump_format[24] = {
#include "data_inc/D_L01_002C64A8.inc"
};

char avec4_dump_format[32] = {
#include "data_inc/D_L01_002C64C0.inc"
};

char matrix_dump_line_end[8] = {
#include "data_inc/D_L01_002C64E0.inc"
};

/* Names of texture fields that no code names. */
char texture_info_field_names[56] = {
#include "data_inc/D_L01_002C6CD8.inc"
};

char spline_map_name[96] = {
#include "data_inc/D_L01_002C6D10.inc"
};

char unknown_disc_type_format[80] = {
#include "data_inc/D_L01_002C8370.inc"
};

char iop_image_path[24] = {
#include "data_inc/D_L01_002C83C0.inc"
};

char serial_port_module_name[16] = {
#include "data_inc/D_L01_002C83D8.inc"
};

char pad_module_name[16] = {
#include "data_inc/D_L01_002C83E8.inc"
};

/* No code names it. */
char dma_sync_failure_text[24] = {
#include "data_inc/D_L01_002C8570.inc"
};

/* No code names it. */
char ee_workaround_text[120] = {
#include "data_inc/D_L01_002C8588.inc"
};

char pad_align_failure_text[48] = {
#include "data_inc/D_L01_002C8748.inc"
};

char pad_align_warning_text[40] = {
#include "data_inc/D_L01_002C8778.inc"
};

char malloc_stats_max_system_format[32] = {
#include "data_inc/D_L01_002C88D8.inc"
};

char malloc_stats_system_format[32] = {
#include "data_inc/D_L01_002C88F8.inc"
};

char malloc_stats_in_use_format[32] = {
#include "data_inc/D_L01_002C8918.inc"
};

/* Names of emitter fields that no code names. */
char emitter_field_names[280] = {
#include "data_inc/D_L01_002CAE10.inc"
};

/* Names of emitter chunk fields that no code names. */
char emitter_chunk_field_names[184] = {
#include "data_inc/D_L01_002CAF30.inc"
};

char skeleton_dump_title_format[24] = {
#include "data_inc/D_L01_002CB738.inc"
};

char skeleton_dump_index_format[16] = {
#include "data_inc/D_L01_002CB750.inc"
};

/* Header texts and a marker name; no code names them. */
char engine_update_header_texts[5400] = {
#include "data_inc/D_L01_002CE068.inc"
};

/* Remainders of each byte value for the check sum. */
u64 crc_table[2048] = {
#include "data_inc/D_L01_002CF580.inc"
};

/* High part of the inverse tangent at the four fixed points. */
f32 atanf_high_parts[4] = {
#include "data_inc/D_L01_002D4868.inc"
};

/* Low part of the inverse tangent at the four fixed points. */
f32 atanf_low_parts[4] = {
#include "data_inc/D_L01_002D4878.inc"
};

/* Coefficients of the inverse tangent, then one, the huge value and padding. */
f32 atanf_coefficients[] = {
#include "data_inc/D_L01_002D4888.inc"
};

char acosf_function_name[8] = {
#include "data_inc/D_L01_002D48F8.inc"
};

char asinf_function_name[8] = {
#include "data_inc/D_L01_002D4900.inc"
};

char atan2f_function_name[8] = {
#include "data_inc/D_L01_002D4908.inc"
};

char fmodf_function_name[8] = {
#include "data_inc/D_L01_002D4928.inc"
};

/* Not a number, for a zero divisor. */
DoubleWords fmodf_domain_result[1] = {
#include "data_inc/D_L01_002D4930.inc"
};

char sqrtf_function_name[8] = {
#include "data_inc/D_L01_002D4938.inc"
};

/* Not a number, for a negative argument. */
DoubleWords sqrtf_domain_result[1] = {
#include "data_inc/D_L01_002D4940.inc"
};

f32 atan2f_negative_zero[1] = {
#include "data_inc/D_L01_002D4D04.inc"
};

/* The number one between two zeros of alignment; no code names it. */
f32 fmodf_one[3] = {
#include "data_inc/D_L01_002D4D54.inc"
};

/* Result of an exact division, by sign. */
f32 fmodf_signed_zeros[2] = {
#include "data_inc/D_L01_002D4D60.inc"
};

/* Digits of two over pi. */
s32 rem_pio2f_two_over_pi[198] = {
#include "data_inc/D_L01_002D4D68.inc"
};

/* Words of the multiples of half pi. */
s32 rem_pio2f_multiple_words[58] = {
#include "data_inc/D_L01_002D5080.inc"
};

u64 ceil_huge[1] = {
#include "data_inc/D_L01_002D5348.inc"
};

/* Double value added to raise the inexact flag. */
u64 floor_huge[1] = {
#include "data_inc/D_L01_002D5350.inc"
};

/* Two scale factors, then the factors for an overflow and an underflow. */
u64 scalbn_constants[4] = {
#include "data_inc/D_L01_002D5368.inc"
};

/* Double value for an underflow. */
u64 scalbn_tiny[1] = {
#include "data_inc/D_L01_002D5388.inc"
};

/* Double value for an overflow. */
u64 scalbn_huge[1] = {
#include "data_inc/D_L01_002D5390.inc"
};

/* Two scale factors, then the values for an overflow and an underflow. */
f32 scalbnf_constants[4] = {
#include "data_inc/D_L01_002D5398.inc"
};

char cd_rom_version_path[16] = {
#include "data_inc/D_L01_002D56E8.inc"
};

/* Days of each month. */
s8 cd_clock_month_days[16] = {
#include "data_inc/D_L01_002D56F8.inc"
};

/* Length in bits of every byte value. */
u8 udivdi3_bit_lengths[256] = {
#include "data_inc/D_L01_002D5708.inc"
};

/* Length in bits of every byte value. */
u8 umoddi3_bit_lengths[256] = {
#include "data_inc/D_L01_002D5808.inc"
};

/* Debug texts of the controller input: file names, functions and expressions. */
char ps2_input_debug_texts[1072] = {
#include "data_inc/D_L02_002470D8.inc"
};

/* Which of the reaches the next test takes. */
s32 ledge_grab_probe_index[2] = {0}; /* D_L03_00296A38 */

s32 swim_splash_system[1] = {
#include "data_inc/D_L03_00296A88.inc"
};

/* Particle system of the second ring of splashes of the swimmer. */
s32 swim_second_splash_system[1] = {
#include "data_inc/D_L03_00296A8C.inc"
};

/* Index of the last drawn segment of the current trail strip. */
s32 electric_last_segment[1] = {0}; /* D_L03_00296D70 */

s32 explosion_smoke_flash_system[1] = {
#include "data_inc/D_L03_00296D74.inc"
};

s32 explosion_cloud_system[1] = {
#include "data_inc/D_L03_00296D78.inc"
};

s32 explosion_dust_system[1] = {
#include "data_inc/D_L03_00296D7C.inc"
};

s32 explosion_glare_system[1] = {
#include "data_inc/D_L03_00296D80.inc"
};

DECAL_ThreeKeyRamp scorch_mark_default_ramp_keys[1] = {
#include "data_inc/D_L03_00297470.inc"
};

DECAL_RampKey flingy_goo_splat_ramp_keys[4] = {
#include "data_inc/D_L03_00297B20.inc"
};

DECAL_CSRampConfig flingy_goo_splat_ramp[1] = {
#include "data_inc/D_L03_00297BB0.inc"
};

DECAL_CircleVolume flingy_goo_splat_volume[1] = {
#include "data_inc/D_L03_00297BD0.inc"
};

char one_frame_memory_full_message[80] = {
#include "data_inc/D_L03_002C1120.inc"
};

char two_frame_memory_full_message[80] = {
#include "data_inc/D_L03_002C1170.inc"
};

/* Pyramid in front of the aim in which hooks are collected. */
Vec3 hookshot_search_size[2] = {
#include "data_inc/D_L03_002D3808.inc"
};

VectorSlot zip_line_search_extent[1] = {
#include "data_inc/D_L03_002D38C0.inc"
};

/* Class that the hero looks for before a zip line. */
char zip_line_controller_search_name[24] = {
#include "data_inc/D_L03_002D38D0.inc"
};

char suck_cannon_vortex_update_profile_name[16] = {
#include "data_inc/D_L03_002D3A18.inc"
};

/* Ends the update and dust blocks of the profiler. */
char suck_cannon_vortex_end_profile_name[16] = {
#include "data_inc/D_L03_002D3A28.inc"
};

char suck_cannon_vortex_dust_profile_name[16] = {
#include "data_inc/D_L03_002D3A38.inc"
};

char suck_cannon_vortex_draw_profile_name[16] = {
#include "data_inc/D_L03_002D3A48.inc"
};

/* Hashed once at start. */
char hookshot_signature_name[12] = {
#include "data_inc/D_L03_002D3F78.inc"
};

/* The center of the second blow of a grinding player. */
VectorSlot rail_attack_second_offset[1] = {
#include "data_inc/D_L03_002D8B38.inc"
};

/* The center of the first blow of a grinding player. */
VectorSlot rail_attack_first_offset[1] = {
#include "data_inc/D_L03_002D8B48.inc"
};

/* The front of a grinding player. */
VectorSlot grind_front_offset[1] = {
#include "data_inc/D_L03_002D8B58.inc"
};

DUST_Config slide_dust[1] = {
#include "data_inc/D_L03_002D8BD8.inc"
};

/* The first ring of drops when he starts to swim. */
SpriteEmitParams swim_start_first_splash[1] = {
#include "data_inc/D_L03_002D8C10.inc"
};

/* The second ring of drops, at a wider angle. */
SpriteEmitParams swim_start_second_splash[1] = {
#include "data_inc/D_L03_002D8C60.inc"
};

/* The first ring of drops while he swims. */
SpriteEmitParams swim_first_splash[1] = {
#include "data_inc/D_L03_002D8CB0.inc"
};

/* The second ring of drops, at a wider angle. */
SpriteEmitParams swim_second_splash[1] = {
#include "data_inc/D_L03_002D8D00.inc"
};

/* The radius of every ring. */
f32 suck_cannon_vortex_radii[8] = {
#include "data_inc/D_L03_002D8EB8.inc"
};

/* The distance from ring to ring. */
f32 suck_cannon_vortex_steps[8] = {
#include "data_inc/D_L03_002D8ED8.inc"
};

/* Used in place of the aim in a preview. */
VectorSlot suck_cannon_vortex_preview_direction[1] = {
#include "data_inc/D_L03_002D8EF8.inc"
};

char jump_pad_class_name[8] = {
#include "data_inc/D_L04_002C8890.inc"
};

char def_dummy_moby_form_name[16] = {
#include "data_inc/D_L04_002CB198.inc"
};

/* The disc that the sparks rise from. */
VectorSlot jump_pad_spark_offset[1] = {
#include "data_inc/D_L04_002CD4A8.inc"
};

ACTOR_Type cubic_laser_actor_type[1] = {
#include "data_inc/D_L05_002392A8.inc"
};

Vec2 cubic_laser_path_start[1] = {0}; /* D_L05_002392D0 */

Vec2 cubic_laser_path_end[1] = {
#include "data_inc/D_L05_002392D8.inc"
};

ACTOR_Type laserboltqwark_actor_type[1] = {
#include "data_inc/D_L05_00239380.inc"
};

/* Motion that drags the specks. */
Vec3 streck_drag_motion[1] = {0}; /* D_L11_00285FB0 */

char acos_function_name[8] = {
#include "data_inc/D_L14_002FF268.inc"
};

/* One, pi, half of pi in two parts, then the coefficients of the rational approximation. */
u64 acos_constants[14] = {
#include "data_inc/D_L14_002FF2F0.inc"
};

/* Pi, as a double. */
u64 acos_pi[1] = {
#include "data_inc/D_L14_002FF360.inc"
};

char goo_slinger_form_name[16] = {
#include "data_inc/D_L16_002B6A78.inc"
};

char goo_slinger_bomb_form_name[16] = {
#include "data_inc/D_L16_002B6A88.inc"
};

char sticky_bomb_class_name[16] = {
#include "data_inc/D_L17_0022E5C8.inc"
};

/* Shared race sounds of the canal level. */
u32 race_shared_canal_sounds[12] = {
#include "data_inc/D_L17_00231178.inc"
};

/* Shared race sounds of the other levels. */
u32 race_shared_sounds[12] = {
#include "data_inc/D_L17_002311A8.inc"
};

char level07_wheel_support_form_name_l20[24] = {
#include "data_inc/D_L20_0023DBD0.inc"
};

s32 gcspickup_hud_flash_scale[1] = {
#include "data_inc/D_L24_00226B1C.inc"
};

GCSPICKUPMODEL_Config gcspickupmodel_configs[2] = {
#include "data_inc/D_L24_00226B20.inc"
};

char gc_font_form_name[8] = {
#include "data_inc/D_L24_0025A5E8.inc"
};

GCSFRAG_Config gcsasteroid_fragment_config[1] = {
#include "data_inc/D_L24_0025AC08.inc"
};

ACTOR_Type gcsasteroid_actor_type[1] = {
#include "data_inc/D_L24_0025AC30.inc"
};

ColliderCallbacks gcsasteroid_callbacks_without_mesh[1] = {
#include "data_inc/D_L24_0025AC58.inc"
};

ColliderCallbacks gcsasteroid_mesh_callbacks[1] = {
#include "data_inc/D_L24_0025AC80.inc"
};

GCSFRAG_Config gcsletter_fragment_config[1] = {
#include "data_inc/D_L24_0025B7D8.inc"
};

ActorStateSet gcsletter_state_set[1] = {
#include "data_inc/D_L24_0025B800.inc"
};
