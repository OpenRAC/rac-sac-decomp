/* Address of the first bomb that can start the gear event. */
u32 foundry_gear_event_bombs[1] = {0}; /* D_L19_00278778 */

/* Address after the last bomb that can start the gear event. */
u32 foundry_gear_event_bombs_end[1] = {0}; /* D_L19_0027877C */

s32 foundry_gear_event_spark_system[1] = {
#include "data_inc/D_L19_00278780.inc"
};

char lvl07_gear_event_ctrl_class_name[24] = {
#include "data_inc/D_L19_002B6CD8.inc"
};

/* Jump table of a switch. */
u32 switch_lvl07_gear_event_ctrl_update[10] = {
#include "data_inc/D_L19_002B6D60.inc"
};

char lvl07_gear_event_ctrl_pvars_name[24] = {
#include "data_inc/D_L19_002BB688.inc"
};

u32 lvl07_gear_event_sounds[2] = {
#include "data_inc/D_L19_002BB6A0.inc"
};

/* Places around the light from which its sparks can come. */
FiveVectors lvl07_gear_event_spark_offsets[1] = {
#include "data_inc/D_L19_002BB6A8.inc"
};

/* Sparks of the flickering light. */
STREAK_ConfigSlot lvl07_gear_event_sparks[1] = {
#include "data_inc/D_L19_002BB6E8.inc"
};

MobyTypeInfoSlot Lvl07GearEventCtrl_typeInfo[1] = {
#include "data_inc/Lvl07GearEventCtrl_typeInfo.inc"
};
