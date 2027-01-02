/* Preview picture of each challenge. */
s32 gadgebot_arena_pictures_0[4] = {
#include "data_inc/D_L01_00263778.inc"
};

/* Preview picture of each challenge. */
s32 gadgebot_arena_pictures_1[4] = {
#include "data_inc/D_L01_00263788.inc"
};

/* Preview picture of each challenge. */
s32 gadgebot_arena_pictures_2[3] = {
#include "data_inc/D_L01_00263798.inc"
};

/* Map buffer that holds the items of the gadget bot arena menu. */
DataAddress gadgetbot_arena_buffer[1] = {0}; /* D_L01_002637A4 */

/* Record of the gadget bot arena of the level. */
DataAddress gadgetbot_arena_info[1] = {0}; /* D_L01_002637A8 */

/* Menu item whose description is on display. */
DataAddress gadgetbot_arena_last_item[1] = {0}; /* D_L01_002637AC */

/* Text numbers of the help line, ended by zero. */
u32 gadgebot_arena_help_line[4] = {
#include "data_inc/D_L01_002A0230.inc"
};

char arena_reward_format[16] = {
#include "data_inc/D_L01_002A0258.inc"
};

ChallengeLevel gadgebot_arena_levels[3] = {
#include "data_inc/D_L01_002A1308.inc"
};
