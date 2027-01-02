s32 enemy_jet_ski_charge_system[1] = {
#include "data_inc/D_L17_001FA2D4.inc"
};

VehicleConfig enemy_jet_ski_vehicle[1] = {
#include "data_inc/D_L17_001FA2D8.inc"
};

GENPAR_BoatSprayConfig enemy_jet_ski_spray_particles[1] = {
#include "data_inc/D_L17_001FA328.inc"
};

SoundCrossfaderConfig enemy_jet_ski_engine_crossfade[1] = {
#include "data_inc/D_L17_001FA368.inc"
};

char enemy_jet_ski_class_name[16] = {
#include "data_inc/D_L17_0022DD18.inc"
};

/* Jump table of a switch. */
u32 switch_enemy_jet_ski_update_fire[8] = {
#include "data_inc/D_L17_0022DD90.inc"
};

/* Point beside the player at which the rider aims. */
VectorSlot enemy_jet_ski_aim_offset[1] = {
#include "data_inc/D_L17_0022F718.inc"
};

VehicleEnemyConfig enemy_jet_ski_driving[1] = {
#include "data_inc/D_L17_0022F728.inc"
};

BoatTrailConfig enemy_jet_ski_trail[1] = {
#include "data_inc/D_L17_0022F788.inc"
};

VectorSlot enemy_jet_ski_spray_offset[1] = {
#include "data_inc/D_L17_0022F798.inc"
};

RIBBON_LinearSettings enemy_jet_ski_trail_ribbon[1] = {
#include "data_inc/D_L17_002312F8.inc"
};

MobyTypeInfo EnemyJetSki_typeInfo[1] = {
#include "data_inc/EnemyJetSki_typeInfo.inc"
};
