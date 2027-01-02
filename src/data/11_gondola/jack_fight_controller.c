/* Puffs that hide the vacuum while it appears. */
GENPAR_AppearPuffConfig jack_fight_vacuum_puff[1] = {
#include "data_inc/D_L11_00284DF8.inc"
};

s32 jack_fight_vacuum_puff_system[1] = {
#include "data_inc/D_L11_00284E38.inc"
};

/* Animation callback that the vacuum had before. */
u32 jack_fight_vacuum_callback[1] = {0}; /* D_L11_00284E3C */

char jack_fight_controller_class_name[24] = {
#include "data_inc/D_L11_002C1878.inc"
};

char jack_fight_start_line[16] = {
#include "data_inc/D_L11_002C18F8.inc"
};

char jack_fight_vacuum_line[16] = {
#include "data_inc/D_L11_002C1908.inc"
};

char jack_fight_controller_pvars_name[32] = {
#include "data_inc/D_L11_002C5A30.inc"
};

MobyTypeInfo JackFightController_typeInfo[1] = {
#include "data_inc/JackFightController_typeInfo.inc"
};
