MobyTypeInfo CardBombEvent_typeInfo[1] = {
#include "data_inc/CardBombEvent_typeInfo.inc"
};

char card_bomb_event_class_name[16] = {
#include "data_inc/D_L15_00293770.inc"
};

/* Line at the start of the bomb round. */
char card_bomb_start_text[16] = {
#include "data_inc/D_L15_002937E8.inc"
};

/* Line when the bomb hits the Arab. */
char card_bomb_arab_hit_text[8] = {
#include "data_inc/D_L15_002937F8.inc"
};

/* Line while the center card is shown. */
char card_bomb_reveal_text[16] = {
#include "data_inc/D_L15_00293800.inc"
};

/* Line when the bomb hits the Russian. */
char card_bomb_russian_hit_text[8] = {
#include "data_inc/D_L15_00293810.inc"
};

/* Last line of a won bomb round. */
char card_bomb_end_text[24] = {
#include "data_inc/D_L15_00293818.inc"
};

/* Jump table of a switch. */
u32 switch_card_bomb_event_update[6] = {
#include "data_inc/D_L15_00293830.inc"
};

char card_bomb_event_pvars_name[24] = {
#include "data_inc/D_L15_00296C80.inc"
};

TimedButtonControllerSectionSlot card_bomb_button_section[1] = {
#include "data_inc/D_L15_00296CF8.inc"
};

/* Animations of the player during the button section. */
u32 card_bomb_button_animations[2] = {0}; /* D_L15_0029B380 */
