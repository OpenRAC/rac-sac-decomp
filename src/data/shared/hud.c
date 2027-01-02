/* Places of the Hangul letter shapes in the font texture. */
HangulJamoGlyph hangul_jamo_glyphs[51] = {
#include "data_inc/D_L01_00257968.inc"
};

u8 hud_asset_workspace[18432] = {0}; /* D_L01_00257A40 */

/* Text scales that are tried in turn until a text fits. */
f32 hud_text_scales[8] = {
#include "data_inc/D_L01_0025C650.inc"
};

/* Largest drop of all glyphs below the line. */
s32 hud_font_max_drop[1] = {0}; /* D_L01_0025C670 */

u32 hud_target_color[1] = {
#include "data_inc/D_L01_0025C674.inc"
};

u32 hud_font_current_color[1] = {0}; /* D_L01_0025C684 */

/* Lets a print function start with the last color of the one before. */
u8 hud_font_keep_color[SIZE_hud_font_keep_color] = {0}; /* D_L01_0025C688 */

/* Set when the records of the display data carry extra words. */
u8 hud_data_has_extra_words[SIZE_hud_data_has_extra_words] = {0}; /* D_L01_0025C68A */

u8 D_L01_0025C68B[17] = {0}; /* D_L01_0025C68B */

s32 hud_projection_reset_counter[1] = {0}; /* D_L01_0025C69C */

u8 hud_loaded[4] = {
#include "data_inc/D_L01_0025C6A0.inc"
};

DataAddress hud_widget_data[1] = {0}; /* D_L01_0025C6A4 */

u8 hud_use_encoded_text_color[] = {
#include "data_inc/D_L01_0025C6A8.inc"
};

/* Font color that is in use. */
DataAddress hud_font_color_entry[1] = {
#include "data_inc/D_L01_0025C864.inc"
};

u8 hud_debug_screens_active[4] = {0}; /* D_L01_0025C868 */

s32 hud_debug_screen_index[1] = {0}; /* D_L01_0025C86C */

u32 hud_debug_text_color[1] = {
#include "data_inc/D_L01_0025C870.inc"
};

u8 hud_reload_pending[8] = {0}; /* D_L01_0025C874 */

s32 hud_debug_callback_value[1] = {
#include "data_inc/D_L01_0025C87C.inc"
};

/* Frames that the button is held before the quick select opens. */
s32 hud_quick_select_delay[1] = {0}; /* D_L01_0025C880 */

s32 hud_version_message_count[1] = {
#include "data_inc/D_L01_0025C884.inc"
};

u8 hud_debug_health_bar_request[4] = {0}; /* D_L01_0025C888 */

f32 hud_debug_health_bar_value[1] = {
#include "data_inc/D_L01_0025C88C.inc"
};

u8 hud_debug_callback_request[4] = {0}; /* D_L01_0025C890 */

s32 hud_debug_memory_card_request[1] = {0}; /* D_L01_0025C894 */

s32 hud_debug_kill_counter_request[1] = {0}; /* D_L01_0025C898 */

s32 hud_debug_round_counter_request[1] = {0}; /* D_L01_0025C89C */

s32 hud_debug_one_liner_text_id[1] = {0}; /* D_L01_0025C8A0 */

s32 hud_debug_user_data_id[1] = {0}; /* D_L01_0025C8A4 */

s32 hud_debug_help_id[1] = {0}; /* D_L01_0025C8A8 */

s32 hud_debug_gadget_id[1] = {0}; /* D_L01_0025C8AC */

u8 hud_debug_gadget_request[1] = {0}; /* D_L01_0025C8B0 */

u8 hud_debug_gadget_owned[1] = {
#include "data_inc/D_L01_0025C8B1.inc"
};

u8 hud_debug_dialog_enabled[2] = {0}; /* D_L01_0025C8B2 */

u32 hud_debug_dialog_type[1] = {
#include "data_inc/D_L01_0025C8B4.inc"
};

s32 hud_debug_dialog_text_id[1] = {0}; /* D_L01_0025C8B8 */

u8 hud_debug_prompt_request[4] = {0}; /* D_L01_0025C8BC */

s32 hud_debug_prompt_type[1] = {
#include "data_inc/D_L01_0025C8C0.inc"
};

/* Set when the button went down while the quick select was not available. */
u8 hud_quick_select_press_pending[1] = {0}; /* D_L01_0025C8C4 */

u8 hud_debug_sprite_enabled[1] = {0}; /* D_L01_0025C8C5 */

u8 hud_debug_boss_bar_request[1] = {0}; /* D_L01_0025C8C6 */

u8 hud_debug_window_enabled[1] = {0}; /* D_L01_0025C8C7 */

