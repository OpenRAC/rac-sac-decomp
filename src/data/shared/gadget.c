/* Stands for no modification. */
GadgetMod empty_gadget_mod[1] = {0}; /* D_L01_00251F50 */

/* The gadget state was set up in this level. */
u8 gadget_dbase_ready[4] = {0}; /* D_L01_00253218 */

/* Name hashes of the types that count as widgets. */
u32 gadget_bot_widget_types[9] = {
#include "data_inc/D_L01_0026D098.inc"
};

char gadget_2_internal_name[8] = {
#include "data_inc/D_L01_00292DE0.inc"
};

char gadget_3_internal_name[16] = {
#include "data_inc/D_L01_00292DE8.inc"
};

char gadget_4_internal_name[16] = {
#include "data_inc/D_L01_00292DF8.inc"
};

char gadget_5_internal_name[16] = {
#include "data_inc/D_L01_00292E08.inc"
};

char gadget_6_internal_name[16] = {
#include "data_inc/D_L01_00292E18.inc"
};

char gadget_7_internal_name[16] = {
#include "data_inc/D_L01_00292E28.inc"
};

char gadget_8_internal_name[16] = {
#include "data_inc/D_L01_00292E38.inc"
};

char gadget_9_internal_name[16] = {
#include "data_inc/D_L01_00292E48.inc"
};

char gadget_10_internal_name[8] = {
#include "data_inc/D_L01_00292E58.inc"
};

char gadget_11_internal_name[16] = {
#include "data_inc/D_L01_00292E60.inc"
};

char gadget_12_internal_name[16] = {
#include "data_inc/D_L01_00292E70.inc"
};

char gadget_13_internal_name[16] = {
#include "data_inc/D_L01_00292E80.inc"
};

char gadget_14_internal_name[16] = {
#include "data_inc/D_L01_00292E90.inc"
};

char gadget_15_internal_name[16] = {
#include "data_inc/D_L01_00292EA0.inc"
};

char gadget_16_internal_name[24] = {
#include "data_inc/D_L01_00292EB0.inc"
};

char gadget_17_internal_name[16] = {
#include "data_inc/D_L01_00292EC8.inc"
};

char gadget_18_internal_name[16] = {
#include "data_inc/D_L01_00292ED8.inc"
};

char gadget_19_internal_name[16] = {
#include "data_inc/D_L01_00292EE8.inc"
};

char gadget_20_internal_name[8] = {
#include "data_inc/D_L01_00292EF8.inc"
};

char gadget_21_internal_name[24] = {
#include "data_inc/D_L01_00292F00.inc"
};

char gadget_22_internal_name[16] = {
#include "data_inc/D_L01_00292F18.inc"
};

char gadget_23_internal_name[16] = {
#include "data_inc/D_L01_00292F28.inc"
};

char gadget_24_internal_name[16] = {
#include "data_inc/D_L01_00292F38.inc"
};

char gadget_25_internal_name[16] = {
#include "data_inc/D_L01_00292F48.inc"
};

char gadget_26_internal_name[16] = {
#include "data_inc/D_L01_00292F58.inc"
};

char gadget_27_internal_name[16] = {
#include "data_inc/D_L01_00292F68.inc"
};

char gadget_28_internal_name[24] = {
#include "data_inc/D_L01_00292F78.inc"
};

char gadget_29_internal_name[24] = {
#include "data_inc/D_L01_00292F90.inc"
};

char gadget_30_internal_name[24] = {
#include "data_inc/D_L01_00292FA8.inc"
};

char gadget_31_internal_name[24] = {
#include "data_inc/D_L01_00292FC0.inc"
};

char gadget_32_internal_name[16] = {
#include "data_inc/D_L01_00292FD8.inc"
};

char gadget_33_internal_name[8] = {
#include "data_inc/D_L01_00292FE8.inc"
};

char gadget_34_internal_name[16] = {
#include "data_inc/D_L01_00292FF0.inc"
};

char gadget_35_internal_name[16] = {
#include "data_inc/D_L01_00293000.inc"
};

char gadget_36_internal_name[16] = {
#include "data_inc/D_L01_00293010.inc"
};

char gadget_37_internal_name[16] = {
#include "data_inc/D_L01_00293020.inc"
};

char gadget_38_internal_name[16] = {
#include "data_inc/D_L01_00293030.inc"
};

char gadget_39_internal_name[16] = {
#include "data_inc/D_L01_00293040.inc"
};

/* Flags and bolts of the gadget bot challenges, one row for each level that has them. */
GadgetBotSectionTable gadget_bot_sections[1] = {
#include "data_inc/D_L01_002B4ED0.inc"
};

/* A bot was repaired, so the help about it can stop. */
u8 gadget_bot_repaired[4] = {0}; /* D_L04_00289A08 */

/* Seconds since the help about repairs. */
f32 gadget_bot_repair_help_timer[1] = {0}; /* D_L04_00289A0C */

