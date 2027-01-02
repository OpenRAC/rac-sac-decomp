char powerup_health_class_name[16] = {
#include "data_inc/D_L01_002A91E8.inc"
};

/* Jump table of a switch. */
u32 switch_powerup_health_update[6] = {
#include "data_inc/D_L01_002A9260.inc"
};

char powerup_health_pvars_name[24] = {
#include "data_inc/D_L01_002AB700.inc"
};

/* Jump table of a switch. */
u32 switch_powerup_health_update_2[6] = {
#include "data_inc/D_L03_002D2350.inc"
};

char powerup_ammo_vehicle_class_name[24] = {
#include "data_inc/D_L08_002234F0.inc"
};

/* Base of the random sideways share of the flight to the player. */
f32 powerup_ammo_vehicle_side_base[2] = {
#include "data_inc/D_L08_00223570.inc"
};

char powerup_health_vehicle_class_name[24] = {
#include "data_inc/D_L08_00223578.inc"
};

u32 D_L08_002235F8[2] = {0}; /* D_L08_002235F8 */

/* Jump table of a switch. */
u32 switch_powerup_health_vehicle_update[6] = {
#include "data_inc/D_L08_00223600.inc"
};

VectorSlot powerup_health_vehicle_gravity[1] = {
#include "data_inc/D_L08_00223618.inc"
};

char powerup_ammo_vehicle_pvars_name[24] = {
#include "data_inc/D_L08_002243A8.inc"
};

char powerup_health_vehicle_pvars_name[32] = {
#include "data_inc/D_L08_00224490.inc"
};

MobyTypeInfo PowerupAmmoVehicle_typeInfo[1] = {
#include "data_inc/PowerupAmmoVehicle_typeInfo.inc"
};

MobyTypeInfo PowerupHealthVehicle_typeInfo[1] = {
#include "data_inc/PowerupHealthVehicle_typeInfo.inc"
};

MobyTypeInfo PowerupHealth_typeInfo[1] = {
#include "data_inc/PowerupHealth_typeInfo.inc"
};

MobyTypeAddress g_pPowerupHealthType[1] = {0}; /* g_pPowerupHealthType */

MobyTypeAddress g_pPowerupHealthVehicleType[1] = {0}; /* g_pPowerupHealthVehicleType */
