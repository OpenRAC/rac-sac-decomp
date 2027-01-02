MobyTypeInfo CardWeaponEvent_typeInfo[1] = {
#include "data_inc/CardWeaponEvent_typeInfo.inc"
};

char card_weapon_event_class_name[16] = {
#include "data_inc/D_L15_00293F88.inc"
};

/* Line in the middle of the round when the player does well. */
char card_weapon_good_part_text[8] = {
#include "data_inc/D_L15_00294000.inc"
};

/* Where the laser of a won round starts. */
VectorSlot card_weapon_success_laser_start[1] = {
#include "data_inc/D_L15_00294008.inc"
};

/* Where the laser ends. */
VectorSlot card_weapon_laser_end[1] = {
#include "data_inc/D_L15_00294018.inc"
};

/* Where the laser of a lost round starts. */
VectorSlotPair card_weapon_failure_laser_start[1] = {
#include "data_inc/D_L15_00294028.inc"
};

/* Jump table of a switch. */
u32 switch_card_weapon_event_update[6] = {
#include "data_inc/D_L15_00294040.inc"
};

char card_weapon_event_pvars_name[24] = {
#include "data_inc/D_L15_00296FA0.inc"
};

TimedButtonControllerSectionSlot card_weapon_button_section[1] = {
#include "data_inc/D_L15_00296FB8.inc"
};

/* Animations of the player during the button section. */
u32 card_weapon_button_animations[2] = {0}; /* D_L15_0029B3B0 */
