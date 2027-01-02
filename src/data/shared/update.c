/* Frames since the game mode began; the picture fades in with it. */
u32 game_mode_frames[1] = {0}; /* D_L01_0024D624 */

/* The next level was handed to the boot program. */
u8 level_change_sent[4] = {0}; /* D_L01_0024D628 */

s32 saved_game_mode_parameter[1] = {0}; /* D_L01_0024D62C */

/* Object that runs the minigame. */
MobyAddress minigame_moby[1] = {0}; /* D_L01_0024D630 */

/* All missions of the type just updated are done. */
u8 mission_type_completed[1] = {0}; /* D_L01_0024D634 */

/* Frames left before the scene of the upgraded weapon. */
u32 weapon_level_up_delay[1] = {0}; /* D_L01_0024D63C */

u32 weapon_level_up_gadget[1] = {0}; /* D_L01_0024D640 */

u8 game_mode_loop_started[1] = {0}; /* D_L01_0024D645 */

/* Mission type whose turn it is to be updated. */
u16 mission_type_cursor[1] = {0}; /* D_L01_0024D646 */

/* Lets the missions update in every second frame. */
s32 mission_update_toggle[2] = {0}; /* D_L01_0024D648 */

/* Groups of the level drawn in this frame. */
u64 drawn_visibility_mask[1] = {
#include "data_inc/D_L01_0024D650.inc"
};

/* Jump table of a switch. */
u32 switch_update_game_mode_loop_2[16] = {
#include "data_inc/D_L01_00292A80.inc"
};

/* Jump table of a switch. */
u32 D_L01_00292AC0[16] = {
#include "data_inc/D_L01_00292AC0.inc"
};

/* Jump table of a switch. */
u32 D_L01_00292B00[16] = {
#include "data_inc/D_L01_00292B00.inc"
};

char normal_loop_render_profile_name[18] = {
#include "data_inc/D_L01_00292B40.inc"
};

char missions_completed_hint[32] = {
#include "data_inc/D_L01_00292B58.inc"
};

char normal_loop_update_profile_name[24] = {
#include "data_inc/D_L01_00292B78.inc"
};

char moby_update_profile_name[16] = {
#include "data_inc/D_L01_00292B90.inc"
};

char player_update_profile_name[16] = {
#include "data_inc/D_L01_00292BA0.inc"
};

char moby_animate_profile_name[24] = {
#include "data_inc/D_L01_00292BB0.inc"
};

char camera_update_profile_name[16] = {
#include "data_inc/D_L01_00292BC8.inc"
};

char level_update_profile_name[16] = {
#include "data_inc/D_L01_00292BD8.inc"
};

char hud_update_profile_name[16] = {
#include "data_inc/D_L01_00292BE8.inc"
};

char sound_update_profile_name[16] = {
#include "data_inc/D_L01_00292BF8.inc"
};

char draw_opaque_mobys_profile_name[24] = {
#include "data_inc/D_L01_00292C08.inc"
};

char draw_first_layers_profile_name[16] = {
#include "data_inc/D_L01_00292C20.inc"
};

char lwmodel_render_profile_name[24] = {
#include "data_inc/D_L01_00292C30.inc"
};

char draw_alpha_mobys_profile_name[24] = {
#include "data_inc/D_L01_00292C48.inc"
};

char draw_last_layers_profile_name[16] = {
#include "data_inc/D_L01_00292C60.inc"
};

char draw_shrubs_profile_name[24] = {
#include "data_inc/D_L01_00292C70.inc"
};

char hud_render_profile_name[24] = {
#include "data_inc/D_L01_00292C88.inc"
};

char update_arm_debug_text[24] = {
#include "data_inc/D_L01_002B8978.inc"
};

u8 UPDATE_G_RequestAutoSaveNextLevelChange[1] = {
#include "data_inc/UPDATE_G_RequestAutoSaveNextLevelChange.inc"
};

/* Draws the passes that were put off. */
u8 g_update_deferredRender[1] = {
#include "data_inc/g_update_deferredRender.inc"
};

/* Draws the scenery of the level. */
u8 g_update_drawTies[1] = {
#include "data_inc/g_update_drawTies.inc"
};

/* Draws the static mesh of the level in the later pass. */
u8 g_update_levelPostRender[1] = {
#include "data_inc/g_update_levelPostRender.inc"
};

/* Sounds are heard from the place of a cutscene. */
u8 g_update_listener_override[SIZE_g_update_listener_override] = {0}; /* g_update_listener_override */

/* Draws the shadows. */
u8 g_update_shadows[1] = {
#include "data_inc/g_update_shadows.inc"
};
