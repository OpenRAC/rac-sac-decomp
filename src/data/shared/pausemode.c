u8 pause_wait_for_auto_save[3] = {0}; /* D_L01_0025CE8D */

f32 pause_game_fov[1] = {
#include "data_inc/D_L01_0025CE94.inc"
};

f32 pause_menu_fov[1] = {
#include "data_inc/D_L01_0025CE98.inc"
};

s32 pause_no_fade_frames_left[1] = {0}; /* D_L01_0025CE9C */

s32 pause_no_fade_screen[1] = {0}; /* D_L01_0025CEA0 */

f32 pause_player_x[1] = {0}; /* D_L01_0025CEA4 */

f32 pause_player_z[1] = {0}; /* D_L01_0025CEA8 */

u8 pause_scale_effect_phase[1] = {0}; /* D_L01_0025CEAC */

u8 pause_scale_effect_countdown[1] = {0}; /* D_L01_0025CEAD */

u8 pause_scale_effect_period[2] = {
#include "data_inc/D_L01_0025CEAE.inc"
};

f32 pause_scale_effect_first[1] = {
#include "data_inc/D_L01_0025CEB0.inc"
};

f32 pause_scale_effect_second[1] = {
#include "data_inc/D_L01_0025CEB4.inc"
};

u8 pause_render_disabled[4] = {0}; /* D_L01_0025CF08 */

s32 no_pause_frames_left[1] = {0}; /* D_L01_0025CF0C */

u8 pause_needs_load_on_exit[1] = {0}; /* D_L01_0025CF14 */

/* Jump table of a switch. */
u32 switch_pausemode_update[44] = {
#include "data_inc/D_L01_0029FCA0.inc"
};

/* Jump table of a switch. */
u32 switch_pausemode_render[44] = {
#include "data_inc/D_L01_0029FD50.inc"
};

/* Jump table of a switch. */
u32 switch_pausemode_render_3[44] = {
#include "data_inc/D_L03_002C8BF0.inc"
};

/* Jump table of a switch. */
u32 switch_pausemode_render_7[44] = {
#include "data_inc/D_L11_002B9150.inc"
};

/* Jump table of a switch. */
u32 switch_pausemode_render_9[44] = {
#include "data_inc/D_L24_002523D0.inc"
};

/* Color cycle of the menu cursor. */
tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[1] = {
#include "data_inc/PAUSEMODE_G_CursorCycleFx.inc"
};

/* Color cycle of the upper light of the menu cursor. */
tHUDCYCLEFX PAUSEMODE_G_CursorCycleFxUpperLight[1] = {
#include "data_inc/PAUSEMODE_G_CursorCycleFxUpperLight.inc"
};
