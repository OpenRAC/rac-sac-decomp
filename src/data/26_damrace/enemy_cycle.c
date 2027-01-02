s32 enemy_cycle_charge_system[1] = {
#include "data_inc/D_L26_002039DC.inc"
};

VehicleConfig enemy_cycle_vehicle[1] = {
#include "data_inc/D_L26_002039E0.inc"
};

VehicleConfig enemy_cycle_chase_vehicle[1] = {
#include "data_inc/D_L26_00203A30.inc"
};

SoundCrossfaderConfigSlot enemy_cycle_engine_fade[1] = {
#include "data_inc/D_L26_00203A80.inc"
};

char enemy_cycle_class_name[16] = {
#include "data_inc/D_L26_00235AA8.inc"
};

/* Jump table of a switch. */
u32 switch_enemy_cycle_update_fire[8] = {
#include "data_inc/D_L26_00235B40.inc"
};

VectorSlot enemy_cycle_muzzle_offset[1] = {
#include "data_inc/D_L26_00237360.inc"
};

VectorSlot enemy_cycle_aim_offset[1] = {
#include "data_inc/D_L26_00237370.inc"
};

VehicleEnemyConfig enemy_cycle_drive[1] = {
#include "data_inc/D_L26_00237380.inc"
};

VehicleEnemyConfig enemy_cycle_chase_drive[1] = {
#include "data_inc/D_L26_00237398.inc"
};

EnergyChargeConfig enemy_cycle_charge[1] = {
#include "data_inc/D_L26_002373B0.inc"
};

EnergyEmitterConfig enemy_cycle_charge_emitter[1] = {
#include "data_inc/D_L26_002373E0.inc"
};

MobyTypeInfo EnemyCycle_typeInfo[1] = {
#include "data_inc/EnemyCycle_typeInfo.inc"
};
