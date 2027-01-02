u8 camera_control_settings_changed[2] = {0}; /* D_L01_0025D466 */

/* Whether the screen waits for the memory card before it closes. */
s32 camera_control_exit_state[2] = {0}; /* D_L01_0025D468 */

tPAUSEMENU_NODESlot camera_control_menu_item_0[1] = {
#include "data_inc/D_L01_0025D470.inc"
};

tPAUSEMENU_NODESlot camera_control_menu_item_1[1] = {
#include "data_inc/D_L01_0025D558.inc"
};

tPAUSEMENU_NODESlot camera_control_menu_item_2[1] = {
#include "data_inc/D_L01_0025D640.inc"
};

tPAUSEMENU_NODESlot camera_control_menu_item_3[1] = {
#include "data_inc/D_L01_0025D728.inc"
};

tPAUSEMENU_NODESlot camera_control_menu_item_4[1] = {
#include "data_inc/D_L01_0025D810.inc"
};

tPAUSEMENU_NODESlot camera_control_menu_item_5[1] = {
#include "data_inc/D_L01_0025D8F8.inc"
};

PauseMenuNodeAddress camera_control_menu_items[8] = {
#include "data_inc/D_L01_0025D9E0.inc"
};

tPAUSEMENU camera_control_menu[1] = {
#include "data_inc/D_L01_0025DA00.inc"
};

/* Jump table of a switch. */
u32 switch_scrncamctr_update[8] = {
#include "data_inc/D_L01_0029FFB0.inc"
};
