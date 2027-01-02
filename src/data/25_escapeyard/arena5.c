MobyTypeInfo Arena5AlertButton_typeInfo[1] = {
#include "data_inc/Arena5AlertButton_typeInfo.inc"
};

MobyTypeInfoSlot Arena5Controller_typeInfo[1] = {
#include "data_inc/Arena5Controller_typeInfo.inc"
};

MobyTypeInfo Arena5SpotlightCtrl_typeInfo[1] = {
#include "data_inc/Arena5SpotlightCtrl_typeInfo.inc"
};

MobyAddress arena5_controller_moby[1] = {0}; /* D_L25_0029977C */

u8 arena5_bee_mines_released[4] = {0}; /* D_L25_00299780 */

s32 arena5_instigation_count[1] = {
#include "data_inc/D_L25_00299784.inc"
};

/* Frames that the camera still looks at the focus point. */
f32 arena5_focus_camera_time[1] = {0}; /* D_L25_00299788 */

u8 arena5_focus_camera_used[4] = {0}; /* D_L25_0029978C */

char arena5_alert_button_class_name[24] = {
#include "data_inc/D_L25_002D1760.inc"
};

/* Jump table of a switch. */
u32 switch_arena5_alert_button_update[8] = {
#include "data_inc/D_L25_002D17E0.inc"
};

char arena5_controller_class_name[24] = {
#include "data_inc/D_L25_002D18E8.inc"
};

/* Jump table of a switch. */
u32 switch_arena5_controller_update[10] = {
#include "data_inc/D_L25_002D1970.inc"
};

char arena5_spotlight_ctrl_class_name[24] = {
#include "data_inc/D_L25_002D1A10.inc"
};

/* Jump table of a switch. */
u32 switch_arena5_spotlight_ctrl_update[6] = {
#include "data_inc/D_L25_002D1A90.inc"
};

char arena5_alert_button_pvars_name[24] = {
#include "data_inc/D_L25_002D5C80.inc"
};

char arena5_spotlight_ctrl_pvars_name[32] = {
#include "data_inc/D_L25_002D5C98.inc"
};

u32 arena5_alert_button_colors[2] = {
#include "data_inc/D_L25_002D5CB8.inc"
};

/* Blended with the bright colors while the alert is on. */
u32 arena5_alert_button_dark_colors[2] = {
#include "data_inc/D_L25_002D5CC0.inc"
};

u32 arena5_alert_button_bright_colors[2] = {
#include "data_inc/D_L25_002D5CC8.inc"
};

char arena5_controller_pvars_name[24] = {
#include "data_inc/D_L25_002D5CD0.inc"
};

VirtualEntry _vt$18Arena5GuardContent[9] = {
#include "data_inc/_vt$18Arena5GuardContent.inc"
};
