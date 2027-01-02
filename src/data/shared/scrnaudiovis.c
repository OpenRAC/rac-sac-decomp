u8 audio_video_settings_changed[3] = {0}; /* D_L01_0025CF15 */

/* Whether the screen waits for the memory card before it closes. */
s32 audio_video_exit_state[2] = {0}; /* D_L01_0025CF18 */

tPAUSEMENU_NODESlot audio_video_menu_help_text_item[1] = {
#include "data_inc/D_L01_0025CF20.inc"
};

tPAUSEMENU_NODESlot audio_video_menu_first_volume_item[1] = {
#include "data_inc/D_L01_0025D008.inc"
};

tPAUSEMENU_NODESlot audio_video_menu_second_volume_item[1] = {
#include "data_inc/D_L01_0025D0F0.inc"
};

tPAUSEMENU_NODESlot audio_video_menu_widescreen_item[1] = {
#include "data_inc/D_L01_0025D1D8.inc"
};

tPAUSEMENU_NODESlot audio_video_menu_help_voice_item[1] = {
#include "data_inc/D_L01_0025D2C0.inc"
};

PauseMenuNodeAddress audio_video_menu_items[6] = {
#include "data_inc/D_L01_0025D3A8.inc"
};

tPAUSEMENU audio_video_menu[1] = {
#include "data_inc/D_L01_0025D3C0.inc"
};

u16 audio_video_held_ticks[1] = {0}; /* D_L01_0025D464 */

/* Text numbers of the help line, ended by zero. */
u32 audio_video_help_line[6] = {
#include "data_inc/D_L01_0029FF98.inc"
};
