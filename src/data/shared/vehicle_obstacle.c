/* Movement with which the floating obstacles bob. */
ObstacleBob vehicle_obstacle_bob[1] = {0}; /* D_L08_001F06D8 */

/* Table of the shrapnel of each form. */
DataAddress vehicle_obstacle_shrapnel_groups[1] = {0}; /* D_L08_001F06E8 */

MobyTypeAddress vehicle_obstacle_moby_type[1] = {0}; /* D_L08_001F06EC */

LWSHRAPNEL_Config vehicle_obstacle_shrapnel_config[1] = {
#include "data_inc/D_L08_001F06F0.inc"
};

/* Shrapnel of the level whose pieces fall in the canal. */
LWSHRAPNEL_Config vehicle_obstacle_canal_shrapnel_config[1] = {
#include "data_inc/D_L08_001F0770.inc"
};

char vehicle_obstacle_class_name[16] = {
#include "data_inc/D_L08_00223CA0.inc"
};

/* Functions for the pieces of an obstacle in the canal. */
u32 vehicle_obstacle_canal_shrapnel_callbacks[2] = {
#include "data_inc/D_L08_00225098.inc"
};

/* Shape, sizes and reaction by the form of the obstacle. */
VehicleObstacleConfig vehicle_obstacle_config[49] = {
#include "data_inc/D_L08_002250A0.inc"
};

MobyTypeInfo VehicleObstacle_typeInfo[1] = {
#include "data_inc/VehicleObstacle_typeInfo.inc"
};
