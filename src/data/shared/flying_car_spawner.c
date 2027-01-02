/* Set when the setup of the spawners fails. */
u8 flying_cars_disabled[4] = {0}; /* D_L01_0026B8E8 */

/* Curve of each lane. */
DataAddress flying_car_lanes[1] = {0}; /* D_L01_0026B8EC */

/* Flag of each lane. */
DataAddress flying_car_lane_flags[1] = {0}; /* D_L01_0026B8F0 */

/* Cars of each lane. */
DataAddress flying_car_lane_cars[1] = {0}; /* D_L01_0026B8F4 */

/* Troupe of cars of each form. */
DataAddress flying_car_troupes[1] = {0}; /* D_L01_0026B8F8 */

u32 flying_car_troupe_count[1] = {0}; /* D_L01_0026B8FC */

MobyTypeAddress flying_car_spawner_moby_type[SIZE_flying_car_spawner_moby_type] = {0}; /* D_L01_0026B900 */

char flying_car_spawner_class_name[24] = {
#include "data_inc/D_L01_002A77C0.inc"
};

char flying_car_spawner_pvars_name[24] = {
#include "data_inc/D_L01_002ABEB8.inc"
};

MobyTypeInfo FlyingCarSpawner_typeInfo[1] = {
#include "data_inc/FlyingCarSpawner_typeInfo.inc"
};
