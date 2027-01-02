s32 whirlpool_splash_system[1] = {
#include "data_inc/D_L17_001FAA68.inc"
};

s32 whirlpool_mist_system[1] = {
#include "data_inc/D_L17_001FAA6C.inc"
};

GENPAR_WhirlpoolSplashConfigSlot whirlpool_splash_particles[1] = {
#include "data_inc/D_L17_001FAA70.inc"
};

GENPAR_WhirlpoolSplashConfig whirlpool_mist_particles[1] = {
#include "data_inc/D_L17_001FAAB8.inc"
};

/* Address of the sphere that draws the explosion of a mine. */
DataAddress vehicle_mine_explosion_vertices[2] = {0}; /* D_L17_001FAC00 */

char vehicle_obstacle_mine_class_name[24] = {
#include "data_inc/D_L17_0022E8D8.inc"
};

char vehicle_obstacle_whirlpool_class_name[32] = {
#include "data_inc/D_L17_0022E9E0.inc"
};

char vehicle_obstacle_mine_seeking_pvars_name[32] = {
#include "data_inc/D_L17_0022F200.inc"
};

FiveVectors vehicle_mine_glow_offsets[1] = {
#include "data_inc/D_L17_002311D8.inc"
};

Vec2 vehicle_mine_explosion_texture_scale[1] = {
#include "data_inc/D_L17_00231218.inc"
};

SplashParams vehicle_mine_explosion_splashes[4] = {
#include "data_inc/D_L17_00231220.inc"
};

MobyTypeInfo VehicleObstacleMineSeeking_typeInfo[1] = {
#include "data_inc/VehicleObstacleMineSeeking_typeInfo.inc"
};

MobyTypeInfo VehicleObstacleMine_typeInfo[1] = {
#include "data_inc/VehicleObstacleMine_typeInfo.inc"
};

MobyTypeInfo VehicleObstacleWhirlpool_typeInfo[1] = {
#include "data_inc/VehicleObstacleWhirlpool_typeInfo.inc"
};
