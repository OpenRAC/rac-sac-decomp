char kingpin_idle_hint[24] = {
#include "data_inc/D_L10_002AAC80.inc"
};

char kingpin_walk_hint[16] = {
#include "data_inc/D_L10_002AAC98.inc"
};

char kingpin_disguise_hint[24] = {
#include "data_inc/D_L10_002AACA8.inc"
};

char kingpin_hear_noise_line[16] = {
#include "data_inc/D_L10_002AACC0.inc"
};

char kingpin_search_line[16] = {
#include "data_inc/D_L10_002AACD0.inc"
};

char kingpin_capture_line[16] = {
#include "data_inc/D_L10_002AACE0.inc"
};

/* Jump table of a switch. */
u32 switch_kingpin_state_captured_clank_update[6] = {
#include "data_inc/D_L10_002AACF0.inc"
};

SpringParamsSlot kingpin_turn_spring[1] = {
#include "data_inc/D_L10_002AEA88.inc"
};

/* Places around him that his guards search. */
Vec3 kingpin_guard_search_offsets[4] = {
#include "data_inc/D_L10_002AEA98.inc"
};

/* Places of his guards while he waits. */
Vec3 kingpin_idle_guard_offsets[4] = {
#include "data_inc/D_L10_002AEAC8.inc"
};

/* Places of the gang around the captured player. */
Vec3 kingpin_capture_gang_offsets[4] = {
#include "data_inc/D_L10_002AEAF8.inc"
};

VirtualEntry _vt$17KingpinState_Idle[16] = {
#include "data_inc/_vt$17KingpinState_Idle.inc"
};

VirtualEntry _vt$21KingpinState_WalkPath[17] = {
#include "data_inc/_vt$21KingpinState_WalkPath.inc"
};

VirtualEntry _vt$22KingpinState_HearNoise[16] = {
#include "data_inc/_vt$22KingpinState_HearNoise.inc"
};

VirtualEntry _vt$23KingpinState_FollowJack[16] = {
#include "data_inc/_vt$23KingpinState_FollowJack.inc"
};

VirtualEntry _vt$23KingpinState_Suspicious[16] = {
#include "data_inc/_vt$23KingpinState_Suspicious.inc"
};

VirtualEntry _vt$26KingpinState_CapturedClank[16] = {
#include "data_inc/_vt$26KingpinState_CapturedClank.inc"
};
