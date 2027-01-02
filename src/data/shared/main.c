/* Set while a movie takes the place of the scene; the fog is left out. */
u8 scene_was_skipped[4] = {0}; /* D_L01_0024D578 */

DataAddress current_level_definition[1] = {0}; /* D_L01_0024D57C */

/* Unloaded when the level shuts down. */
DataAddress level_world[2] = {0}; /* D_L01_0024D580 */

/* Returned for a number with the wrong sign. */
char main_text_wrong_sign[12] = {
#include "data_inc/D_L01_0027E2B8.inc"
};

char level_name_0[16] = {
#include "data_inc/D_L01_00292088.inc"
};

char level_name_1[24] = {
#include "data_inc/D_L01_00292098.inc"
};

char level_name_2[16] = {
#include "data_inc/D_L01_002920B0.inc"
};

char level_name_3[16] = {
#include "data_inc/D_L01_002920C0.inc"
};

char level_name_4[24] = {
#include "data_inc/D_L01_002920D0.inc"
};

char level_name_5[16] = {
#include "data_inc/D_L01_002920E8.inc"
};

char level_name_7[24] = {
#include "data_inc/D_L01_002920F8.inc"
};

char level_name_8[24] = {
#include "data_inc/D_L01_00292110.inc"
};

char level_name_9[24] = {
#include "data_inc/D_L01_00292128.inc"
};

char level_name_10[24] = {
#include "data_inc/D_L01_00292140.inc"
};

char level_name_11[16] = {
#include "data_inc/D_L01_00292158.inc"
};

char level_name_12[16] = {
#include "data_inc/D_L01_00292168.inc"
};

char level_name_13[16] = {
#include "data_inc/D_L01_00292178.inc"
};

char level_name_14[16] = {
#include "data_inc/D_L01_00292188.inc"
};

char level_name_15[24] = {
#include "data_inc/D_L01_00292198.inc"
};

char level_name_16[16] = {
#include "data_inc/D_L01_002921B0.inc"
};

char level_name_17[16] = {
#include "data_inc/D_L01_002921C0.inc"
};

char level_name_18[16] = {
#include "data_inc/D_L01_002921D0.inc"
};

char level_name_19[16] = {
#include "data_inc/D_L01_002921E0.inc"
};

char level_name_20[24] = {
#include "data_inc/D_L01_002921F0.inc"
};

char level_name_21[16] = {
#include "data_inc/D_L01_00292208.inc"
};

char level_name_22[24] = {
#include "data_inc/D_L01_00292218.inc"
};

char level_name_23[16] = {
#include "data_inc/D_L01_00292230.inc"
};

char level_name_24[24] = {
#include "data_inc/D_L01_00292240.inc"
};

char level_name_25[24] = {
#include "data_inc/D_L01_00292258.inc"
};

char level_name_26[16] = {
#include "data_inc/D_L01_00292270.inc"
};

char level_name_27[24] = {
#include "data_inc/D_L01_00292280.inc"
};

char level_name_28[24] = {
#include "data_inc/D_L01_00292298.inc"
};

char level_name_29[16] = {
#include "data_inc/D_L01_002922B0.inc"
};

char level_name_30[16] = {
#include "data_inc/D_L01_002922C0.inc"
};

char level_name_31[16] = {
#include "data_inc/D_L01_002922D0.inc"
};

char level_name_32[16] = {
#include "data_inc/D_L01_002922E0.inc"
};

char engine_memory_used_format[32] = {
#include "data_inc/D_L01_00292480.inc"
};

char engine_memory_total_format[32] = {
#include "data_inc/D_L01_002924A0.inc"
};

char all_loading_event[16] = {
#include "data_inc/D_L01_002924C0.inc"
};

DataAddress G_pMainDebugMenu[1] = {0}; /* G_pMainDebugMenu */

/* Name of each level definition, by level number. */
TextAddress g_main_LevelName[] = {
#include "data_inc/g_main_LevelName.inc"
};