u8 hud_debug_window_init_pending[8] = {
#include "data_inc/D_L01_0025C8C8.inc"
};

HUD_BoundingBox16 hud_debug_window_box[1] = {
#include "data_inc/D_L01_0025C8D0.inc"
};

char hud_debug_window_text_0[24] = {
#include "data_inc/D_L01_0025C8E0.inc"
};

char hud_debug_window_text_1[48] = {
#include "data_inc/D_L01_0025C8F8.inc"
};

char hud_debug_window_text_2[48] = {
#include "data_inc/D_L01_0025C928.inc"
};

char hud_debug_window_text_3[64] = {
#include "data_inc/D_L01_0025C958.inc"
};

char hud_debug_window_text_4[80] = {
#include "data_inc/D_L01_0025C998.inc"
};

char hud_debug_window_text_5[88] = {
#include "data_inc/D_L01_0025C9E8.inc"
};

TextAddress hud_debug_window_texts[6] = {
#include "data_inc/D_L01_0025CA40.inc"
};

s32 hud_debug_window_text_index[1] = {0}; /* D_L01_0025CA58 */

u8 hud_debug_icon_text_enabled[1] = {0}; /* D_L01_0025CA5C */

u8 hud_debug_counters_request[1] = {0}; /* D_L01_0025CA5D */

u8 hud_debug_prompt_show_request[2] = {0}; /* D_L01_0025CA5E */

s32 hud_debug_prompt_countdown[1] = {0}; /* D_L01_0025CA60 */

u8 hud_debug_character[4] = {
#include "data_inc/D_L01_0025CA64.inc"
};

s32 hud_debug_text_id[1] = {0}; /* D_L01_0025CA68 */

u8 hud_debug_font_texture_enabled[1] = {0}; /* D_L01_0025CA6C */

u8 hud_debug_font_window_enabled[3] = {0}; /* D_L01_0025CA6D */

s32 hud_sprite_step_delay[1] = {
#include "data_inc/D_L01_0025CA70.inc"
};

s32 hud_sprite_move_index[1] = {0}; /* D_L01_0025CA74 */

f32 hud_sprite_scale_x[1] = {
#include "data_inc/D_L01_0025CA78.inc"
};

f32 hud_sprite_scale_y[1] = {
#include "data_inc/D_L01_0025CA7C.inc"
};

f32 hud_sprite_scale_step[1] = {
#include "data_inc/D_L01_0025CA80.inc"
};

f32 hud_sprite_turn_step[1] = {
#include "data_inc/D_L01_0025CA84.inc"
};

f32 hud_sprite_angle[1] = {0}; /* D_L01_0025CA88 */

u8 hud_sprite_color_component[1] = {0}; /* D_L01_0025CA8C */

u8 hud_sprite_color_step[1] = {
#include "data_inc/D_L01_0025CA8D.inc"
};

u8 hud_keep_workspace[2] = {0}; /* D_L01_0025CA8E */

s32 hud_help_start_alpha[1] = {
#include "data_inc/D_L01_0025CB78.inc"
};

u32 hud_help_window_size[1] = {0}; /* D_L01_0025CBBC */

s16 hud_prompt_x[1] = {
#include "data_inc/D_L01_0025CBEC.inc"
};

s16 hud_prompt_y[1] = {
#include "data_inc/D_L01_0025CBEE.inc"
};

u32 hud_prompt_frames_left[1] = {0}; /* D_L01_0025CBF0 */

s32 hud_prompt_type[1] = {
#include "data_inc/D_L01_0025CBF4.inc"
};

s32 hud_prompt_input_delay[1] = {0}; /* D_L01_0025CBF8 */

s32 hud_prompt_input_countdown[1] = {0}; /* D_L01_0025CBFC */

s32 hud_prompt_open[1] = {0}; /* D_L01_0025CC00 */

s32 hud_prompt_offset_y[1] = {0}; /* D_L01_0025CC04 */

TextAddress hud_prompt_text[1] = {0}; /* D_L01_0025CC08 */

s32 hud_prompt_input[1] = {0}; /* D_L01_0025CC0C */

s32 one_liner_frames_left[1] = {0}; /* D_L01_0025CD0C */

u8 one_liner_blinks[4] = {0}; /* D_L01_0025CD10 */

u32 one_liner_blocked_frames[1] = {0}; /* D_L01_0025CD14 */

s32 main_hud_mode[1] = {0}; /* D_L01_0025CD18 */

s32 giant_clank_hud_score[1] = {0}; /* D_L01_0025CD1C */

s32 main_hud_mode_frames_left[1] = {0}; /* D_L01_0025CD20 */

s32 one_liner_text_width[2] = {0}; /* D_L01_0025CD58 */

