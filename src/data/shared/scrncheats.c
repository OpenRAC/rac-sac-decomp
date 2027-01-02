/* Storage of the items of the level menu. */
u8 level_menu_buffer[8192] = {0}; /* D_L01_00268370 */

/* Lists only the levels that the player can travel to. */
u8 level_menu_is_galactic_map[4] = {0}; /* D_L01_0026A370 */

/* Text tag that the next update prints. */
s32 level_menu_pending_text[1] = {0}; /* D_L01_0026A374 */

/* Name and number of each level. */
LevelListEntry level_menu_entries[30] = {
#include "data_inc/D_L01_0026A378.inc"
};

char cheat_reorder_test_text[16] = {
#include "data_inc/D_L01_002A0DD0.inc"
};

char cheat_level_select_title[48] = {
#include "data_inc/D_L01_002A0DE0.inc"
};

char level_menu_name_1[24] = {
#include "data_inc/D_L01_002A0E10.inc"
};

char level_menu_name_2[24] = {
#include "data_inc/D_L01_002A0E28.inc"
};

char level_menu_name_3[24] = {
#include "data_inc/D_L01_002A0E40.inc"
};

char level_menu_name_4[32] = {
#include "data_inc/D_L01_002A0E58.inc"
};

char level_menu_name_5[24] = {
#include "data_inc/D_L01_002A0E78.inc"
};

char level_menu_name_7[24] = {
#include "data_inc/D_L01_002A0E90.inc"
};

char level_menu_name_8[24] = {
#include "data_inc/D_L01_002A0EA8.inc"
};

char level_menu_name_9[24] = {
#include "data_inc/D_L01_002A0EC0.inc"
};

char level_menu_name_10[24] = {
#include "data_inc/D_L01_002A0ED8.inc"
};

char level_menu_name_11[24] = {
#include "data_inc/D_L01_002A0EF0.inc"
};

char level_menu_name_13[24] = {
#include "data_inc/D_L01_002A0F08.inc"
};

char level_menu_name_14[24] = {
#include "data_inc/D_L01_002A0F20.inc"
};

char level_menu_name_15[24] = {
#include "data_inc/D_L01_002A0F38.inc"
};

char level_menu_name_16[24] = {
#include "data_inc/D_L01_002A0F50.inc"
};

char level_menu_name_17[24] = {
#include "data_inc/D_L01_002A0F68.inc"
};

char level_menu_name_18[24] = {
#include "data_inc/D_L01_002A0F80.inc"
};

char level_menu_name_19[24] = {
#include "data_inc/D_L01_002A0F98.inc"
};

char level_menu_name_20[24] = {
#include "data_inc/D_L01_002A0FB0.inc"
};

char level_menu_name_21[24] = {
#include "data_inc/D_L01_002A0FC8.inc"
};

char level_menu_name_22[24] = {
#include "data_inc/D_L01_002A0FE0.inc"
};

char level_menu_name_23[24] = {
#include "data_inc/D_L01_002A0FF8.inc"
};

char level_menu_name_24[24] = {
#include "data_inc/D_L01_002A1010.inc"
};

char level_menu_name_25[24] = {
#include "data_inc/D_L01_002A1028.inc"
};

char level_menu_name_26[24] = {
#include "data_inc/D_L01_002A1040.inc"
};

char level_menu_name_27[24] = {
#include "data_inc/D_L01_002A1058.inc"
};

char level_menu_name_28[24] = {
#include "data_inc/D_L01_002A1070.inc"
};

char level_menu_name_29[24] = {
#include "data_inc/D_L01_002A1088.inc"
};

char level_menu_name_30[24] = {
#include "data_inc/D_L01_002A10A0.inc"
};

char level_menu_name_31[16] = {
#include "data_inc/D_L01_002A10B8.inc"
};

char level_menu_name_32[16] = {
#include "data_inc/D_L01_002A10C8.inc"
};

/* Screen limits of the list. */
s16 cheat_list_limits[12] = {
#include "data_inc/D_L01_002A10D8.inc"
};
