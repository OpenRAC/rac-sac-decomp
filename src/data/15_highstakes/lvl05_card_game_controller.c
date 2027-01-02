/* The moby that runs the card game. */
MobyAddress card_game_controller[1] = {0}; /* D_L15_0025A1F4 */

char lvl05_card_game_controller_class_name[24] = {
#include "data_inc/D_L15_00295A58.inc"
};

/* Jump table of a switch. */
u32 switch_lvl05_card_game_controller_update[6] = {
#include "data_inc/D_L15_00295AE0.inc"
};

char lvl05_card_game_controller_pvars_name[32] = {
#include "data_inc/D_L15_00296C98.inc"
};

u32 card_game_controller_sounds[8] = {
#include "data_inc/D_L15_00298B40.inc"
};

MobyShockedConfig card_game_shocked[1] = {
#include "data_inc/D_L15_00298B60.inc"
};

MobyFlameConfigSlot card_game_flame[1] = {
#include "data_inc/D_L15_00298B80.inc"
};

MobyTypeInfoSlot Lvl05CardGameController_typeInfo[1] = {
#include "data_inc/Lvl05CardGameController_typeInfo.inc"
};
