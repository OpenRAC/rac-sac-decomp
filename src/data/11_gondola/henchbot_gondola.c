/* Largest memory that a state of the state machine needs. */
s32 henchbot_gondola_state_memory_size[1] = {0}; /* D_L11_00284948 */

char henchbot_gondola_class_name[16] = {
#include "data_inc/D_L11_002C1178.inc"
};

/* Jump table of a switch. */
u32 switch_henchbot_gondola_charge_attack_update[8] = {
#include "data_inc/D_L11_002C11F0.inc"
};

/* Jump table of a switch. */
u32 switch_henchbot_gondola_charge_attack_change_substate[6] = {
#include "data_inc/D_L11_002C1210.inc"
};

LaunchAnims henchbot_gondola_launch_animations[2] = {
#include "data_inc/D_L11_002C5680.inc"
};

LaunchAnims henchbot_gondola_knockback_animations[2] = {
#include "data_inc/D_L11_002C5688.inc"
};

/* Speed by the strength of the hit. */
f32 henchbot_gondola_knockback_speeds[4] = {
#include "data_inc/D_L11_002C5690.inc"
};

/* Upward speed by the strength of the hit. */
f32 henchbot_gondola_knockback_lifts[4] = {
#include "data_inc/D_L11_002C56A0.inc"
};

/* Speed by the kind of henchbot. */
f32 henchbot_gondola_launch_speeds[2] = {
#include "data_inc/D_L11_002C56B0.inc"
};

/* Upward speed by the kind of henchbot. */
f32 henchbot_gondola_launch_lifts[2] = {
#include "data_inc/D_L11_002C56B8.inc"
};

SpringParamsSlot henchbot_gondola_turn_spring[1] = {
#include "data_inc/D_L11_002C56C0.inc"
};

BasicMeleeConfig henchbot_gondola_bite[1] = {
#include "data_inc/D_L11_002C56D0.inc"
};

/* Animation in a vine trap. */
TangleVineTrapConfig henchbot_gondola_vine_trap[1] = {0}; /* D_L11_002C5708 */

BasicGetHitConfig henchbot_gondola_small_hit[1] = {
#include "data_inc/D_L11_002C5710.inc"
};

BasicGetHitConfig henchbot_gondola_big_hit[1] = {
#include "data_inc/D_L11_002C5728.inc"
};

KnucklesKnockbackConfig henchbot_gondola_knuckles_knockback[1] = {
#include "data_inc/D_L11_002C5740.inc"
};

RewardInfo henchbot_gondola_reward_info[1] = {
#include "data_inc/D_L11_002C5768.inc"
};

f32 henchbot_gondola_knuckles_knockback_speeds[4] = {
#include "data_inc/D_L11_002C8480.inc"
};

f32 henchbot_gondola_knuckles_knockback_heights[4] = {
#include "data_inc/D_L11_002C8490.inc"
};

SpringParamsSlot henchbot_gondola_bite_turn_spring[1] = {
#include "data_inc/D_L11_002C84A0.inc"
};

MobyTypeInfo HenchbotGondola_typeInfo[1] = {
#include "data_inc/HenchbotGondola_typeInfo.inc"
};

VirtualEntry _vt$20HenchbotGondola_Bite[18] = {
#include "data_inc/_vt$20HenchbotGondola_Bite.inc"
};

VirtualEntry _vt$20HenchbotGondola_Idle[16] = {
#include "data_inc/_vt$20HenchbotGondola_Idle.inc"
};

VirtualEntry _vt$20HenchbotGondola_Turn[16] = {
#include "data_inc/_vt$20HenchbotGondola_Turn.inc"
};

VirtualEntry _vt$21HenchbotGondola_Death[16] = {
#include "data_inc/_vt$21HenchbotGondola_Death.inc"
};

VirtualEntry _vt$23HenchbotGondola_Explode[16] = {
#include "data_inc/_vt$23HenchbotGondola_Explode.inc"
};

VirtualEntry _vt$25HenchbotGondola_OnCarrier[16] = {
#include "data_inc/_vt$25HenchbotGondola_OnCarrier.inc"
};

VirtualEntry _vt$26HenchbotGondola_GoToTarget[17] = {
#include "data_inc/_vt$26HenchbotGondola_GoToTarget.inc"
};

VirtualEntry _vt$27HenchbotGondola_GondolaJump[16] = {
#include "data_inc/_vt$27HenchbotGondola_GondolaJump.inc"
};

VirtualEntry _vt$28HenchbotGondola_ChargeAttack[16] = {
#include "data_inc/_vt$28HenchbotGondola_ChargeAttack.inc"
};

VirtualEntry _vt$29HenchbotGondola_WaitOnGondola[16] = {
#include "data_inc/_vt$29HenchbotGondola_WaitOnGondola.inc"
};

VirtualEntry _vt$33HenchbotGondola_KnucklesKnockback[17] = {
#include "data_inc/_vt$33HenchbotGondola_KnucklesKnockback.inc"
};
