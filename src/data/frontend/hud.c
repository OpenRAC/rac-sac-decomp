u8 frontend_hud_debug_icon_text_enabled[1] = {0}; /* D_FE_000FB654 */

u8 frontend_hud_debug_counters_request[1] = {0}; /* D_FE_000FB655 */

u8 frontend_hud_debug_prompt_show_request[2] = {0}; /* D_FE_000FB656 */

s32 frontend_hud_debug_prompt_countdown[1] = {0}; /* D_FE_000FB658 */

/* When set, the load of the HUD does not clear the second work buffer. */
u8 frontend_hud_keep_workspace[2] = {0}; /* D_FE_000FB686 */

char frontend_hud_update_block_name[16] = {
#include "data_inc/D_FE_00114BC8.inc"
};

char frontend_hud_render_block_name[16] = {
#include "data_inc/D_FE_00114BE8.inc"
};

char frontend_hud_path[16] = {
#include "data_inc/D_FE_0011E448.inc"
};

char hud_cancel_sound_name[16] = {
#include "data_inc/D_FE_0011E878.inc"
};

char hud_confirm_sound_name[16] = {
#include "data_inc/D_FE_0011E888.inc"
};

char hud_help_close_sound_name[16] = {
#include "data_inc/D_FE_0011E898.inc"
};

char hud_help_open_sound_name[16] = {
#include "data_inc/D_FE_0011E8A8.inc"
};

char hud_level_up_close_sound_name[16] = {
#include "data_inc/D_FE_0011E8B8.inc"
};

char hud_level_up_open_sound_name[16] = {
#include "data_inc/D_FE_0011E8C8.inc"
};

char hud_screen_open_sound_name[16] = {
#include "data_inc/D_FE_0011E8D8.inc"
};

char hud_screen_close_sound_name[16] = {
#include "data_inc/D_FE_0011E8E8.inc"
};

char hud_navigate_sound_name[16] = {
#include "data_inc/D_FE_0011E8F8.inc"
};

char hud_one_liner_close_sound_name[24] = {
#include "data_inc/D_FE_0011E908.inc"
};

char hud_one_liner_open_sound_name[16] = {
#include "data_inc/D_FE_0011E920.inc"
};

char hud_toggle_sound_name[16] = {
#include "data_inc/D_FE_0011E930.inc"
};

char hud_wrong_sound_name[16] = {
#include "data_inc/D_FE_0011E940.inc"
};

char hud_purchase_sound_name[24] = {
#include "data_inc/D_FE_0011E950.inc"
};

/* Name given to the render target of the HUD. */
char frontend_hud_target_name[24] = {
#include "data_inc/D_FE_00120938.inc"
};

char frontend_hud_sound_bank_path[16] = {
#include "data_inc/D_FE_001209A0.inc"
};