/* Share of the experience bar that is uncovered. */
f32 ammo_bar_reveal[1] = {0}; /* D_L01_0025CDD0 */

f32 ammo_bar_fraction[1] = {
#include "data_inc/D_L01_0025CDD4.inc"
};

/* Share of the experience bar that is uncovered. */
f32 right_ammo_bar_reveal[1] = {0}; /* D_L01_0025CDD8 */

f32 right_ammo_bar_fraction[1] = {
#include "data_inc/D_L01_0025CDDC.inc"
};

/* Whether the experience bar is hidden, partly filled or complete. */
s32 ammo_bar_mode[1] = {0}; /* D_L01_0025CDE0 */

/* Whether the experience bar is hidden, partly filled or complete. */
s32 right_ammo_bar_mode[1] = {0}; /* D_L01_0025CDE4 */

/* Extra size of the bolt icon after the count changed. */
f32 bolt_icon_pulse[1] = {0}; /* D_L01_0025CE58 */

u32 ammo_bar_last_gadget[1] = {0}; /* D_L01_0025CE5C */

u32 ammo_bar_last_power_level[1] = {0}; /* D_L01_0025CE60 */

u32 right_ammo_bar_last_gadget[1] = {0}; /* D_L01_0025CE64 */

u32 right_ammo_bar_last_power_level[1] = {0}; /* D_L01_0025CE68 */

f32 health_bar_last_health[1] = {0}; /* D_L01_0025CE6C */

f32 health_bar_last_max_health[1] = {
#include "data_inc/D_L01_0025CE70.inc"
};

u32 one_liner_left_cap_widget[1] = {0}; /* D_L01_0025CE74 */

u32 one_liner_right_cap_widget[1] = {0}; /* D_L01_0025CE78 */

u8 one_liner_sound_pending[1] = {
#include "data_inc/D_L01_0025CE80.inc"
};

u8 one_liner_visible[3] = {0}; /* D_L01_0025CE81 */

TextAddress one_liner_last_text[1] = {0}; /* D_L01_0025CE84 */

char empty_text[8] = {0}; /* D_L01_0029D9D0 */

/* Jump table of a switch. */
u32 switch_hud_draw_hangul[20] = {
#include "data_inc/D_L01_0029F810.inc"
};

/* Jump table of a switch. */
u32 switch_hud_draw_hangul_scaled[18] = {
#include "data_inc/D_L01_0029F860.inc"
};

char debug_screen_number_format[16] = {
#include "data_inc/D_L01_0029F8A8.inc"
};

char debug_screen_name_format[16] = {
#include "data_inc/D_L01_0029F8B8.inc"
};

char debug_screen_count_format[24] = {
#include "data_inc/D_L01_0029F8C8.inc"
};

char debug_screen_empty_message[32] = {
#include "data_inc/D_L01_0029F8E0.inc"
};

char hud_memory_error_message[56] = {
#include "data_inc/D_L01_0029F900.inc"
};

char hud_version_message[56] = {
#include "data_inc/D_L01_0029F938.inc"
};

char hud_test_number[8] = {
#include "data_inc/D_L01_0029F970.inc"
};

char hud_test_word[8] = {
#include "data_inc/D_L01_0029F978.inc"
};

char hud_test_dialog_text[16] = {
#include "data_inc/D_L01_0029F980.inc"
};

char hud_test_ok_text[8] = {
#include "data_inc/D_L01_0029F990.inc"
};

char hud_test_cancel_text[8] = {
#include "data_inc/D_L01_0029F998.inc"
};

char hud_test_ok_icon_text[24] = {
#include "data_inc/D_L01_0029F9A0.inc"
};

char hud_test_cancel_icon_text[24] = {
#include "data_inc/D_L01_0029F9B8.inc"
};

char hud_test_icon_format[32] = {
#include "data_inc/D_L01_0029F9D0.inc"
};

char hud_test_prompt_title[16] = {
#include "data_inc/D_L01_0029F9F0.inc"
};

char hud_test_prompt_button[24] = {
#include "data_inc/D_L01_0029FA00.inc"
};

char hud_test_long_text[184] = {
#include "data_inc/D_L01_0029FA18.inc"
};

char main_hud_path[16] = {
#include "data_inc/D_L01_0029FAD0.inc"
};

char count_of_total_format[8] = {
#include "data_inc/D_L01_0029FB68.inc"
};

char number_format[8] = {
#include "data_inc/D_L01_0029FB70.inc"
};

/* Jump table of a switch. */
u32 switch_hud_update_main_hud_element[12] = {
#include "data_inc/D_L01_0029FB90.inc"
};

/* Jump table of a switch. */
u32 switch_hud_update_main_hud_element_2[12] = {
#include "data_inc/D_L01_0029FBC0.inc"
};

