s32 timed_button_always_succeed[1] = {0}; /* D_L02_0021237C */

/* How far from the beat a press may be. */
f32 timed_button_hit_window[1] = {
#include "data_inc/D_L02_00212380.inc"
};

s32 timed_button_hold_press_count[1] = {0}; /* D_L02_00212388 */

s32 timed_button_hold_is_down[1] = {0}; /* D_L02_0021238C */

/* Names of the songs by section. */
TextAddress timed_button_songs[3] = {
#include "data_inc/D_L02_00212390.inc"
};

DataAddress timed_button_song_stream[1] = {0}; /* D_L02_0021239C */

DataAddress timed_button_song_argument[1] = {0}; /* D_L02_002123A0 */

char timed_button_song_0[8] = {
#include "data_inc/D_L02_00248670.inc"
};

char timed_button_song_1[8] = {
#include "data_inc/D_L02_00248678.inc"
};

char timed_button_song_2[8] = {
#include "data_inc/D_L02_00248680.inc"
};

char timed_button_controller_class_name[24] = {
#include "data_inc/D_L02_00248688.inc"
};

u32 D_L02_00248708[2] = {0}; /* D_L02_00248708 */

/* Jump table of a switch. */
u32 switch_timed_button_controller_update[6] = {
#include "data_inc/D_L02_00248710.inc"
};

char timed_button_chain_format[8] = {
#include "data_inc/D_L02_00248728.inc"
};

char timed_button_points_label_format[8] = {
#include "data_inc/D_L02_00248730.inc"
};

char timed_button_points_format[8] = {
#include "data_inc/D_L02_00248738.inc"
};

char timed_button_bonus_format[8] = {
#include "data_inc/D_L02_00248740.inc"
};

char timed_button_controller_pvars_name[32] = {
#include "data_inc/D_L02_00249908.inc"
};

/* Vertex colors by row. */
u32 timed_button_bar_colors[4] = {
#include "data_inc/D_L02_0024A758.inc"
};

/* How far from the beat a press may be, by difficulty. */
f32 timed_button_hit_windows[4] = {
#include "data_inc/D_L02_0024A768.inc"
};

TimedButtonIcon timed_button_icons[8] = {
#include "data_inc/D_L02_0024A778.inc"
};

/* Colors of the icons by state of the input. */
u32 timed_button_state_colors[8] = {
#include "data_inc/D_L02_0024A7F8.inc"
};

/* Experience points by segment. */
f32 timed_button_segment_experience[4] = {
#include "data_inc/D_L02_0024A818.inc"
};

MobyTypeInfo TimedButtonController_typeInfo[1] = {
#include "data_inc/TimedButtonController_typeInfo.inc"
};
