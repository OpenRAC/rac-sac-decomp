/* Number of live goo splashes. */
s32 goo_splash_count[1] = {0}; /* D_L03_00296D84 */

s32 goo_splash_dust_system[1] = {
#include "data_inc/D_L03_00296D88.inc"
};

s32 goo_splash_highlight_system[1] = {
#include "data_inc/D_L03_00296D8C.inc"
};

s32 goo_splash_decal_system[1] = {
#include "data_inc/D_L03_00296D90.inc"
};

u32 D_L03_00296D94[1] = {0}; /* D_L03_00296D94 */

DUST_Config goo_splash_dust[1] = {
#include "data_inc/D_L03_00296D98.inc"
};

DUST_Config goo_splash_highlight_dust[1] = {
#include "data_inc/D_L03_00296DD0.inc"
};

DECAL_ThreeKeyRamp goo_splash_puddle_ramp_keys_0[1] = {
#include "data_inc/D_L03_00296E08.inc"
};

DECAL_ThreeKeyRamp goo_splash_puddle_ramp_keys_1[1] = {
#include "data_inc/D_L03_00296E78.inc"
};

DECAL_ThreeKeyRamp goo_splash_puddle_ramp_keys_2[1] = {
#include "data_inc/D_L03_00296EE8.inc"
};

DECAL_ThreeKeyRamp goo_splash_puddle_ramp_keys_3[1] = {
#include "data_inc/D_L03_00296F58.inc"
};

DECAL_ThreeKeyRamp goo_splash_puddle_ramp_keys_4[1] = {
#include "data_inc/D_L03_00296FC8.inc"
};

DECAL_ThreeKeyRamp goo_splash_puddle_ramp_keys_5[1] = {
#include "data_inc/D_L03_00297038.inc"
};

/* Puddle decals by color, three sizes each. */
DECAL_CSRampConfig goo_splash_puddle_ramps[18] = {
#include "data_inc/D_L03_002970A8.inc"
};

DECAL_CircleVolume goo_splash_puddle_volume[1] = {
#include "data_inc/D_L03_002972E8.inc"
};

VirtualEntry _vt$9GooSplash[6] = {
#include "data_inc/_vt$9GooSplash.inc"
};