s32 gadget_bot_panel_spark_system[1] = {
#include "data_inc/D_L04_00289CA4.inc"
};

LWSHRAPNEL_Config gadget_bot_panel_shrapnel[1] = {
#include "data_inc/D_L04_00289CA8.inc"
};

char gadget_bot_repair_help_name[20] = {
#include "data_inc/D_L04_002C7C48.inc"
};

/* The largest float, for a timer that does not end. */
f32 gadget_bot_swing_endless_time[1] = {
#include "data_inc/D_L04_002C7C5C.inc"
};

char gadget_bot_button_class_name[16] = {
#include "data_inc/D_L04_002C7C60.inc"
};

char gadget_bot_challenge_class_name[24] = {
#include "data_inc/D_L04_002C7D58.inc"
};

char gadget_bot_elevator_class_name[24] = {
#include "data_inc/D_L04_002C7E58.inc"
};

char gadget_bot_panel_class_name[16] = {
#include "data_inc/D_L04_002C7ED8.inc"
};

char gadget_bot_wheel_class_name[16] = {
#include "data_inc/D_L04_002C7FF0.inc"
};

char gadget_bot_widget_group_class_name[24] = {
#include "data_inc/D_L04_002C8068.inc"
};

char gadget_bot_wheel_pvars_name[24] = {
#include "data_inc/D_L04_002CCBC8.inc"
};

/* How a bot turns under the control of the player. */
SpringParamsSlot gadget_bot_player_turn_spring[1] = {
#include "data_inc/D_L04_002CCC00.inc"
};

/* How far before a wheel each bot walks. */
f32 gadget_bot_wheel_follow_distances[4] = {
#include "data_inc/D_L04_002CCC40.inc"
};

/* How a bot walks to an enemy. */
NavigateParams gadget_bot_aggressive_navigation[1] = {
#include "data_inc/D_L04_002CCCB8.inc"
};

/* How a bot walks to a thing that it will use. */
NavigateParams gadget_bot_approach_navigation[1] = {
#include "data_inc/D_L04_002CCCE8.inc"
};

/* How a bot moves in a stack. */
NavigateParams gadget_bot_stack_navigation[1] = {
#include "data_inc/D_L04_002CCD18.inc"
};

MobyShockedConfig gadget_bot_shocked_config[1] = {
#include "data_inc/D_L04_002CCDE0.inc"
};

char gadget_bot_button_pvars_name[24] = {
#include "data_inc/D_L04_002CCE10.inc"
};

char gadget_bot_challenge_pvars_name[24] = {
#include "data_inc/D_L04_002CCE90.inc"
};

char gadget_bot_elevator_pvars_name[24] = {
#include "data_inc/D_L04_002CCEC0.inc"
};

/* The place of the thing that rides on the platform. */
VectorSlot gadget_bot_elevator_attached_offset[1] = {
#include "data_inc/D_L04_002CCED8.inc"
};

char gadget_bot_panel_pvars_name[24] = {
#include "data_inc/D_L04_002CCEE8.inc"
};

VectorSlot gadget_bot_panel_spark_offset[1] = {
#include "data_inc/D_L04_002CCF00.inc"
};

SPARK_Config gadget_bot_panel_sparks[1] = {
#include "data_inc/D_L04_002CCF10.inc"
};

GadgetBotPanelKinds gadget_bot_panel_kinds[1] = {
#include "data_inc/D_L04_002CCF38.inc"
};

/* Half the box that a player stands under. */
VectorSlot gadget_bot_wheel_half_extent[1] = {
#include "data_inc/D_L04_002CCFD8.inc"
};

/* The place of a bot in the wheel. */
VectorSlot gadget_bot_wheel_player_offset[1] = {
#include "data_inc/D_L04_002CCFE8.inc"
};

/* The box that other bots keep away from, against the support. */
VectorSlot gadget_bot_wheel_avoid_scale[1] = {
#include "data_inc/D_L04_002CCFF8.inc"
};

char gadget_bot_widget_group_pvars_name[32] = {
#include "data_inc/D_L04_002CD008.inc"
};

s32 gadget_target_flash_system[2] = {
#include "data_inc/D_L11_00284700.inc"
};

/* Flash and icon of each kind of target. */
GadgetTargetData gadget_targets[5] = {
#include "data_inc/D_L11_00284708.inc"
};

/* Whether the icon textures are still to be made. */
u8 gadget_target_icons_pending[4] = {
#include "data_inc/D_L11_00284898.inc"
};

char gadget_target_class_name[16] = {
#include "data_inc/D_L11_002C0E00.inc"
};

/* Jump table of a switch. */
u32 switch_gadget_target_init[6] = {
#include "data_inc/D_L11_002C0E80.inc"
};

MobyTypeAddress gadget_bot_lever_moby_type[1] = {0}; /* D_L20_00206A5C */

char gadget_bot_lever_class_name[16] = {
#include "data_inc/D_L20_0023C700.inc"
};

