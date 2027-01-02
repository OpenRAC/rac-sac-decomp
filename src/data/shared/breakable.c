u8 breakable_gives_bolts[4] = {
#include "data_inc/D_L01_00253FCC.inc"
};

/* Stands for the object type of a breakable object. */
MobyTypeRecord breakable_moby_type[1] = {
#include "data_inc/D_L01_00253FD8.inc"
};

LWSHRAPNEL_Config breakable_shrapnel_config[1] = {
#include "data_inc/D_L01_00254028.inc"
};

BLAST_EmitterConfigSlot breakable_smoke_config[1] = {
#include "data_inc/D_L01_002540A8.inc"
};

BLAST_GroupConfig breakable_smoke_group_config[1] = {
#include "data_inc/D_L01_002540E0.inc"
};

/* Bolts that the breakable scenery of each level holds. */
s32 breakable_bolt_budgets[32] = {
#include "data_inc/D_L01_00293E90.inc"
};

LWSHRAPNEL_VTable breakable_shrapnel_callbacks[1] = {
#include "data_inc/D_L01_00293F10.inc"
};

AudioEventParams breakable_noise[1] = {
#include "data_inc/D_L01_00293F18.inc"
};

BreakableForm breakable_form_template[1] = {0}; /* D_L01_00293F30 */

char breakable_type_name[32] = {
#include "data_inc/D_L01_00293F68.inc"
};

MobyTypeInfo breakable_type_info[1] = {
#include "data_inc/D_L01_00293F88.inc"
};

/* Sounds of breakable scenery by class. */
BreakableSound breakable_sounds[20] = {
#include "data_inc/D_L01_00293FF0.inc"
};

/* Bolts shared by the breakables of the level; negative until it is chosen. */
s32 g_breakable_boltTotal[1] = {
#include "data_inc/g_breakable_boltTotal.inc"
};

s32 g_breakable_inited[1] = {0}; /* g_breakable_inited */
