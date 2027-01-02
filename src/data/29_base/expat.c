/* Memory of the state machine of an expat. */
s32 expat_states_size[1] = {0}; /* D_L29_0027E140 */

char expat_class_name[8] = {
#include "data_inc/D_L29_002BB888.inc"
};

/* Jump table of a switch. */
u32 switch_expat_state_engaging_update[8] = {
#include "data_inc/D_L29_002BB900.inc"
};

/* Jump table of a switch. */
u32 switch_expat_state_engaging_change_substate[6] = {
#include "data_inc/D_L29_002BB920.inc"
};

char expat_pvars_name[16] = {
#include "data_inc/D_L29_002C0170.inc"
};

VectorSlot expat_muzzle_offset[1] = {
#include "data_inc/D_L29_002C0180.inc"
};

RewardInfo expat_reward_info[1] = {
#include "data_inc/D_L29_002C0190.inc"
};

AlertIdleConfig expat_idle[1] = {
#include "data_inc/D_L29_002C01A0.inc"
};

u32 expat_tangle_settings[2] = {0}; /* D_L29_002C01A8 */

ReallyBasicGetHitConfig expat_get_hit[1] = {
#include "data_inc/D_L29_002C01B0.inc"
};

ReallyBasicDeathConfig expat_death[1] = {
#include "data_inc/D_L29_002C01C0.inc"
};

/* Sight of an expat that stands on a balcony. */
Alert_Config expat_balcony_alert[1] = {
#include "data_inc/D_L29_002C01C8.inc"
};

HypnotizedConfig expat_hypnotized[1] = {
#include "data_inc/D_L29_002C01F8.inc"
};

KnucklesKnockbackConfig expat_knuckles_knockback[1] = {
#include "data_inc/D_L29_002C0210.inc"
};

/* Speed by the strength of the hit. */
f32 expat_knuckles_knockback_speeds[4] = {
#include "data_inc/D_L29_002C33B0.inc"
};

/* Upward speed by the strength of the hit. */
f32 expat_knuckles_knockback_heights[4] = {
#include "data_inc/D_L29_002C33C0.inc"
};

MobyTypeInfoSlot Expat_typeInfo[1] = {
#include "data_inc/Expat_typeInfo.inc"
};

VirtualEntry _vt$10Expat_Idle[16] = {
#include "data_inc/_vt$10Expat_Idle.inc"
};

VirtualEntry _vt$11Expat_Death[20] = {
#include "data_inc/_vt$11Expat_Death.inc"
};

VirtualEntry _vt$11Expat_Snipe[16] = {
#include "data_inc/_vt$11Expat_Snipe.inc"
};

VirtualEntry _vt$12ExpatContent[7] = {
#include "data_inc/_vt$12ExpatContent.inc"
};

VirtualEntry _vt$18Expat_TurnToTarget[16] = {
#include "data_inc/_vt$18Expat_TurnToTarget.inc"
};

VirtualEntry _vt$19ExpatState_BackAway[16] = {
#include "data_inc/_vt$19ExpatState_BackAway.inc"
};

VirtualEntry _vt$19ExpatState_Engaging[16] = {
#include "data_inc/_vt$19ExpatState_Engaging.inc"
};

VirtualEntry _vt$28ExpatState_KnucklesKnockback[17] = {
#include "data_inc/_vt$28ExpatState_KnucklesKnockback.inc"
};
