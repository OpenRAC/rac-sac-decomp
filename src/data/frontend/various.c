/* Function to call at the end of the movie. */
CallbackAddress frontend_movie_done_callback[1] = {0}; /* D_FE_000F0128 */

/* Argument of the function to call at the end of the movie. */
u32 frontend_movie_done_argument[2] = {
#include "data_inc/D_FE_000F012C.inc"
};

u8 frontend_movie_skippable[4] = {0}; /* D_FE_000F013C */

/* Level to change to, a negative number when there is none. */
s32 frontend_pending_level[1] = {
#include "data_inc/D_FE_000F04AC.inc"
};

/* Set by the first frame of the game mode loop. */
u8 frontend_game_mode_loop_started[1] = {0}; /* D_FE_000F04D1 */

/* Frames until the fade to black before a level change. */
s32 frontend_level_change_countdown[1] = {0}; /* D_FE_000F04D4 */

/* Frames of unchanged input after which the start button is pressed by itself. */
u32 frontend_controller_idle_limit[1] = {
#include "data_inc/D_FE_000F4E08.inc"
};

/* Name hash of the sound bank by level. */
u32 frontend_level_sound_bank_signatures[31] = {
#include "data_inc/D_FE_000F4F00.inc"
};

u8 frontend_memcard_notice_fade_out_step[1] = {
#include "data_inc/D_FE_000FC804.inc"
};

u8 frontend_memcard_notice_fade_in_step[3] = {
#include "data_inc/D_FE_000FC805.inc"
};

s32 frontend_memcard_notice_max_opacity[1] = {
#include "data_inc/D_FE_000FC808.inc"
};

/* World with the common assets. */
DataAddress front_end_world[1] = {0}; /* D_FE_00105330 */

tPAUSEMENU_NODESlot main_menu_new_game_item[1] = {
#include "data_inc/D_FE_00105400.inc"
};

tPAUSEMENU_NODESlot main_menu_options_item[1] = {
#include "data_inc/D_FE_001055D0.inc"
};

DataAddress main_menu_items[4] = {
#include "data_inc/D_FE_001056B8.inc"
};

/* Memory for the entries of the menu. */
u32 frontend_cheats_menu_memory[2048] = {0}; /* D_FE_00105778 */

/* Text to write in the next frame. */
s32 frontend_cheats_pending_text[2] = {0}; /* D_FE_00107778 */

LevelListEntry frontend_cheats_level_list[30] = {
#include "data_inc/D_FE_00107780.inc"
};

/* Names of the asset groups of a level. */
TextAddress front_end_asset_group_names[14] = {
#include "data_inc/D_FE_001087B8.inc"
};

/* Text returned for a request of no text. */
char frontend_missing_text[16] = {
#include "data_inc/D_FE_00108880.inc"
};

char frontend_update_loop_block_name[24] = {
#include "data_inc/D_FE_00114BB0.inc"
};

char frontend_sound_update_block_name[16] = {
#include "data_inc/D_FE_00114BD8.inc"
};

/* File tried first for the common assets of the front end. */
char frontend_common_cooked_world_path[32] = {
#include "data_inc/D_FE_0011ADF0.inc"
};

/* File tried when the cooked one is missing. */
char frontend_common_world_path[24] = {
#include "data_inc/D_FE_0011AE10.inc"
};

/* Identifiers of the own sound bank of each level. */
u32 frontend_level_sound_bank_ids[34] = {
#include "data_inc/D_FE_0011B6D8.inc"
};

SoundTrackEntry frontend_opera_stream_tracks[7] = {
#include "data_inc/D_FE_0011B760.inc"
};

SoundTrackEntry frontend_level_stream_tracks[92] = {
#include "data_inc/D_FE_0011B798.inc"
};

SoundTrackEntry frontend_voice_stream_tracks[402] = {
#include "data_inc/D_FE_0011BA78.inc"
};

char frontend_map_texture_name_0[8] = {
#include "data_inc/D_FE_0011E968.inc"
};

char frontend_map_texture_name_1[8] = {
#include "data_inc/D_FE_0011E970.inc"
};

char frontend_map_texture_name_2[8] = {
#include "data_inc/D_FE_0011E978.inc"
};

char frontend_level_name[16] = {
#include "data_inc/D_FE_001208A8.inc"
};

char frontend_initial_memory_format[32] = {
#include "data_inc/D_FE_001208F8.inc"
};

char frontend_total_memory_format[32] = {
#include "data_inc/D_FE_00120918.inc"
};

char frontend_level_definition_block_name[24] = {
#include "data_inc/D_FE_00120950.inc"
};

char frontend_draw_manager_block_name[16] = {
#include "data_inc/D_FE_00120968.inc"
};

char frontend_memory_card_block_name[24] = {
#include "data_inc/D_FE_00120978.inc"
};

char frontend_global_wad_block_name[16] = {
#include "data_inc/D_FE_00120990.inc"
};

/* Name hashed to the identifier of the HUD sound bank. */
char frontend_global_sound_bank_name[16] = {
#include "data_inc/D_FE_001209B0.inc"
};

/* Screen limits of the cheats menu. */
s32 cheats_menu_limits[4] = {
#include "data_inc/D_FE_00120EC0.inc"
};

/* Line written for each sample point. */
char sample_point_line_format[16] = {
#include "data_inc/D_FE_00125048.inc"
};

/* First word of a line that holds a sample point. */
char sample_point_line_tag[12] = {
#include "data_inc/D_FE_00125058.inc"
};

/* Largest float that marks a number missing from a line. */
f32 sample_point_missing_value[1] = {
#include "data_inc/D_FE_00125064.inc"
};

char sample_file_write_mode[8] = {
#include "data_inc/D_FE_00125068.inc"
};

char occlusion_sample_file_mark[8] = {
#include "data_inc/D_FE_00125070.inc"
};

char vector_file_mark[8] = {
#include "data_inc/D_FE_00125078.inc"
};

char frontend_localization_path[24] = {
#include "data_inc/D_FE_00126CF8.inc"
};

/* Texture of the background picture. */
u32 G_FrontEndBakId[1] = {0}; /* G_FrontEndBakId */

/* Sound bank of the menus. */
u32 SFX_hud_data[8846] = {
#include "data_inc/SFX_hud_data.inc"
};

/* Name hash and texture of each language flag. */
TxtIndex _14DrawObjManager$s_langFlagTxtIndexArray[13] = {
#include "data_inc/_14DrawObjManager$s_langFlagTxtIndexArray.inc"
};

tPAUSEMENU g_LevelStartupMainMenu[1] = {
#include "data_inc/g_LevelStartupMainMenu.inc"
};

/* State to go to once the buffers are cleared. */
s32 g_PostClearBuffer[1] = {
#include "data_inc/g_PostClearBuffer.inc"
};

/* State to go to once the fade is complete. */
s32 g_PostFade[1] = {
#include "data_inc/g_PostFade.inc"
};

/* State that is drawn while the screen fades. */
s32 g_RenderWhileFading[1] = {0}; /* g_RenderWhileFading */

/* State to go to when the player accepts the dialog about an interrupted save. */
s32 g_SleepErrorRetryState[1] = {
#include "data_inc/g_SleepErrorRetryState.inc"
};

/* State of the start-up, a case of its update. */
s32 g_UpdateLoopState[1] = {
#include "data_inc/g_UpdateLoopState.inc"
};

u8 s_MovieSkipped[SIZE_s_MovieSkipped] = {0}; /* s_MovieSkipped */

u8 s_SkipGameUpdate[1] = {0}; /* s_SkipGameUpdate */
