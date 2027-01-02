/* Pieces of a broken barricade. */
LWSHRAPNEL_Config lvl08_barricade_shrapnel[1] = {
#include "data_inc/D_L23_0020C6C0.inc"
};

/* Model that glows and is hidden when the satellite is hit. */
DataAddress lvl08_satellite_model[1] = {0}; /* D_L23_0020C740 */

/* The satellite, or null. */
MobyAddress lvl08_satellite_moby[1] = {0}; /* D_L23_0020C744 */

MobyTypeAddress lvl08_thorns_moby_type[1] = {0}; /* D_L23_0020C748 */

/* Particle system of the dust around a rising thorn. */
u32 lvl08_thorns_dust_system[1] = {
#include "data_inc/D_L23_0020C74C.inc"
};

char lvl08_barricade_class_name[16] = {
#include "data_inc/D_L23_00242858.inc"
};

/* Name of the free list of geometry instances. */
char ape_geom_instance_allocator_name[96] = {
#include "data_inc/D_L23_00242948.inc"
};

char lvl08_secret_class_name[16] = {
#include "data_inc/D_L23_002429A8.inc"
};

char lvl08_spike_wall_class_name[16] = {
#include "data_inc/D_L23_00242A98.inc"
};

char lvl08_thorn_spawner_class_name[24] = {
#include "data_inc/D_L23_00242BA0.inc"
};

char lvl08_satellite_pvars_name[24] = {
#include "data_inc/D_L23_00243AB0.inc"
};

char lvl08_barricade_pvars_name[24] = {
#include "data_inc/D_L23_00243B48.inc"
};

FloatRange lvl08_satellite_shake_distances[1] = {
#include "data_inc/D_L23_00243B60.inc"
};

char lvl08_secret_pvars_name[24] = {
#include "data_inc/D_L23_00243B68.inc"
};

char lvl08_spike_pvars_name[16] = {
#include "data_inc/D_L23_00243B80.inc"
};

/* How the spike goes into the ground. */
SpringParamsSlot lvl08_spike_motion[1] = {
#include "data_inc/D_L23_00243B90.inc"
};

char lvl08_spike_wall_pvars_name[24] = {
#include "data_inc/D_L23_00243BA0.inc"
};

ACTOR_Type lvl08_spike_wall_actor_type[1] = {
#include "data_inc/D_L23_00243BB8.inc"
};

ACTOR_Type lvl08_spike_wall_spike_actor_type[1] = {
#include "data_inc/D_L23_00243BE0.inc"
};

/* Dust around a rising thorn. */
PESTICIDE_Config lvl08_thorns_dust[1] = {
#include "data_inc/D_L23_00243C08.inc"
};

char lvl08_thorn_spawner_pvars_name[24] = {
#include "data_inc/D_L23_00243C58.inc"
};

MobyTypeInfo Lvl08Barricade_typeInfo[1] = {
#include "data_inc/Lvl08Barricade_typeInfo.inc"
};

MobyTypeInfo Lvl08Satellite_typeInfo[1] = {
#include "data_inc/Lvl08Satellite_typeInfo.inc"
};

MobyTypeInfo Lvl08Secret_typeInfo[1] = {
#include "data_inc/Lvl08Secret_typeInfo.inc"
};

MobyTypeInfo Lvl08SpikeWall_typeInfo[1] = {
#include "data_inc/Lvl08SpikeWall_typeInfo.inc"
};

MobyTypeInfo Lvl08Spike_typeInfo[1] = {
#include "data_inc/Lvl08Spike_typeInfo.inc"
};

MobyTypeInfo Lvl08ThornSpawner_typeInfo[1] = {
#include "data_inc/Lvl08ThornSpawner_typeInfo.inc"
};

MobyTypeInfo Lvl08Thorns_typeInfo[1] = {
#include "data_inc/Lvl08Thorns_typeInfo.inc"
};
