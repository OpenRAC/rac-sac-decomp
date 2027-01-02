/* Room for the data of the largest state, worked out once. */
s32 opera_butterfly_state_data_size[1] = {
#include "data_inc/D_L18_002141D4.inc"
};

s32 opera_butterfly_smoke_system[1] = {
#include "data_inc/D_L18_002141D8.inc"
};

s32 opera_butterfly_sparkle_system[1] = {
#include "data_inc/D_L18_002141DC.inc"
};

MobyTypeAddress opera_butterfly_moby_type[1] = {0}; /* D_L18_002141E0 */

/* Butterflies that were updated in this frame. */
u32 opera_butterfly_count[1] = {0}; /* D_L18_002141E4 */

char opera_butterfly_pvars_name[24] = {
#include "data_inc/D_L18_0024BF18.inc"
};

OperaEnterConfig opera_butterfly_enter[1] = {
#include "data_inc/D_L18_0024C908.inc"
};

MobyTypeInfo OperaButterfly_typeInfo[1] = {
#include "data_inc/OperaButterfly_typeInfo.inc"
};
