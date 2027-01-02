MobyTypeInfo ClankHoverCar_typeInfo[1] = {
#include "data_inc/ClankHoverCar_typeInfo.inc"
};

s32 clank_hover_car_jet_system[1] = {
#include "data_inc/D_L26_00203600.inc"
};

s32 clank_hover_car_dust_system[1] = {
#include "data_inc/D_L26_00203604.inc"
};

s32 clank_hover_car_streck_system[2] = {
#include "data_inc/D_L26_00203608.inc"
};

ClankVehicleHoverConfig clank_hover_car_config[1] = {
#include "data_inc/D_L26_00203610.inc"
};

GENPAR_HoverCarJetConfig clank_hover_car_jet_config[1] = {
#include "data_inc/D_L26_002036A8.inc"
};

GENPAR_HoverCarDustConfig clank_hover_car_dust_config[1] = {
#include "data_inc/D_L26_002036E8.inc"
};

/* Used with the higher rate. */
GENPAR_HoverCarDustConfig clank_hover_car_heavy_dust_config[1] = {
#include "data_inc/D_L26_00203730.inc"
};

GCSPAR_StreckEmitterConfig clank_hover_car_streck_config[1] = {
#include "data_inc/D_L26_00203778.inc"
};

s32 clank_hover_car_spark_system[1] = {
#include "data_inc/D_L26_002037A4.inc"
};

/* Kept while the car spins out. */
f32 clank_hover_car_last_steering[1] = {0}; /* D_L26_002037A8 */

/* Kept while the car spins out. */
f32 clank_hover_car_last_throttle[1] = {0}; /* D_L26_002037AC */

char clank_hover_car_class_name[16] = {
#include "data_inc/D_L26_00235068.inc"
};

/* Jump table of a switch. */
u32 switch_clank_hover_car_update_two_wheels[16] = {
#include "data_inc/D_L26_002350E0.inc"
};

VectorSlot clank_hover_car_jet_offset[1] = {
#include "data_inc/D_L26_00236CD8.inc"
};

VectorSlot clank_hover_car_glow_offset[1] = {
#include "data_inc/D_L26_00236CE8.inc"
};

VectorSlot clank_hover_car_streck_box_center[1] = {
#include "data_inc/D_L26_00236CF8.inc"
};

VectorSlot clank_hover_car_streck_box_half_size[1] = {
#include "data_inc/D_L26_00236D08.inc"
};

VectorSlot clank_hover_car_streck_drag[1] = {
#include "data_inc/D_L26_00236D18.inc"
};

Vec3 clank_hover_car_dust_offsets[2] = {
#include "data_inc/D_L26_00236D28.inc"
};

SPARK_Config clank_hover_car_damage_sparks[1] = {
#include "data_inc/D_L26_00236D40.inc"
};
