MobyTypeAddress enemy_van_moby_type[1] = {0}; /* D_L26_00203B8C */

VehicleConfig enemy_van_vehicle[1] = {
#include "data_inc/D_L26_00203B90.inc"
};

s32 enemy_vehicle_missile_dust_system[1] = {
#include "data_inc/D_L26_00203BE0.inc"
};

s32 enemy_vehicle_missile_smoke_system[1] = {
#include "data_inc/D_L26_00203BE4.inc"
};

/* Jump table of a switch. */
u32 switch_enemy_car_content_update[6] = {
#include "data_inc/D_L26_00235A90.inc"
};

/* Jump table of a switch. */
u32 switch_enemy_cycle_content_update[8] = {
#include "data_inc/D_L26_00235B20.inc"
};

/* Jump table of a switch. */
u32 switch_enemy_elite_car_content_update[6] = {
#include "data_inc/D_L26_00235BE0.inc"
};

char enemy_van_class_name[16] = {
#include "data_inc/D_L26_00235BF8.inc"
};

char enemy_vehicle_missile_class_name[24] = {
#include "data_inc/D_L26_00235C70.inc"
};

char enemy_van_pvars_name[16] = {
#include "data_inc/D_L26_00237178.inc"
};

ThreeVectors enemy_van_mine_offsets[1] = {
#include "data_inc/D_L26_002374B0.inc"
};

VehicleEnemyConfig enemy_van_drive[1] = {
#include "data_inc/D_L26_002374D8.inc"
};

DUST_Config enemy_vehicle_missile_dust[1] = {
#include "data_inc/D_L26_002374F0.inc"
};

SmokeConfig enemy_vehicle_missile_smoke[1] = {
#include "data_inc/D_L26_00237528.inc"
};

MobyTypeInfo EnemyVan_typeInfo[1] = {
#include "data_inc/EnemyVan_typeInfo.inc"
};

MobyTypeInfo EnemyVehicleMissile_typeInfo[1] = {
#include "data_inc/EnemyVehicleMissile_typeInfo.inc"
};

VirtualEntry _vt$15EnemyCarContent[5] = {
#include "data_inc/_vt$15EnemyCarContent.inc"
};

VirtualEntry _vt$17EnemyCycleContent[5] = {
#include "data_inc/_vt$17EnemyCycleContent.inc"
};

VirtualEntry _vt$20EnemyEliteCarContent[5] = {
#include "data_inc/_vt$20EnemyEliteCarContent.inc"
};
