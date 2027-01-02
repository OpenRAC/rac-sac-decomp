MobyAddress vehicle_formation_continue[1] = {0}; /* D_L08_001F06C4 */

MobyAddress vehicle_formation_active[1] = {0}; /* D_L08_001F06C8 */

s32 vehicle_formation_enemy_total[1] = {0}; /* D_L08_001F06CC */

s32 vehicle_formation_enemy_number[1] = {0}; /* D_L08_001F06D0 */

s32 vehicle_formation_continue_enemy_number[1] = {0}; /* D_L08_001F06D4 */

char vehicle_formation_class_name[24] = {
#include "data_inc/D_L08_00223BA8.inc"
};

char vehicle_formation_pvars_name[24] = {
#include "data_inc/D_L08_00224328.inc"
};

/* Places of the vehicles behind one another. */
HorizontalOffset vehicle_formation_file_offsets[3] = {
#include "data_inc/D_L08_00225028.inc"
};

/* Number, attacks and places of the vehicles by the kind of the formation. */
FormationShape vehicle_formation_shapes[3] = {
#include "data_inc/D_L08_00225040.inc"
};

/* Object type of the vehicles by the mode of the formation. */
u32 vehicle_formation_enemy_types[8] = {
#include "data_inc/D_L08_00225070.inc"
};

HorizontalOffset vehicle_formation_offsets_0[2] = {
#include "data_inc/D_L08_00225ED8.inc"
};

HorizontalOffset vehicle_formation_offsets_1[3] = {
#include "data_inc/D_L08_00225EE8.inc"
};

HorizontalOffset vehicle_formation_offsets_2[3] = {
#include "data_inc/D_L08_00225F00.inc"
};

MobyTypeInfo VehicleFormation_typeInfo[1] = {
#include "data_inc/VehicleFormation_typeInfo.inc"
};
