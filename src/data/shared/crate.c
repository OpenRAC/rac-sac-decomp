MobyTypeInfo CrateAmmoSpawned_typeInfo[1] = {
#include "data_inc/CrateAmmoSpawned_typeInfo.inc"
};

MobyTypeInfo CrateAmmoVehicle_typeInfo[1] = {
#include "data_inc/CrateAmmoVehicle_typeInfo.inc"
};

MobyTypeInfo CrateAmmo_typeInfo[1] = {
#include "data_inc/CrateAmmo_typeInfo.inc"
};

MobyTypeInfo CrateChunkController_typeInfo[1] = {
#include "data_inc/CrateChunkController_typeInfo.inc"
};

MobyTypeInfo CrateChunk_typeInfo[1] = {
#include "data_inc/CrateChunk_typeInfo.inc"
};

MobyTypeInfo CrateHealthSpawned_typeInfo[1] = {
#include "data_inc/CrateHealthSpawned_typeInfo.inc"
};

MobyTypeInfo CrateHealthVehicle_typeInfo[1] = {
#include "data_inc/CrateHealthVehicle_typeInfo.inc"
};

MobyTypeInfo CrateHealth_typeInfo[1] = {
#include "data_inc/CrateHealth_typeInfo.inc"
};

MobyTypeInfo Crate_typeInfo[1] = {
#include "data_inc/Crate_typeInfo.inc"
};

/* Flight of the pieces of a broken crate. */
LWSHRAPNEL_Config crate_chunk_shrapnel[1] = {
#include "data_inc/D_L01_0026B610.inc"
};

GENPAR_CrateSmokeOuterConfigSlot crate_outer_smoke[1] = {
#include "data_inc/D_L01_0026CBB0.inc"
};

GENPAR_CrateSmokeCenterConfig crate_center_smoke[1] = {
#include "data_inc/D_L01_0026CBF8.inc"
};

char crate_class_name[8] = {
#include "data_inc/D_L01_002A6FC0.inc"
};

char crate_ammo_class_name[16] = {
#include "data_inc/D_L01_002A7030.inc"
};

char crate_chunk_class_name[16] = {
#include "data_inc/D_L01_002A70A8.inc"
};

char crate_chunk_controller_class_name[24] = {
#include "data_inc/D_L01_002A7120.inc"
};

char crate_pvars_name[16] = {
#include "data_inc/D_L01_002AB5C8.inc"
};

u32 crate_sounds[2] = {
#include "data_inc/D_L01_002AB5D8.inc"
};

CrateShared_Config crate_config[1] = {
#include "data_inc/D_L01_002AB5E0.inc"
};

char crate_ammo_pvars_name[16] = {
#include "data_inc/D_L01_002AB5E8.inc"
};

u32 ammo_crate_sounds[2] = {
#include "data_inc/D_L01_002AB610.inc"
};

CrateShared_Config ammo_crate_config[1] = {
#include "data_inc/D_L01_002AB618.inc"
};

u32 crate_chunk_geometry_ids[14] = {
#include "data_inc/D_L01_002AB620.inc"
};

/* Forms of the chunks by kind of crate. */
CrateChunkFormTable crate_chunk_forms[1] = {
#include "data_inc/D_L01_002AB658.inc"
};

/* Corners from which the chunks fly in turn. */
HorizontalOffset crate_chunk_corners[4] = {
#include "data_inc/D_L01_002AB6C0.inc"
};

LWSHRAPNEL_VTable crate_chunk_shrapnel_callbacks[1] = {
#include "data_inc/D_L01_002AB6E0.inc"
};

char crate_health_pvars_name[24] = {
#include "data_inc/D_L01_002AB6E8.inc"
};

u32 health_crate_sounds[2] = {
#include "data_inc/D_L01_002AB718.inc"
};

CrateShared_Config health_crate_config[1] = {
#include "data_inc/D_L01_002AB720.inc"
};

Vec4 crate_collision_center[1] = {
#include "data_inc/D_L01_002AE8F0.inc"
};

/* Object types that count as crates. */
u32 crate_type_ids[5] = {
#include "data_inc/D_L01_002AE900.inc"
};

u32 D_L01_002AE914[1] = {
#include "data_inc/D_L01_002AE914.inc"
};

Vec4 crate_collision_size[1] = {
#include "data_inc/D_L01_002AE918.inc"
};

AudioEventParams crate_break_noise[1] = {
#include "data_inc/D_L01_002AE928.inc"
};

/* Half sides of the box that is tested for a crate below. */
VectorSlot crate_half_size[1] = {
#include "data_inc/D_L01_002AE940.inc"
};

char crate_ammo_spawned_class_name[24] = {
#include "data_inc/D_L03_002D0FB8.inc"
};

char crate_health_spawned_class_name[24] = {
#include "data_inc/D_L03_002D11A8.inc"
};

char crate_ammo_spawned_pvars_name[24] = {
#include "data_inc/D_L03_002D69C8.inc"
};

char crate_health_spawned_pvars_name[24] = {
#include "data_inc/D_L03_002D6AD0.inc"
};

char crate_ammo_vehicle_class_name[24] = {
#include "data_inc/D_L08_00222EB0.inc"
};

char crate_health_vehicle_class_name[24] = {
#include "data_inc/D_L08_00223028.inc"
};

/* Name hashes of the sounds. */
u32 vehicle_ammo_crate_sounds[2] = {
#include "data_inc/D_L08_002243C0.inc"
};

/* Name hashes of the sounds. */
u32 vehicle_health_crate_sounds[2] = {
#include "data_inc/D_L08_002244B0.inc"
};

VectorSlot G_CrateCollScale[1] = {
#include "data_inc/G_CrateCollScale.inc"
};
