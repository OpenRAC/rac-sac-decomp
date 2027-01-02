/* Largest memory that a state of the state machine needs. */
s32 expat_gondola_state_memory_size[1] = {0}; /* D_L11_00284288 */

char expat_gondola_class_name[16] = {
#include "data_inc/D_L11_002C0970.inc"
};

/* Jump table of a switch. */
u32 switch_expat_gondola_gondola_jump_update[8] = {
#include "data_inc/D_L11_002C09F0.inc"
};

/* Jump table of a switch. */
u32 switch_expat_gondola_gondola_jump_change_substate[6] = {
#include "data_inc/D_L11_002C0A10.inc"
};

SpringParamsSlot expat_gondola_jump_turn_spring[1] = {
#include "data_inc/D_L11_002C5108.inc"
};

/* Animation in a vine trap. */
TangleVineTrapConfig expat_gondola_vine_trap[1] = {0}; /* D_L11_002C5118 */

BasicGetHitConfig expat_gondola_big_hit[1] = {
#include "data_inc/D_L11_002C5120.inc"
};

KnucklesKnockbackConfig expat_gondola_knuckles_knockback[1] = {
#include "data_inc/D_L11_002C5138.inc"
};

RewardInfo expat_gondola_reward_info[1] = {
#include "data_inc/D_L11_002C5160.inc"
};

/* Speed by the strength of the hit. */
f32 expat_gondola_knuckles_knockback_speeds[4] = {
#include "data_inc/D_L11_002C83F0.inc"
};

MobyTypeInfoSlot ExpatGondola_typeInfo[1] = {
#include "data_inc/ExpatGondola_typeInfo.inc"
};

VirtualEntry _vt$17ExpatGondola_Fire[16] = {
#include "data_inc/_vt$17ExpatGondola_Fire.inc"
};

VirtualEntry _vt$17ExpatGondola_Idle[16] = {
#include "data_inc/_vt$17ExpatGondola_Idle.inc"
};

VirtualEntry _vt$18ExpatGondola_Chase[16] = {
#include "data_inc/_vt$18ExpatGondola_Chase.inc"
};

VirtualEntry _vt$18ExpatGondola_Death[16] = {
#include "data_inc/_vt$18ExpatGondola_Death.inc"
};

VirtualEntry _vt$18ExpatGondola_Melee[17] = {
#include "data_inc/_vt$18ExpatGondola_Melee.inc"
};

VirtualEntry _vt$21ExpatGondola_BackAway[16] = {
#include "data_inc/_vt$21ExpatGondola_BackAway.inc"
};

VirtualEntry _vt$22ExpatGondola_OnCarrier[16] = {
#include "data_inc/_vt$22ExpatGondola_OnCarrier.inc"
};

VirtualEntry _vt$23ExpatGondola_ChargeShot[16] = {
#include "data_inc/_vt$23ExpatGondola_ChargeShot.inc"
};

VirtualEntry _vt$23ExpatGondola_Reposition[16] = {
#include "data_inc/_vt$23ExpatGondola_Reposition.inc"
};

VirtualEntry _vt$24ExpatGondola_GondolaJump[16] = {
#include "data_inc/_vt$24ExpatGondola_GondolaJump.inc"
};

VirtualEntry _vt$25ExpatGondola_TurnToTarget[16] = {
#include "data_inc/_vt$25ExpatGondola_TurnToTarget.inc"
};

VirtualEntry _vt$26ExpatGondola_WaitOnGondola[16] = {
#include "data_inc/_vt$26ExpatGondola_WaitOnGondola.inc"
};

VirtualEntry _vt$29ExpatGondola_KnuckesKnockback[17] = {
#include "data_inc/_vt$29ExpatGondola_KnuckesKnockback.inc"
};
