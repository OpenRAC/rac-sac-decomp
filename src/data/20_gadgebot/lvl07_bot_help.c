/* Set once the first switch has been used. */
u8 lvl07_bot_help_bite_switch_done[1] = {0}; /* D_L20_00206C69 */

/* Set once the player has come near the first switch. */
u8 lvl07_bot_help_bite_switch_seen[1] = {0}; /* D_L20_00206C6A */

/* Set once the player has gone past the place for three bots. */
u8 lvl07_bot_help_need_three_done[1] = {0}; /* D_L20_00206C6B */

/* Set once the widget that starts the last reminder is active. */
u8 lvl07_bot_help_switch_bots_ready[1] = {0}; /* D_L20_00206C6C */

/* Set once the player has reached the trigger that ends the last reminder. */
u8 lvl07_bot_help_switch_bots_done[3] = {0}; /* D_L20_00206C6D */

char lvl07_bot_help_class_name[16] = {
#include "data_inc/D_L20_0023CDF0.inc"
};

/* Name of a help text. */
char lvl07_bot_help_bite_switch[32] = {
#include "data_inc/D_L20_0023CE68.inc"
};

/* Name of a help text. */
char lvl07_bot_help_magnet[24] = {
#include "data_inc/D_L20_0023CE88.inc"
};

/* Name of a help text. */
char lvl07_bot_help_need_three[32] = {
#include "data_inc/D_L20_0023CEA0.inc"
};

/* Name of a help text. */
char lvl07_bot_help_switch_bots[32] = {
#include "data_inc/D_L20_0023CEC0.inc"
};

char lvl07_bot_help_pvars_name[24] = {
#include "data_inc/D_L20_0023E478.inc"
};

MobyTypeInfo Lvl07BotHelp_typeInfo[1] = {
#include "data_inc/Lvl07BotHelp_typeInfo.inc"
};
