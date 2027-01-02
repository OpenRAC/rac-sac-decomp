s32 skier_charge_system[2] = {
#include "data_inc/D_L08_001F0438.inc"
};

VehicleConfig skier_vehicle_config[1] = {
#include "data_inc/D_L08_001F0440.inc"
};

VehicleConfig skier_second_vehicle_config[1] = {
#include "data_inc/D_L08_001F0490.inc"
};

GENPAR_SnowboardSprayConfig skier_spray_config[1] = {
#include "data_inc/D_L08_001F04E0.inc"
};

GENPAR_SnowboardClumpConfigSlot skier_clump_config[1] = {
#include "data_inc/D_L08_001F0520.inc"
};

SnowSprayConfig skier_snow_spray_config[1] = {
#include "data_inc/D_L08_001F0558.inc"
};

char skier_class_name[8] = {
#include "data_inc/D_L08_002236A0.inc"
};

/* Jump table of a switch. */
u32 switch_skier_content_update[6] = {
#include "data_inc/D_L08_00223710.inc"
};

VectorSlot skier_muzzle_offset[1] = {
#include "data_inc/D_L08_00224E68.inc"
};

/* Name hashes of the sounds. */
u32 skier_sounds[6] = {
#include "data_inc/D_L08_00224E78.inc"
};

/* Trail of a skier that has tripped. */
SnowTrailConfig skier_trip_trail[1] = {
#include "data_inc/D_L08_00224E90.inc"
};

/* One trail for each ski. */
SnowTrailConfig skier_ski_trails[2] = {
#include "data_inc/D_L08_00224EA0.inc"
};

VehicleEnemyConfig skier_movement[1] = {
#include "data_inc/D_L08_00224EC0.inc"
};

/* Movement in a phase of the attack when the formation is not in single file. */
VehicleEnemyConfig skier_shooting_movement[1] = {
#include "data_inc/D_L08_00224ED8.inc"
};

/* Look of the charge at the gun. */
EnergyChargeConfig skier_charge[1] = {
#include "data_inc/D_L08_00224EF0.inc"
};

EnergyEmitterConfig skier_charge_emitter[1] = {
#include "data_inc/D_L08_00224F20.inc"
};

/* Parts of the trip animation that throw up snow. */
AnimationTimeRange skier_trip_snow_times[4] = {
#include "data_inc/D_L08_00224F38.inc"
};

RIBBON_LinearSettings skier_trail_ribbon[1] = {
#include "data_inc/D_L08_00225E88.inc"
};

MobyTypeInfo Skier_typeInfo[1] = {
#include "data_inc/Skier_typeInfo.inc"
};

VirtualEntry _vt$12SkierContent[5] = {
#include "data_inc/_vt$12SkierContent.inc"
};
