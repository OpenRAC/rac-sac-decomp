/* Particle system of the pieces of the boulder. */
s32 yeti_boulder_debris_system[1] = {
#include "data_inc/D_L08_001F081C.inc"
};

/* Particle system of the dust of the boulder. */
s32 yeti_boulder_dust_system[1] = {
#include "data_inc/D_L08_001F0820.inc"
};

DataAddress yeti_boulder_mesh[1] = {0}; /* D_L08_001F0824 */

char yeti_boulder_class_name[16] = {
#include "data_inc/D_L08_00223F78.inc"
};

char yeti_pvars_name[16] = {
#include "data_inc/D_L08_00225D00.inc"
};

/* Name hashes of the sounds. */
u32 yeti_sounds[2] = {
#include "data_inc/D_L08_00225D10.inc"
};

DUST_Config yeti_boulder_dust[1] = {
#include "data_inc/D_L08_00225D18.inc"
};

DEBRIS_ConfigSlot yeti_boulder_debris[1] = {
#include "data_inc/D_L08_00225D50.inc"
};

MobyTypeInfo YetiBoulder_typeInfo[1] = {
#include "data_inc/YetiBoulder_typeInfo.inc"
};

MobyTypeInfo Yeti_typeInfo[1] = {
#include "data_inc/Yeti_typeInfo.inc"
};
