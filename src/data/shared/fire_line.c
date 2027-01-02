s32 fire_line_fire_system[1] = {
#include "data_inc/D_L03_00295788.inc"
};

s32 fire_line_smoke_system[1] = {
#include "data_inc/D_L03_0029578C.inc"
};

GENPAR_FireLineSmokeConfig fire_line_smoke[1] = {
#include "data_inc/D_L03_00295790.inc"
};

/* Ids of the particle systems by level of the whip. */
s32 fire_line_fire_systems[8] = {
#include "data_inc/D_L03_002957E0.inc"
};

GENPAR_PlasmaWhipFireConfig fire_line_fire_0[1] = {
#include "data_inc/D_L03_00295800.inc"
};

GENPAR_PlasmaWhipFireConfig fire_line_fire_1[1] = {
#include "data_inc/D_L03_00295858.inc"
};

GENPAR_PlasmaWhipFireConfig fire_line_fire_2[1] = {
#include "data_inc/D_L03_002958B0.inc"
};

GENPAR_PlasmaWhipFireConfig fire_line_fire_3[1] = {
#include "data_inc/D_L03_00295908.inc"
};

/* Settings by level of the whip. */
PlasmaWhipFireAddress fire_line_fires[8] = {
#include "data_inc/D_L03_00295960.inc"
};

GENPAR_FireBaseConfig fire_line_flame_0[1] = {
#include "data_inc/D_L03_00295980.inc"
};

GENPAR_FireBaseConfig fire_line_flame_1[1] = {
#include "data_inc/D_L03_002959B0.inc"
};

GENPAR_FireBaseConfig fire_line_flame_2[1] = {
#include "data_inc/D_L03_002959E0.inc"
};

GENPAR_FireBaseConfig fire_line_flame_3[1] = {
#include "data_inc/D_L03_00295A10.inc"
};

/* Settings by level of the whip. */
FireBaseAddress fire_line_flames[8] = {
#include "data_inc/D_L03_00295A40.inc"
};

/* Ids of the particle systems by level of the whip. */
s32 fire_line_flame_systems[8] = {
#include "data_inc/D_L03_00295A60.inc"
};

char fire_line_class_name[16] = {
#include "data_inc/D_L03_002D18A0.inc"
};

VectorSlot fire_line_half_extent[1] = {
#include "data_inc/D_L03_002D1918.inc"
};

VectorSlot fire_line_center[1] = {
#include "data_inc/D_L03_002D1928.inc"
};

/* The velocity of its flames and smoke. */
VectorSlot fire_line_velocity[1] = {
#include "data_inc/D_L03_002D6F70.inc"
};

/* The fire on a body that it hits. */
MobyFlameConfigSlot fire_line_flame[1] = {
#include "data_inc/D_L03_002D6F80.inc"
};

/* Particle textures by weapon level. */
s32 fire_line_textures[8] = {
#include "data_inc/D_L03_002D6F98.inc"
};

/* Flames in a second by weapon level. */
f32 fire_line_emission_rates[8] = {
#include "data_inc/D_L03_002D6FB8.inc"
};

MobyTypeInfo FireLine_typeInfo[1] = {
#include "data_inc/FireLine_typeInfo.inc"
};
