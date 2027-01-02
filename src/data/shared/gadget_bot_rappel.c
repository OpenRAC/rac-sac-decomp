char gadget_bot_rappel_class_name[16] = {
#include "data_inc/D_L01_002A7A40.inc"
};

/* Jump table of a switch. */
u32 switch_gadget_bot_rappel_update[8] = {
#include "data_inc/D_L01_002A7AC0.inc"
};

char gadget_bot_rappel_pvars_name[24] = {
#include "data_inc/D_L01_002AC098.inc"
};

/* Place of a carried object in the hand of the bot. */
VectorSlot gadget_bot_rappel_pickup_offset[1] = {
#include "data_inc/D_L01_002AC0C8.inc"
};

/* The same for the one model that is held in another way. */
VectorSlot gadget_bot_rappel_special_pickup_offset[1] = {
#include "data_inc/D_L01_002AC0D8.inc"
};

ForceRopeConfig gadget_bot_rappel_rope[1] = {
#include "data_inc/D_L01_002AC0E8.inc"
};

/* Rope of the rappel points with the higher speed. */
ForceRopeConfig gadget_bot_rappel_fast_rope[1] = {
#include "data_inc/D_L01_002AC0F8.inc"
};

u32 gadget_bot_rappel_sounds[2] = {
#include "data_inc/D_L01_002AC108.inc"
};

MobyTypeInfoSlot GadgetBotRappel_typeInfo[1] = {
#include "data_inc/GadgetBotRappel_typeInfo.inc"
};
