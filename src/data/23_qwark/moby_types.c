MobyTypeAddress space_lemon_moby_type[1] = {0}; /* D_L23_0020CB80 */

/* Particle system of the juice. */
u32 space_lemon_spark_system[1] = {
#include "data_inc/D_L23_0020CB84.inc"
};

/* Seconds since the last lemon was dropped. */
f32 space_lemon_drop_timer[1] = {0}; /* D_L23_0020CB88 */

char floaty_platform_class_name[16] = {
#include "data_inc/D_L23_00241B48.inc"
};

char nun_bus_class_name[8] = {
#include "data_inc/D_L23_00242D08.inc"
};

/* Name of one of the two lines of thanks. */
char nun_bus_first_thanks[16] = {
#include "data_inc/D_L23_00242D78.inc"
};

/* Name of one of the two lines of thanks. */
char nun_bus_second_thanks[16] = {
#include "data_inc/D_L23_00242D88.inc"
};

char floaty_platform_pvars_name[24] = {
#include "data_inc/D_L23_00243940.inc"
};

char nun_bus_pvars_name[16] = {
#include "data_inc/D_L23_002439E0.inc"
};

/* Turn of the bus towards its target. */
SpringParamsSlot nun_bus_turn_spring[1] = {
#include "data_inc/D_L23_002442F0.inc"
};

/* Place of the exhaust on the bus. */
VectorSlot nun_bus_jet_offset[1] = {
#include "data_inc/D_L23_00244300.inc"
};

/* Size of the trigger around a lemon. */
VectorSlot space_lemon_trigger_scale[1] = {
#include "data_inc/D_L23_002448E8.inc"
};

/* Juice that a stomped lemon squirts. */
SPARK_Config space_lemon_juice[1] = {
#include "data_inc/D_L23_002448F8.inc"
};

MobyTypeInfo FloatyPlatform_typeInfo[1] = {
#include "data_inc/FloatyPlatform_typeInfo.inc"
};

MobyTypeInfo NunBus_typeInfo[1] = {
#include "data_inc/NunBus_typeInfo.inc"
};

MobyTypeInfo SpaceLemon_typeInfo[1] = {
#include "data_inc/SpaceLemon_typeInfo.inc"
};
