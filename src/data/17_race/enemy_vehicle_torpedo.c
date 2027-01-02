s32 enemy_vehicle_torpedo_air_system[2] = {
#include "data_inc/D_L17_001FA418.inc"
};

GENPAR_BoatSprayConfig enemy_vehicle_torpedo_spray_particles[1] = {
#include "data_inc/D_L17_001FA420.inc"
};

BoatSprayConfigSlot enemy_vehicle_torpedo_spray[1] = {
#include "data_inc/D_L17_001FA460.inc"
};

/* Bubbles behind the torpedo. */
GENPAR_TorpedoAirConfig enemy_vehicle_torpedo_air_particles[1] = {
#include "data_inc/D_L17_001FA488.inc"
};

char enemy_vehicle_torpedo_class_name[24] = {
#include "data_inc/D_L17_0022DE28.inc"
};

VectorSlot enemy_vehicle_torpedo_spray_offset[1] = {
#include "data_inc/D_L17_0022F848.inc"
};

VectorSlot enemy_vehicle_torpedo_air_offset[1] = {
#include "data_inc/D_L17_0022F858.inc"
};

BoatTrailConfig enemy_vehicle_torpedo_trail[1] = {
#include "data_inc/D_L17_0022F868.inc"
};

RIBBON_LinearSettings enemy_vehicle_torpedo_trail_ribbon[1] = {
#include "data_inc/D_L17_00231348.inc"
};

MobyTypeInfo EnemyVehicleTorpedo_typeInfo[1] = {
#include "data_inc/EnemyVehicleTorpedo_typeInfo.inc"
};
