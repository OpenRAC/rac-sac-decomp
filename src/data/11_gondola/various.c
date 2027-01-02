u8 pulse_ring_ready[4] = {0}; /* D_L11_00285A6C */

Vec2 pulse_ring_texture_scale[1] = {
#include "data_inc/D_L11_002C78D0.inc"
};

ACTOR_Type pulse_ring_actor_type[1] = {
#include "data_inc/D_L11_002C78D8.inc"
};

/* Correction of the height of the hands from which Jack throws. */
f32 g_FudgeOffFloor[1] = {
#include "data_inc/g_FudgeOffFloor.inc"
};

f32 g_jcLinearSpeed[1] = {
#include "data_inc/g_jcLinearSpeed.inc"
};

/* Flash at the launch of a missile. */
FLASH_EmitterConfig g_jm_flashCfg[1] = {
#include "data_inc/g_jm_flashCfg.inc"
};
