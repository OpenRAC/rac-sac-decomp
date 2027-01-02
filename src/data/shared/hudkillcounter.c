u32 kill_counter_frames_left[1] = {0}; /* D_L01_0025CC10 */

u32 kill_counter_blink_ticks[1] = {0}; /* D_L01_0025CC14 */

s32 kill_counter_label_id[1] = {0}; /* D_L01_0025CC18 */

u32 kill_counter_count[1] = {0}; /* D_L01_0025CC1C */

u32 kill_counter_goal[1] = {0}; /* D_L01_0025CC20 */

s32 kill_counter_alpha[1] = {0}; /* D_L01_0025CC24 */

/* Frames that the number stays enlarged after a change. */
u32 kill_counter_pulse[1] = {0}; /* D_L01_0025CC28 */

u32 kill_counter_shown_count[1] = {0}; /* D_L01_0025CC2C */

char kill_counter_format[16] = {
#include "data_inc/D_L01_0029FB58.inc"
};

KillCounterColors kill_counter_colors[1] = {
#include "data_inc/D_L01_002A1258.inc"
};
