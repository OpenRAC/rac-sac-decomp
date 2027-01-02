s32 lvl07_generator_spark_system[2] = {
#include "data_inc/D_L20_00206C70.inc"
};

/* Electric arcs between the two poles of the generator. */
Electric_ConfigSlot lvl07_generator_pole_arcs[1] = {
#include "data_inc/D_L20_00206C78.inc"
};

/* Electric arcs from the antenna of the bot to the generator. */
Electric_Config lvl07_generator_antenna_arcs[1] = {
#include "data_inc/D_L20_00206CC0.inc"
};

char lvl07_generator_class_name[16] = {
#include "data_inc/D_L20_0023CEE0.inc"
};

char lvl07_generator_pvars_name[24] = {
#include "data_inc/D_L20_0023E4A0.inc"
};

u32 lvl07_generator_sounds[2] = {
#include "data_inc/D_L20_0023E4B8.inc"
};

/* Places of the two lower poles. */
Vec3 lvl07_generator_lower_poles[2] = {
#include "data_inc/D_L20_0023E4C0.inc"
};

/* Places of the two upper poles. */
Vec3 lvl07_generator_upper_poles[2] = {
#include "data_inc/D_L20_0023E4D8.inc"
};

SPARK_Config lvl07_generator_sparks[1] = {
#include "data_inc/D_L20_0023E4F0.inc"
};

MobyTypeInfo Lvl07Generator_typeInfo[1] = {
#include "data_inc/Lvl07Generator_typeInfo.inc"
};