char gadget_bot_swing_class_name[16] = {
#include "data_inc/D_L20_0023C890.inc"
};

char gadget_bot_lever_pvars_name[24] = {
#include "data_inc/D_L20_0023DDD8.inc"
};

char gadget_bot_swing_pvars_name[24] = {
#include "data_inc/D_L20_0023E178.inc"
};

/* State of each gadget: its levels, modifications, ammunition and experience. */
Gadget GADGET_g_GadgetList[40] = {
#include "data_inc/GADGET_g_GadgetList.inc"
};

/* Modifications by number. */
DataAddress GADGET_g_ModList[32] = {
#include "data_inc/GADGET_g_ModList.inc"
};

MobyTypeInfo GadgetBotButton_typeInfo[1] = {
#include "data_inc/GadgetBotButton_typeInfo.inc"
};

MobyTypeInfo GadgetBotChallenge_typeInfo[1] = {
#include "data_inc/GadgetBotChallenge_typeInfo.inc"
};

MobyTypeInfo GadgetBotElevator_typeInfo[1] = {
#include "data_inc/GadgetBotElevator_typeInfo.inc"
};

MobyTypeInfo GadgetBotLever_typeInfo[1] = {
#include "data_inc/GadgetBotLever_typeInfo.inc"
};

MobyTypeInfo GadgetBotPanel_typeInfo[1] = {
#include "data_inc/GadgetBotPanel_typeInfo.inc"
};

MobyTypeInfo GadgetBotSwing_typeInfo[1] = {
#include "data_inc/GadgetBotSwing_typeInfo.inc"
};

MobyTypeInfo GadgetBotWheel_typeInfo[1] = {
#include "data_inc/GadgetBotWheel_typeInfo.inc"
};

MobyTypeInfo GadgetBotWidgetGroup_typeInfo[1] = {
#include "data_inc/GadgetBotWidgetGroup_typeInfo.inc"
};

MobyTypeInfoSlot GadgetTarget_typeInfo[1] = {
#include "data_inc/GadgetTarget_typeInfo.inc"
};

VirtualEntry _vt$13GadgetBotFall[18] = {
#include "data_inc/_vt$13GadgetBotFall.inc"
};

VirtualEntry _vt$13GadgetBotWait[18] = {
#include "data_inc/_vt$13GadgetBotWait.inc"
};

VirtualEntry _vt$14GadgetBotDeath[18] = {
#include "data_inc/_vt$14GadgetBotDeath.inc"
};

VirtualEntry _vt$14GadgetBotState[18] = {
#include "data_inc/_vt$14GadgetBotState.inc"
};

VirtualEntry _vt$14GadgetBotSwing[18] = {
#include "data_inc/_vt$14GadgetBotSwing.inc"
};

VirtualEntry _vt$15GadgetBotAttack[18] = {
#include "data_inc/_vt$15GadgetBotAttack_fb96214c.inc"
};

VirtualEntry _vt$15GadgetBotFollow[18] = {
#include "data_inc/_vt$15GadgetBotFollow.inc"
};

VirtualEntry _vt$15GadgetBotGetHit[18] = {
#include "data_inc/_vt$15GadgetBotGetHit.inc"
};

VirtualEntry _vt$15GadgetBotRepair[18] = {
#include "data_inc/_vt$15GadgetBotRepair.inc"
};

VirtualEntry _vt$16GadgetBotGetHelm[18] = {
#include "data_inc/_vt$16GadgetBotGetHelm.inc"
};

VirtualEntry _vt$16GadgetBotInStack[18] = {
#include "data_inc/_vt$16GadgetBotInStack.inc"
};

VirtualEntry _vt$16GadgetBotInWheel[18] = {
#include "data_inc/_vt$16GadgetBotInWheel.inc"
};

VirtualEntry _vt$16GadgetBotOnStack[18] = {
#include "data_inc/_vt$16GadgetBotOnStack.inc"
};

VirtualEntry _vt$16GadgetBotShocked[18] = {
#include "data_inc/_vt$16GadgetBotShocked.inc"
};

VirtualEntry _vt$18GadgetBotCelebrate[18] = {
#include "data_inc/_vt$18GadgetBotCelebrate.inc"
};

VirtualEntry _vt$18GadgetBotExitWheel[18] = {
#include "data_inc/_vt$18GadgetBotExitWheel.inc"
};

VirtualEntry _vt$18GadgetBotHoldLever[18] = {
#include "data_inc/_vt$18GadgetBotHoldLever.inc"
};

VirtualEntry _vt$19GadgetBotAggressive[18] = {
#include "data_inc/_vt$19GadgetBotAggressive.inc"
};

VirtualEntry _vt$19GadgetBotGetOnStack[18] = {
#include "data_inc/_vt$19GadgetBotGetOnStack.inc"
};

VirtualEntry _vt$21GadgetBotControlStack[18] = {
#include "data_inc/_vt$21GadgetBotControlStack.inc"
};
