/* Times in a row that the suck button was let go too early. */
s32 vacuum_short_hold_count[1] = {0}; /* D_L11_00285A64 */

s32 vacuum_shot_count[1] = {0}; /* D_L11_00285A68 */

char vacuum_class_name[8] = {
#include "data_inc/D_L11_002C37A0.inc"
};

/* Shown after the suck button was let go too early several times. */
char vacuum_hold_hint[24] = {
#include "data_inc/D_L11_002C3810.inc"
};

char vacuum_suck_line[16] = {
#include "data_inc/D_L11_002C3828.inc"
};

VectorSlot vacuum_first_person_offset[1] = {
#include "data_inc/D_L11_002C7860.inc"
};

/* Place of the nozzle on the bone of the gun. */
VectorSlot vacuum_nozzle_offset[1] = {
#include "data_inc/D_L11_002C7870.inc"
};

u32 vacuum_sounds[4] = {
#include "data_inc/D_L11_002C7880.inc"
};

/* How the gun looks for something to suck up. */
PLAYER_AutoAimConfigSlot vacuum_suction_aim[1] = {
#include "data_inc/D_L11_002C7890.inc"
};

/* How the gun looks for the target of its reticle. */
PLAYER_AutoAimConfigSlot vacuum_lock_on_aim[1] = {
#include "data_inc/D_L11_002C78B0.inc"
};

MobyTypeInfo Vacuum_typeInfo[1] = {
#include "data_inc/Vacuum_typeInfo.inc"
};

Vec3 g_vacuumShotOffset[1] = {
#include "data_inc/g_vacuumShotOffset.inc"
};
