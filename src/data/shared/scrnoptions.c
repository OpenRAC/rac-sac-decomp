u8 options_auto_save_pending[4] = {0}; /* D_L01_002630FC */

s32 options_list_save_state[1] = {0}; /* D_L01_00263100 */

s32 options_show_save_size[1] = {0}; /* D_L01_00263104 */

s32 options_list_load_state[1] = {0}; /* D_L01_00263108 */

u8 options_load_and_save_disabled[4] = {0}; /* D_L01_0026310C */

u32 D_L01_00263110[10] = {
#include "data_inc/D_L01_00263110.inc"
};

u8 D_L01_00263138[1] = {0}; /* D_L01_00263138 */

u8 options_power_locked[4] = {0}; /* D_L01_0026313C */

tPAUSEMENU_NODESlot options_menu_save_item[1] = {
#include "data_inc/D_L01_00263140.inc"
};

tPAUSEMENU_NODESlot options_menu_load_item[1] = {
#include "data_inc/D_L01_00263228.inc"
};

tPAUSEMENU_NODESlot options_menu_camera_control_item[1] = {
#include "data_inc/D_L01_00263310.inc"
};

tPAUSEMENU_NODESlot options_menu_audio_video_item[1] = {
#include "data_inc/D_L01_002633F8.inc"
};

tPAUSEMENU_NODESlot options_menu_quit_item[1] = {
#include "data_inc/D_L01_002634E0.inc"
};

PauseMenuNodeAddress options_menu_items[8] = {
#include "data_inc/D_L01_002635C8.inc"
};

tPAUSEMENU options_menu[1] = {
#include "data_inc/D_L01_002635E8.inc"
};

s32 options_memory_card_request_id[1] = {0}; /* D_L01_0026368C */

s32 options_return_screen[1] = {0}; /* D_L01_00263690 */

u8 G_SCRNOPTIONS_visited[1] = {0}; /* G_SCRNOPTIONS_visited */
