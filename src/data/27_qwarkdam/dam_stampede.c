/* Particle system of the dust. */
s32 dam_stampede_dust_system[1] = {
#include "data_inc/D_L27_0020BB14.inc"
};

/* The stampede that runs, if there is one. */
DataAddress dam_stampede_active[1] = {0}; /* D_L27_0020BB18 */

char dam_stampede_class_name[16] = {
#include "data_inc/D_L27_00241338.inc"
};

char dam_stampede_pvars_name[24] = {
#include "data_inc/D_L27_002427C0.inc"
};

VectorSlot dam_stampede_player_start[1] = {
#include "data_inc/D_L27_00242B30.inc"
};

VectorSlot dam_stampede_start[1] = {
#include "data_inc/D_L27_00242B40.inc"
};

DUST_Config dam_stampede_dust_config[1] = {
#include "data_inc/D_L27_00242B50.inc"
};

MobyTypeInfo DamStampede_typeInfo[1] = {
#include "data_inc/DamStampede_typeInfo.inc"
};
