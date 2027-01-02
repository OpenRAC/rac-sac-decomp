/* Gondolas to destroy, particle system and stage of the chase. */
GondolaChaseState gondola_chase_state[1] = {
#include "data_inc/D_L11_002852E0.inc"
};

/* Specks that fly past the camera. */
GCSPAR_StreckEmitterConfig gondola_chase_specks[1] = {
#include "data_inc/D_L11_002852F0.inc"
};

char lvl04_gondola_chase_ctrl_class_name[24] = {
#include "data_inc/D_L11_002C1EE0.inc"
};

char gondola_chase_henchmen_hint[16] = {
#include "data_inc/D_L11_002C1F60.inc"
};

char gondola_chase_helicopter_hint[32] = {
#include "data_inc/D_L11_002C1F70.inc"
};

char gondola_chase_helicopter_attack_hint[32] = {
#include "data_inc/D_L11_002C1F90.inc"
};

char gondola_chase_helicopter_leave_hint[32] = {
#include "data_inc/D_L11_002C1FB0.inc"
};

/* Jump table of a switch. */
u32 switch_lvl04_gondola_chase_ctrl_update[10] = {
#include "data_inc/D_L11_002C1FD0.inc"
};

char lvl04_gondola_chase_ctrl_pvars_name[32] = {
#include "data_inc/D_L11_002C5DA0.inc"
};

/* Motion whose length sets the number of specks. */
VectorSlot gondola_chase_speck_motion[1] = {
#include "data_inc/D_L11_002C6150.inc"
};

VectorSlot gondola_chase_speck_box_size[1] = {
#include "data_inc/D_L11_002C6160.inc"
};

VectorSlot gondola_chase_speck_box_center[1] = {
#include "data_inc/D_L11_002C6170.inc"
};

MobyTypeInfo Lvl04GondolaChaseCtrl_typeInfo[1] = {
#include "data_inc/Lvl04GondolaChaseCtrl_typeInfo.inc"
};
