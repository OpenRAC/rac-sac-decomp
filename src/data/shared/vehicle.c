/* Preview picture of each challenge. */
s32 vehicle_challenge_pictures_0[4] = {
#include "data_inc/D_L01_00268338.inc"
};

/* Preview picture of each challenge. */
s32 vehicle_challenge_pictures_1[4] = {
#include "data_inc/D_L01_00268348.inc"
};

/* Preview picture of each challenge. */
s32 vehicle_challenge_pictures_2[3] = {
#include "data_inc/D_L01_00268358.inc"
};

/* Map buffer that holds the items of the challenge menu. */
DataAddress vehicle_challenges_buffer[1] = {0}; /* D_L01_00268364 */

/* Record of the vehicle challenges of the level. */
DataAddress vehicle_challenges_info[1] = {0}; /* D_L01_00268368 */

/* Menu item whose description is on display. */
DataAddress vehicle_challenges_last_item[1] = {0}; /* D_L01_0026836C */

ChallengeLevel vehicle_challenge_levels[3] = {
#include "data_inc/D_L01_002A1400.inc"
};

/* Flags and bolts of the vehicle challenges, one row for each level that has them. */
VehicleChallengeTable vehicle_challenge_sections[1] = {
#include "data_inc/D_L01_002B4F40.inc"
};

/* Object that ends the chain of sections. */
MobyAddress vehicle_section_ender[1] = {0}; /* D_L08_001F080C */

/* Whether the starter must run again. */
u8 vehicle_section_starter_restart[4] = {0}; /* D_L08_001F0814 */

/* Tunnel that the player is in. */
MobyAddress active_vehicle_tunnel[1] = {0}; /* D_L08_001F0818 */

char vehicle_death_trigger_class_name[24] = {
#include "data_inc/D_L08_00223B28.inc"
};

char vehicle_mine_class_name[16] = {
#include "data_inc/D_L08_00223C28.inc"
};

char vehicle_section_ender_class_name[24] = {
#include "data_inc/D_L08_00223D90.inc"
};

char vehicle_section_starter_class_name[24] = {
#include "data_inc/D_L08_00223E10.inc"
};

char vehicle_tunnel_class_name[16] = {
#include "data_inc/D_L08_00223E90.inc"
};

/* One of the three lines after an enemy vehicle is destroyed. */
char vehicle_enemy_killed_line_1[24] = {
#include "data_inc/D_L08_00224048.inc"
};

/* One of the three lines after an enemy vehicle is destroyed. */
char vehicle_enemy_killed_line_2[24] = {
#include "data_inc/D_L08_00224060.inc"
};

/* One of the three lines after an enemy vehicle is destroyed. */
char vehicle_enemy_killed_line_3[24] = {
#include "data_inc/D_L08_00224078.inc"
};

char vehicle_tunnel_pvars_name[24] = {
#include "data_inc/D_L08_00224310.inc"
};

char vehicle_section_ender_pvars_name[32] = {
#include "data_inc/D_L08_00224728.inc"
};

char vehicle_death_trigger_pvars_name[32] = {
#include "data_inc/D_L08_00224E48.inc"
};

char vehicle_section_starter_pvars_name[32] = {
#include "data_inc/D_L08_00225008.inc"
};

/* Name hashes of the sounds. */
u32 vehicle_mine_sounds[2] = {
#include "data_inc/D_L08_00225090.inc"
};

MobyTypeInfo VehicleDeathTrigger_typeInfo[1] = {
#include "data_inc/VehicleDeathTrigger_typeInfo.inc"
};

MobyTypeInfo VehicleMine_typeInfo[1] = {
#include "data_inc/VehicleMine_typeInfo.inc"
};

MobyTypeInfo VehicleSectionEnder_typeInfo[1] = {
#include "data_inc/VehicleSectionEnder_typeInfo.inc"
};

MobyTypeInfo VehicleSectionStarter_typeInfo[1] = {
#include "data_inc/VehicleSectionStarter_typeInfo.inc"
};

MobyTypeInfo VehicleTunnel_typeInfo[1] = {
#include "data_inc/VehicleTunnel_typeInfo.inc"
};
