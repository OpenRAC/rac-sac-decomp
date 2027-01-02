MobyTypeAddress wind_wall_moby_type[1] = {0}; /* D_L30_0025E334 */

DataAddress wind_wall_full_ring_mesh[1] = {0}; /* D_L30_0025E338 */

DataAddress wind_wall_quarter_ring_mesh[1] = {0}; /* D_L30_0025E340 */

char wind_wall_class_name[16] = {
#include "data_inc/D_L30_00296F50.inc"
};

char wind_wall_pvars_name[16] = {
#include "data_inc/D_L30_00298548.inc"
};

TornadoConfig wind_fire_vortex[1] = {
#include "data_inc/D_L30_00298D20.inc"
};

MobyTypeInfo WindWall_typeInfo[1] = {
#include "data_inc/WindWall_typeInfo.inc"
};

VirtualEntry _vt$14WindFireAttack[16] = {
#include "data_inc/_vt$14WindFireAttack.inc"
};
