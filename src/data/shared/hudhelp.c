s32 hud_help_alpha[1] = {0}; /* D_L01_0025CB7C */

u32 hud_help_text_color[1] = {
#include "data_inc/D_L01_0025CB80.inc"
};

s32 hud_help_frames_left[1] = {0}; /* D_L01_0025CB84 */

TextAddress hud_help_text[1] = {0}; /* D_L01_0025CB88 */

u32 hud_help_left_cap_widget[1] = {0}; /* D_L01_0025CB8C */

u32 hud_help_right_cap_widget[1] = {0}; /* D_L01_0025CB90 */

u8 hud_help_open_sound_pending[1] = {
#include "data_inc/D_L01_0025CB94.inc"
};

u8 hud_help_close_sound_pending[1] = {0}; /* D_L01_0025CB95 */

u8 hud_help_enabled[2] = {
#include "data_inc/D_L01_0025CB96.inc"
};

s32 hud_help_current_id[1] = {0}; /* D_L01_0025CB98 */

u32 hud_help_text_width[1] = {0}; /* D_L01_0025CB9C */

u32 hud_help_window_height[1] = {0}; /* D_L01_0025CBA0 */

TextAddress pending_help_voice[1] = {0}; /* D_L01_0025CBA4 */

s32 pending_help_id[1] = {0}; /* D_L01_0025CBA8 */

u32 pending_help_duration[1] = {0}; /* D_L01_0025CBAC */

u8 pending_help_silent[1] = {0}; /* D_L01_0025CBB0 */

u8 pending_help_forced[3] = {0}; /* D_L01_0025CBB1 */

u32 hud_help_offset_frames_left[1] = {0}; /* D_L01_0025CBB4 */

s32 hud_help_offset_y[1] = {0}; /* D_L01_0025CBB8 */

/* Jump table of a switch. */
u32 switch_hudhelp_update[6] = {
#include "data_inc/D_L01_0029FB40.inc"
};
