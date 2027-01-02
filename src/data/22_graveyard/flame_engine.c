/* First of the blossoms that can stop an engine. */
u32 flame_engine_first_blossom[1] = {0}; /* D_L22_0027C3E4 */

/* End of the blossoms that can stop an engine. */
u32 flame_engine_end_blossom[1] = {0}; /* D_L22_0027C3E8 */

/* Particle system of the flame pillars. */
s32 flame_engine_dust_system[1] = {
#include "data_inc/D_L22_0027C3EC.inc"
};

char flame_engine_class_name[16] = {
#include "data_inc/D_L22_002B6040.inc"
};

char flame_engine_pvars_name[24] = {
#include "data_inc/D_L22_002BA738.inc"
};

/* Place of one of the two flame pillars. */
VectorSlot flame_engine_first_offset[1] = {
#include "data_inc/D_L22_002BA768.inc"
};

/* Place of one of the two flame pillars. */
VectorSlot flame_engine_second_offset[1] = {
#include "data_inc/D_L22_002BA778.inc"
};

MobyTypeInfo FlameEngine_typeInfo[1] = {
#include "data_inc/FlameEngine_typeInfo.inc"
};
