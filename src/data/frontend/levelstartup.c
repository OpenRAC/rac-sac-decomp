/* Text shown over a movie, if there is one. */
DataAddress startup_movie_text[1] = {0}; /* D_FE_0010532C */

/* Set while the power switch is locked. */
u8 startup_power_locked[8] = {0}; /* D_FE_00105348 */

/* Name of the legal movie by language. */
DataAddress legal_movie_names[6] = {
#include "data_inc/D_FE_00105350.inc"
};

/* Name of the logos movie by language. */
DataAddress logos_movie_names[5] = {
#include "data_inc/D_FE_00105368.inc"
};

tHUDCYCLEFX startup_cursor_cycle[1] = {
#include "data_inc/D_FE_00105380.inc"
};

tHUDCYCLEFX startup_arrow_cycle[1] = {
#include "data_inc/D_FE_001053A8.inc"
};

/* Color cycle that is updated but not read. */
tHUDCYCLEFX startup_unused_cycle[1] = {
#include "data_inc/D_FE_001053D0.inc"
};

/* Frames left until the attract movie. */
s32 attract_movie_countdown[1] = {
#include "data_inc/D_FE_001053F8.inc"
};

/* Cleared when the logos movie starts, and not read. */
s32 D_FE_001053FC[1] = {
#include "data_inc/D_FE_001053FC.inc"
};

/* Menu entry that needs a saved game. */
tPAUSEMENU_NODESlot main_menu_load_game_item[1] = {
#include "data_inc/D_FE_001054E8.inc"
};

/* Restarts the countdown to the attract movie. */
u8 attract_countdown_restart[4] = {0}; /* D_FE_0010576C */

/* State of the previous frame. */
s32 startup_previous_state[2] = {
#include "data_inc/D_FE_00105770.inc"
};

/* Empty suffix for the movies of a screen that is not wide. */
char frontend_movie_no_suffix[8] = {0}; /* D_FE_0011E990 */

char legal_movie_name_0[8] = {
#include "data_inc/D_FE_001208B8.inc"
};

char legal_movie_name_1[8] = {
#include "data_inc/D_FE_001208C0.inc"
};

char legal_movie_name_2[8] = {
#include "data_inc/D_FE_001208C8.inc"
};

char legal_movie_name_3[8] = {
#include "data_inc/D_FE_001208D0.inc"
};

char legal_movie_name_4[8] = {
#include "data_inc/D_FE_001208D8.inc"
};

char logos_movie_name[8] = {
#include "data_inc/D_FE_001208E0.inc"
};

char frontend_movie_path_format[32] = {
#include "data_inc/D_FE_001209C0.inc"
};

char track_reel_movie_name[8] = {
#include "data_inc/D_FE_001209E0.inc"
};

char frontend_movie_wide_suffix[8] = {
#include "data_inc/D_FE_001209E8.inc"
};

char attract_movie_name[16] = {
#include "data_inc/D_FE_001209F0.inc"
};

/* Jump table of a switch. */
u32 switch_levelstartup_update[56] = {
#include "data_inc/D_FE_00120A00.inc"
};

/* Jump table of a switch. */
u32 switch_levelstartup_core_render[54] = {
#include "data_inc/D_FE_00120AE0.inc"
};
