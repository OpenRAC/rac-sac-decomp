/* Shape that the leaves of a burst trap fill. */
TangleGrowthConfig tangle_vine_trap_growth[1] = {
#include "data_inc/D_L01_0026CAB0.inc"
};

char tangle_vine_trap_class_name[16] = {
#include "data_inc/D_L01_002A9B08.inc"
};

char tangle_vine_not_so_fast_hint[16] = {
#include "data_inc/D_L01_002A9B80.inc"
};

char tangle_vine_flavor_hint[24] = {
#include "data_inc/D_L01_002A9B90.inc"
};

u32 D_L01_002A9BA8[2] = {0}; /* D_L01_002A9BA8 */

/* Jump table of a switch. */
u32 switch_tangle_vine_trap_update[8] = {
#include "data_inc/D_L01_002A9BB0.inc"
};

/* How long a victim is held, by gadget level. */
f32 tangle_vine_trap_hold_times[8] = {
#include "data_inc/D_L01_002ADE28.inc"
};

u32 tangle_vine_trap_sounds[2] = {
#include "data_inc/D_L01_002ADE48.inc"
};

AudioEventParams tangle_vine_trap_grab_noise[1] = {
#include "data_inc/D_L01_002ADE50.inc"
};

MobyTypeInfo TangleVineTrap_typeInfo[1] = {
#include "data_inc/TangleVineTrap_typeInfo.inc"
};

VirtualEntry _vt$14TangleVineTrap[17] = {
#include "data_inc/_vt$14TangleVineTrap.inc"
};
