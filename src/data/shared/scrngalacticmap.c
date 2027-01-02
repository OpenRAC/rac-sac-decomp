DataAddress galactic_map_current_mission[1] = {0}; /* D_L01_0025EF00 */

u8 galactic_map_has_challenges[4] = {0}; /* D_L01_0025EF04 */

/* Whether the mission types or the stages are shown. */
s32 galactic_map_menu_level[1] = {0}; /* D_L01_0025EF08 */

s32 galactic_map_type_count[1] = {0}; /* D_L01_0025EF0C */

s32 galactic_map_stage_count[1] = {0}; /* D_L01_0025EF10 */

/* Frames in which the cursor closes around the planet. */
s32 planet_cursor_close_frames[1] = {0}; /* D_L01_0025EF14 */

DataAddress galactic_map_shown_mission[2] = {0}; /* D_L01_0025EF18 */

u8 mission_type_menu_buffer[3072] = {0}; /* D_L01_0025EF20 */

u8 mission_stage_menu_buffer[5120] = {0}; /* D_L01_0025FB20 */

u8 mission_challenge_menu_buffer[5120] = {0}; /* D_L01_00260F20 */

/* Shows a text in place of an empty challenge list. */
u8 galactic_map_no_challenge_text[1] = {0}; /* D_L01_00262320 */

u8 galactic_map_level_ended[3] = {0}; /* D_L01_00262321 */

u32 mission_type_flags[1] = {0}; /* D_L01_00262324 */

PlanetIcon planet_icons[12] = {
#include "data_inc/D_L01_00262328.inc"
};

s32 galactic_map_state[1] = {
#include "data_inc/D_L01_00262388.inc"
};

DataAddress galactic_map_texture_target[1] = {0}; /* D_L01_0026238C */

DataAddress planet_texture_target[1] = {0}; /* D_L01_00262390 */

/* Jump table of a switch. */
u32 switch_scrngalacticmap_cant_go_from_galactic_map[12] = {
#include "data_inc/D_L01_002A0020.inc"
};

/* Jump table of a switch. */
u32 switch_scrngalacticmap_update[8] = {
#include "data_inc/D_L01_002A0050.inc"
};

/* Jump table of a switch. */
u32 switch_scrngalacticmap_render[6] = {
#include "data_inc/D_L01_002A0070.inc"
};
