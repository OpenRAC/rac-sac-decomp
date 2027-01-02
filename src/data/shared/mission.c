/* Text number of the first challenge of each arena. */
s32 arena_first_challenge_labels[8] = {
#include "data_inc/D_L01_0024D660.inc"
};

/* Keeps a second story mission from opening. */
s32 story_mission_open[1] = {0}; /* D_L01_0024EBA8 */

u32 mission_type_icons[6] = {
#include "data_inc/D_L01_0025EE30.inc"
};

u32 mission_type_descriptions[6] = {
#include "data_inc/D_L01_0025EE48.inc"
};

u32 mission_type_names[6] = {
#include "data_inc/D_L01_0025EE60.inc"
};

/* Jump table of a switch. */
u32 switch_mission_active_challenge_num[28] = {
#include "data_inc/D_L01_00292CA0.inc"
};

/* Jump table of a switch. */
u32 switch_mission_collect_challenge_labels[28] = {
#include "data_inc/D_L01_00292D10.inc"
};

/* Jump table of a switch. */
u32 D_L01_00292D80[12] = {
#include "data_inc/D_L01_00292D80.inc"
};

/* Jump table of a switch. */
u32 switch_mission_fulfill_condition[10] = {
#include "data_inc/D_L01_00292DB0.inc"
};

/* Text numbers of the help line, ended by zero. */
u32 mission_menu_help_line[6] = {
#include "data_inc/D_L01_002A0088.inc"
};

VirtualEntry _vt$11MissionFail[13] = {
#include "data_inc/_vt$11MissionFail.inc"
};

VirtualEntry _vt$15MissionFailFall[13] = {
#include "data_inc/_vt$15MissionFailFall.inc"
};

/* Missions of each level and their number, by level number. */
LevelMissions g_MISSION_LEVEL_LIST[33] = {
#include "data_inc/g_MISSION_LEVEL_LIST.inc"
};
