/* Bytes that the states of the controller keep between two frames. */
s32 casino_controller_state_data_size[1] = {0}; /* D_L13_0025F1D4 */

/* Jump table of a switch. */
u32 switch_gem_guard_patrol_update[8] = {
#include "data_inc/D_L13_0029A520.inc"
};

/* Jump table of a switch. */
u32 switch_gem_guard_patrol_hit_point[12] = {
#include "data_inc/D_L13_0029A540.inc"
};

VirtualEntry _vt$15GemGuard_GetHit[16] = {
#include "data_inc/_vt$15GemGuard_GetHit.inc"
};

VirtualEntry _vt$15GemGuard_Patrol[18] = {
#include "data_inc/_vt$15GemGuard_Patrol.inc"
};

VirtualEntry _vt$17GemGuard_PointGun[16] = {
#include "data_inc/_vt$17GemGuard_PointGun.inc"
};

VirtualEntry _vt$17GemGuard_Surprise[16] = {
#include "data_inc/_vt$17GemGuard_Surprise.inc"
};
