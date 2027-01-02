/* Address of the first blossom that can tangle a gear. */
MobyAddress foundry_gear_blossoms[1] = {0}; /* D_L19_00278730 */

/* Address after the last blossom that can tangle a gear. */
MobyAddress foundry_gear_blossoms_end[1] = {0}; /* D_L19_00278734 */

char lvl07_gear_class_name[16] = {
#include "data_inc/D_L19_002B6C60.inc"
};

char lvl07_gear_pvars_name[16] = {
#include "data_inc/D_L19_002BB668.inc"
};

u32 lvl07_gear_sounds[4] = {
#include "data_inc/D_L19_002BB678.inc"
};

MobyTypeInfo Lvl07Gear_typeInfo[1] = {
#include "data_inc/Lvl07Gear_typeInfo.inc"
};

/* Growth of the vines on a gear, indexed by the form of the gear. */
TangleGrowthConfig g_pLvl07Gear_tangleEffectConf[2] = {
#include "data_inc/g_pLvl07Gear_tangleEffectConf.inc"
};
