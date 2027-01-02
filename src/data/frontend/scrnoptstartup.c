/* Entry of the first option that is on or off. */
tPAUSEMENU_NODESlot startup_options_item_0[1] = {
#include "data_inc/D_FE_00107870.inc"
};

/* Entry of the first volume. */
tPAUSEMENU_NODESlot startup_options_item_1[1] = {
#include "data_inc/D_FE_00107958.inc"
};

/* Entry of the second volume. */
tPAUSEMENU_NODESlot startup_options_item_2[1] = {
#include "data_inc/D_FE_00107A40.inc"
};

/* Entry of the wide screen option. */
tPAUSEMENU_NODESlot startup_options_item_3[1] = {
#include "data_inc/D_FE_00107B28.inc"
};

/* Entry of the last option that is on or off. */
tPAUSEMENU_NODESlot startup_options_item_4[1] = {
#include "data_inc/D_FE_00107C10.inc"
};

DataAddress startup_options_items[6] = {
#include "data_inc/D_FE_00107CF8.inc"
};

tPAUSEMENU startup_options_menu[1] = {
#include "data_inc/D_FE_00107D10.inc"
};

/* Frames since the last sound of a volume change. */
u16 startup_options_repeat_delay[2] = {0}; /* D_FE_00107DB4 */

/* Texts of the help line below the start up options. */
u32 startup_options_help_text_ids[4] = {
#include "data_inc/D_FE_00120ED0.inc"
};

/* Jump table of a switch. */
u32 switch_scrnoptstartup_core_render[12] = {
#include "data_inc/D_PAL_FE_001217F0.inc"
};
