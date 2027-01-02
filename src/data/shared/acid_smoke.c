/* Number of effects that are alive. */
u32 acid_smoke_count[1] = {0}; /* D_L07_0025C544 */

s32 acid_smoke_fire_system[1] = {
#include "data_inc/D_L07_0025C548.inc"
};

s32 acid_smoke_smoke_system[1] = {
#include "data_inc/D_L07_0025C54C.inc"
};

s32 acid_smoke_highlight_system[1] = {
#include "data_inc/D_L07_0025C550.inc"
};

DUST_Config acid_smoke_fire_config[1] = {
#include "data_inc/D_L07_0029ADD0.inc"
};

DUST_Config acid_smoke_smoke_config[1] = {
#include "data_inc/D_L07_0029AE08.inc"
};

DUST_Config acid_smoke_highlight_config[1] = {
#include "data_inc/D_L07_0029AE40.inc"
};

VirtualEntry _vt$9AcidSmoke[6] = {
#include "data_inc/_vt$9AcidSmoke.inc"
};
