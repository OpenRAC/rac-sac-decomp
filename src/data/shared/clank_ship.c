MobyTypeInfo ClankShip_typeInfo[1] = {
#include "data_inc/ClankShip_typeInfo.inc"
};

s32 clank_ship_exhaust_system[1] = {
#include "data_inc/D_L04_00289274.inc"
};

u32 clank_ship_main_joint_count[2] = {
#include "data_inc/D_L04_00289278.inc"
};

/* The bones of the main engines. */
RatchetShipExhaust_JointStorage clank_ship_main_joints[2] = {
#include "data_inc/D_L04_00289280.inc"
};

u32 clank_ship_thrust_joint_count[2] = {
#include "data_inc/D_L04_00289310.inc"
};

/* The bones of the thrust engines. */
RatchetShipExhaust_JointStorage clank_ship_thrust_joints[1] = {
#include "data_inc/D_L04_00289318.inc"
};

char clank_ship_class_name[16] = {
#include "data_inc/D_L04_002C6E30.inc"
};

u32 D_L04_002C6EA8[2] = {0}; /* D_L04_002C6EA8 */

/* Jump table of a switch. */
u32 switch_clank_ship_update[8] = {
#include "data_inc/D_L04_002C6EB0.inc"
};

/* Jump table of a switch. */
u32 switch_clank_ship_post_anim_cb[6] = {
#include "data_inc/D_L04_002C6ED0.inc"
};

char clank_ship_pvars_name[16] = {
#include "data_inc/D_L04_002CC058.inc"
};

/* How the ship turns on its path. */
SpringParamsSlot clank_ship_turn_spring[1] = {
#include "data_inc/D_L04_002CC078.inc"
};

/* Name hashes of the sounds. */
u32 clank_ship_sounds[4] = {
#include "data_inc/D_L04_002CC088.inc"
};
