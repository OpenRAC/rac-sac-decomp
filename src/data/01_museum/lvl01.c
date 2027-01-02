/* Set when the matrix of a statue arm had no inverse. */
u8 statue_arm_inverse_failed[4] = {0}; /* D_L01_0026C4C4 */

char lvl01_button_handler_statue_on_class_name[32] = {
#include "data_inc/D_L01_002A87A8.inc"
};

char lvl01_force_field_class_name[16] = {
#include "data_inc/D_L01_002A8830.inc"
};

VectorSlot museum_force_field_scale[1] = {
#include "data_inc/D_L01_002A88A8.inc"
};

char lvl01_button_handler_statue_on_pvars_name[32] = {
#include "data_inc/D_L01_002AC808.inc"
};

char lvl01_statue_arm_pvars_name[24] = {
#include "data_inc/D_L01_002AC828.inc"
};

char lvl01_force_field_pvars_name[24] = {
#include "data_inc/D_L01_002AC840.inc"
};

/* Texture speed of the two layers. */
f32 lvl01_force_field_scroll_u[2] = {
#include "data_inc/D_L01_002AC858.inc"
};

/* Texture speed of the two layers. */
f32 lvl01_force_field_scroll_v[2] = {
#include "data_inc/D_L01_002AC860.inc"
};

StatueArmPose lvl01_statue_arm_poses[2] = {
#include "data_inc/D_L01_002AC868.inc"
};

MobyTypeInfo Lvl01ButtonHandlerStatueOn_typeInfo[1] = {
#include "data_inc/Lvl01ButtonHandlerStatueOn_typeInfo.inc"
};

MobyTypeInfo Lvl01StatueArm_typeInfo[1] = {
#include "data_inc/Lvl01StatueArm_typeInfo.inc"
};

MobyTypeInfo lvl01ForceField_typeInfo[1] = {
#include "data_inc/lvl01ForceField_typeInfo.inc"
};