char bolt_multiplier_format[8] = {
#include "data_inc/D_L01_0029FBF0.inc"
};

char hud_sound_cancel[16] = {
#include "data_inc/D_L01_002A1168.inc"
};

char hud_sound_confirm[16] = {
#include "data_inc/D_L01_002A1178.inc"
};

char hud_sound_help_close[16] = {
#include "data_inc/D_L01_002A1188.inc"
};

char hud_sound_help_open[16] = {
#include "data_inc/D_L01_002A1198.inc"
};

char hud_sound_level_up_close[16] = {
#include "data_inc/D_L01_002A11A8.inc"
};

char hud_sound_level_up_open[16] = {
#include "data_inc/D_L01_002A11B8.inc"
};

char hud_sound_screen_open[16] = {
#include "data_inc/D_L01_002A11C8.inc"
};

char hud_sound_screen_close[16] = {
#include "data_inc/D_L01_002A11D8.inc"
};

char hud_sound_navigate[16] = {
#include "data_inc/D_L01_002A11E8.inc"
};

char hud_sound_one_liner_close[24] = {
#include "data_inc/D_L01_002A11F8.inc"
};

char hud_sound_one_liner_open[16] = {
#include "data_inc/D_L01_002A1210.inc"
};

char hud_sound_toggle[16] = {
#include "data_inc/D_L01_002A1220.inc"
};

char hud_sound_wrong[16] = {
#include "data_inc/D_L01_002A1230.inc"
};

char hud_sound_purchase[24] = {
#include "data_inc/D_L01_002A1240.inc"
};

HUD_MainHudElementData HUD_AmmoCounterData[1] = {
#include "data_inc/HUD_AmmoCounterData.inc"
};

HUD_MainHudElementData HUD_AmmoCounterData_R[1] = {
#include "data_inc/HUD_AmmoCounterData_R.inc"
};

HUD_MainHudElementData HUD_BoltCounterData[1] = {
#include "data_inc/HUD_BoltCounterData.inc"
};

/* Replaces every screen that is drawn, unless negative. */
s32 HUD_DebugScreenId[1] = {
#include "data_inc/HUD_DebugScreenId.inc"
};

/* Replaces every widget that is drawn, unless negative. */
s32 HUD_DebugWidgetId[1] = {
#include "data_inc/HUD_DebugWidgetId.inc"
};

DataAddress HUD_G_WidgetBuffer[1] = {0}; /* HUD_G_WidgetBuffer */

HUD_MainHudElementData HUD_HealthData[1] = {
#include "data_inc/HUD_HealthData.inc"
};

/* Colors that the color codes of a text select. */
u32 HUD_gFontColorEntry[16] = {
#include "data_inc/HUD_gFontColorEntry.inc"
};

u8 HUD_gRenderFont[4] = {0}; /* HUD_gRenderFont */

s32 HUD_g_AmmoCounterAmmount[1] = {0}; /* HUD_g_AmmoCounterAmmount */

s32 HUD_g_AmmoCounterAmmount_R[1] = {0}; /* HUD_g_AmmoCounterAmmount_R */

s32 HUD_g_AmmoCounterIcon[1] = {0}; /* HUD_g_AmmoCounterIcon */

s32 HUD_g_AmmoCounterIcon_R[1] = {0}; /* HUD_g_AmmoCounterIcon_R */

s32 HUD_g_AmmoCounterMax[1] = {0}; /* HUD_g_AmmoCounterMax */

s32 HUD_g_AmmoCounterMax_R[1] = {0}; /* HUD_g_AmmoCounterMax_R */

s32 HUD_g_BoltCounterAmmount[1] = {0}; /* HUD_g_BoltCounterAmmount */

f32 HUD_g_CurrentHealth[1] = {0}; /* HUD_g_CurrentHealth */

f32 HUD_g_CurrentMaxHealth[1] = {
#include "data_inc/HUD_g_CurrentMaxHealth.inc"
};

s32 HUD_g_currentExp[1] = {
#include "data_inc/HUD_g_currentExp.inc"
};

s32 HUD_g_maxExp[1] = {
#include "data_inc/HUD_g_maxExp.inc"
};

s32 HUD_g_minExp[1] = {0}; /* HUD_g_minExp */

/* State of the quick select request. */
s32 HUD_subStateQSel[1] = {0}; /* HUD_subStateQSel */

/* Values of the changed state bits. */
u32 g_HudLastRenderState[1] = {0}; /* g_HudLastRenderState */

/* State bits that were set since the last reset. */
u32 g_HudLastRenderStateDirty[1] = {0}; /* g_HudLastRenderStateDirty */
