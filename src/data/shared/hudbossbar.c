u32 boss_bar_frames_left[1] = {0}; /* D_L01_0025CAAC */

s32 boss_bar_shield_enabled[1] = {0}; /* D_L01_0025CAB0 */

s32 boss_bar_name_id[1] = {0}; /* D_L01_0025CAB4 */

f32 boss_bar_maximum[1] = {
#include "data_inc/D_L01_0025CAB8.inc"
};

f32 boss_bar_value[1] = {
#include "data_inc/D_L01_0025CABC.inc"
};

f32 boss_bar_shield_maximum[1] = {
#include "data_inc/D_L01_0025CAC0.inc"
};

f32 boss_bar_shield_value[1] = {
#include "data_inc/D_L01_0025CAC4.inc"
};

s32 boss_bar_alpha[1] = {0}; /* D_L01_0025CAC8 */

f32 boss_bar_flash_progress[1] = {
#include "data_inc/D_L01_0025CACC.inc"
};

f32 boss_bar_flash_step[1] = {0}; /* D_L01_0025CAD0 */

u32 boss_bar_flash_color[1] = {
#include "data_inc/D_L01_0025CAD4.inc"
};

u32 boss_bar_shield_color[1] = {
#include "data_inc/D_L01_0025CAD8.inc"
};

/* Largest change of the bar widths in one frame. */
f32 boss_bar_grow_rate[1] = {
#include "data_inc/D_L01_0025CADC.inc"
};

u8 boss_bar_custom_name[4] = {0}; /* D_L01_0025CB60 */

f32 boss_bar_width[1] = {0}; /* D_L01_0025CB64 */

f32 boss_bar_shield_width[1] = {0}; /* D_L01_0025CB68 */

/* Name of the boss when it is no text of the game. */
char HUDBOSSBAR_G_Textbuffer[128] = {0}; /* HUDBOSSBAR_G_Textbuffer */
