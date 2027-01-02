u32 hud_timer_frames_left[1] = {0}; /* D_L01_0025CC54 */

s32 hud_timer_label_id[1] = {0}; /* D_L01_0025CC58 */

f32 hud_timer_seconds[1] = {
#include "data_inc/D_L01_0025CC5C.inc"
};

s32 hud_timer_alpha[1] = {0}; /* D_L01_0025CC60 */

f32 hud_timer_label_scale[1] = {
#include "data_inc/D_L01_0025CC64.inc"
};

f32 hud_timer_digit_scale[1] = {
#include "data_inc/D_L01_0025CC68.inc"
};

s32 hud_timer_x[1] = {
#include "data_inc/D_L01_0025CC6C.inc"
};

f32 hud_timer_digit_spacing[2] = {
#include "data_inc/D_L01_0025CC70.inc"
};

u8 hud_timer_custom_label[4] = {0}; /* D_L01_0025CCF8 */

char timer_minute_separator[8] = {
#include "data_inc/D_L01_0029FB78.inc"
};

char timer_digits_format[8] = {
#include "data_inc/D_L01_0029FB80.inc"
};

char timer_second_separator[8] = {
#include "data_inc/D_L01_0029FB88.inc"
};

TimerWarning timer_warnings[3] = {
#include "data_inc/D_L01_002A12D8.inc"
};

/* Label of the timer when it is no text of the game. */
char HUDTIMER_G_Textbuffer[128] = {0}; /* HUDTIMER_G_Textbuffer */
