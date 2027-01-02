char fountain_pen_class_name[16] = {
#include "data_inc/D_L01_002A78F0.inc"
};

char blackout_pen_intro_hint[24] = {
#include "data_inc/D_L01_002A7968.inc"
};

char blackout_pen_ammo_hint[24] = {
#include "data_inc/D_L01_002A7980.inc"
};

/* Place of the gadget in the first person view. */
VectorSlot fountain_pen_first_person_offset[1] = {
#include "data_inc/D_L01_002ABF98.inc"
};

/* Object types that the pen can aim at, in the order of their callbacks. */
u32 fountain_pen_target_type_ids[6] = {
#include "data_inc/D_L01_002ABFA8.inc"
};

/* What the pen asks and does for each kind of target. */
InkTargetCallbacks fountain_pen_targets[6] = {
#include "data_inc/D_L01_002ABFC0.inc"
};

u32 fountain_pen_sounds[4] = {
#include "data_inc/D_L01_002AC008.inc"
};

MobyTypeInfo FountainPen_typeInfo[1] = {
#include "data_inc/FountainPen_typeInfo.inc"
};
