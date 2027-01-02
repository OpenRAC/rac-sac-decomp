s32 gb_electrode_spark_system[2] = {
#include "data_inc/D_L28_00204E00.inc"
};

/* Arcs between the emitter and a bot. */
Electric_Config gadget_bot_emitter_arc[1] = {
#include "data_inc/D_L28_00204E08.inc"
};

/* The object that holds the energy barrier, if there is one. */
DataAddress gadget_bot_energy_manager[1] = {0}; /* D_L28_00204E4C */

/* Bolts between two neighbouring bots. */
Electric_Config gadget_bot_energy_bolt[1] = {
#include "data_inc/D_L28_00204E50.inc"
};

char gb_electrode_class_name[16] = {
#include "data_inc/D_L28_0023AFE0.inc"
};

char gb_emitter_class_name[16] = {
#include "data_inc/D_L28_0023B058.inc"
};

char gb_energy_class_name[16] = {
#include "data_inc/D_L28_0023B0D0.inc"
};

char gb_pillar_class_name[16] = {
#include "data_inc/D_L28_0023B230.inc"
};

char gb_electrode_pvars_name[24] = {
#include "data_inc/D_L28_0023C5A0.inc"
};

char gb_energy_pvars_name[16] = {
#include "data_inc/D_L28_0023C5B8.inc"
};

/* Sparks while the electrode is charged. */
SPARK_Config electrode_charge_sparks[1] = {
#include "data_inc/D_L28_0023C5C8.inc"
};

/* Sparks that run along the curve. */
SPARK_Config electrode_curve_sparks[1] = {
#include "data_inc/D_L28_0023C5F0.inc"
};

char gb_emitter_pvars_name[16] = {
#include "data_inc/D_L28_0023C618.inc"
};

char gb_pillar_pvars_name[16] = {
#include "data_inc/D_L28_0023C6F8.inc"
};

MobyTypeInfo GBElectrode_typeInfo[1] = {
#include "data_inc/GBElectrode_typeInfo.inc"
};

MobyTypeInfo GBEmitter_typeInfo[1] = {
#include "data_inc/GBEmitter_typeInfo.inc"
};

MobyTypeInfo GBEnergy_typeInfo[1] = {
#include "data_inc/GBEnergy_typeInfo.inc"
};

MobyTypeInfo GBPillar_typeInfo[1] = {
#include "data_inc/GBPillar_typeInfo.inc"
};
