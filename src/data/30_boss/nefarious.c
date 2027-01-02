/* Memory of the state machine of Nefarious. */
s32 nefarious_states_size[1] = {0}; /* D_L30_0025DE80 */

MobyTypeAddress nefarious_bomb_moby_type[1] = {0}; /* D_L30_0025DE8C */

/* Time for which the health bar stays. */
f32 nefarious_health_bar_time[2] = {
#include "data_inc/D_L30_002961B0.inc"
};

char nefarious_pvars_name[16] = {
#include "data_inc/D_L30_002984E0.inc"
};

char nefarious_bomb_pvars_name[24] = {
#include "data_inc/D_L30_00298530.inc"
};

/* Name hashes of the sounds. */
u32 nefarious_sounds[4] = {
#include "data_inc/D_L30_002995B0.inc"
};

NavigateParams nefarious_navigation[1] = {
#include "data_inc/D_L30_002995C0.inc"
};

MobyTypeInfo NefariousBomb_typeInfo[1] = {
#include "data_inc/NefariousBomb_typeInfo.inc"
};

MobyTypeInfo Nefarious_typeInfo[1] = {
#include "data_inc/Nefarious_typeInfo.inc"
};

VirtualEntry _vt$13NefariousWait[16] = {
#include "data_inc/_vt$13NefariousWait.inc"
};

VirtualEntry _vt$17NefariousSuitWait[16] = {
#include "data_inc/_vt$17NefariousSuitWait.inc"
};
