/* A challenge ended and the menu has not taken note yet. */
u8 gadget_bot_completion_pending[4] = {0}; /* D_L04_00289C8C */

DataAddress gadget_bot_controller[1] = {0}; /* D_L04_00289C94 */

u8 gadget_bot_reset_requested[1] = {0}; /* D_L04_00289C98 */

/* The first option of the reset that was asked for. */
u8 gadget_bot_reset_first_option[1] = {0}; /* D_L04_00289C99 */

/* The second option of the reset that was asked for. */
u8 gadget_bot_reset_second_option[2] = {0}; /* D_L04_00289C9A */

/* The level segment of the active challenge, or zero. */
s32 gadget_bot_active_segment[1] = {0}; /* D_L04_00289C9C */

/* The number of the active challenge. */
s32 gadget_bot_active_challenge[1] = {
#include "data_inc/D_L04_00289CA0.inc"
};

char gadget_bot_controller_class_name[24] = {
#include "data_inc/D_L04_002C7DD8.inc"
};

char gadget_bot_controller_pvars_name[32] = {
#include "data_inc/D_L04_002CCBE0.inc"
};

MobyTypeInfo GadgetBotController_typeInfo[1] = {
#include "data_inc/GadgetBotController_typeInfo.inc"
};
