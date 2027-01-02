s32 gadget_bot_capacitor_line_system[1] = {
#include "data_inc/D_L04_00289C08.inc"
};

s32 gadget_bot_capacitor_spark_system[1] = {
#include "data_inc/D_L04_00289C0C.inc"
};

/* Where the electric lines start and end; the origin is set at run time. */
ElectricLineCylinderParams gadget_bot_capacitor_cylinder[1] = {
#include "data_inc/D_L04_00289C10.inc"
};

/* The arcs to the bots that it charges. */
Electric_Config gadget_bot_capacitor_arcs[1] = {
#include "data_inc/D_L04_00289C48.inc"
};

char gadget_bot_capacitor_class_name[24] = {
#include "data_inc/D_L04_002C7CD8.inc"
};

char gadget_bot_capacitor_pvars_name[24] = {
#include "data_inc/D_L04_002CCE28.inc"
};

ElectricLineConfig gadget_bot_capacitor_lines[1] = {
#include "data_inc/D_L04_002CCE40.inc"
};

SPARK_Config gadget_bot_capacitor_sparks[1] = {
#include "data_inc/D_L04_002CCE68.inc"
};

MobyTypeInfo GadgetBotCapacitor_typeInfo[1] = {
#include "data_inc/GadgetBotCapacitor_typeInfo.inc"
};
