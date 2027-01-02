/* Memory of the state machine of the Kingpin suit. */
s32 klunk_kingpin_states_size[1] = {0}; /* D_L30_0025D9B4 */

/* Particle system of the fire from the cane. */
s32 klunk_kingpin_cane_fire_system[2] = {
#include "data_inc/D_L30_0025D9B8.inc"
};

FinalBossMovementSlot klunk_kingpin_movement[1] = {
#include "data_inc/D_L30_0025D9C0.inc"
};

GENPAR_KingpinCaneFireConfig klunk_kingpin_cane_fire_config[1] = {
#include "data_inc/D_L30_0025D9D8.inc"
};

GENPAR_KingpinCaneFireConfig klunk_kingpin_wind_fire_config[1] = {
#include "data_inc/D_L30_0025DA18.inc"
};

char klunk_kingpin_class_name[16] = {
#include "data_inc/D_L30_00295CA0.inc"
};

/* Time for which the health bar stays. */
f32 klunk_kingpin_health_bar_time[1] = {
#include "data_inc/D_L30_00295D18.inc"
};

char klunk_kingpin_pvars_name[24] = {
#include "data_inc/D_L30_002984C8.inc"
};

/* Name hashes of the sounds. */
u32 klunk_kingpin_sounds[4] = {
#include "data_inc/D_L30_00298CF8.inc"
};

FinalBossCircleStrafeConfig klunk_kingpin_circle_strafe[1] = {
#include "data_inc/D_L30_00298D08.inc"
};

MobyTypeInfo KlunkKingpin_typeInfo[1] = {
#include "data_inc/KlunkKingpin_typeInfo.inc"
};
