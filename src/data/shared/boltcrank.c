/* Jump table of a switch. */
u32 switch_boltcrank_update_substates[8] = {
#include "data_inc/D_L03_002D3780.inc"
};

/* Half the box searched for a crank. */
VectorSlot boltcrank_search_extent[1] = {
#include "data_inc/D_L03_002D8B28.inc"
};

f32 g_boltcrank_almost_turned_time[1] = {
#include "data_inc/g_boltcrank_almost_turned_time.inc"
};

s32 g_boltcrank_avgSpd_idx[1] = {0}; /* g_boltcrank_avgSpd_idx */

s32 g_boltcrank_circle_hold_time[1] = {
#include "data_inc/g_boltcrank_circle_hold_time.inc"
};

f32 g_boltcrank_fully_turned_time[1] = {
#include "data_inc/g_boltcrank_fully_turned_time.inc"
};

f32 g_boltcrank_ratchet_dist[1] = {
#include "data_inc/g_boltcrank_ratchet_dist.inc"
};

/* In degrees. */
f32 g_boltcrank_turn_rate[1] = {
#include "data_inc/g_boltcrank_turn_rate.inc"
};
