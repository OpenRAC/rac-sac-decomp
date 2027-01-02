s32 henchbot_carnival_state_data_size[1] = {0}; /* D_L10_0026DAB0 */

char henchbot_carnival_class_name[24] = {
#include "data_inc/D_L10_002AA378.inc"
};

char henchbot_carnival_alarm_hint[24] = {
#include "data_inc/D_L10_002AA3F8.inc"
};

/* Jump table of a switch. */
u32 switch_henchbot_carnival_charge_attack_update[8] = {
#include "data_inc/D_L10_002AA410.inc"
};

/* Jump table of a switch. */
u32 switch_henchbot_carnival_charge_attack_change_substate[6] = {
#include "data_inc/D_L10_002AA430.inc"
};

char henchbot_carnival_pvars_name[24] = {
#include "data_inc/D_L10_002AE540.inc"
};

SpringParamsSlot henchbot_carnival_turn_spring[1] = {
#include "data_inc/D_L10_002AE558.inc"
};

/* Speed by the strength of the hit. */
f32 henchbot_carnival_knockback_speeds[4] = {
#include "data_inc/D_L10_002AE568.inc"
};

/* Upward speed by the strength of the hit. */
f32 henchbot_carnival_knockback_lifts[4] = {
#include "data_inc/D_L10_002AE578.inc"
};

LaunchAnims henchbot_carnival_launch_animations[2] = {
#include "data_inc/D_L10_002AE588.inc"
};

LaunchAnims henchbot_carnival_knockback_animations[2] = {
#include "data_inc/D_L10_002AE590.inc"
};

/* How he sees and hears. */
Alert_Config henchbot_carnival_alert[1] = {
#include "data_inc/D_L10_002AE598.inc"
};

/* Noise of a hit that others can hear. */
AudioEventParams henchbot_carnival_hit_noise[1] = {
#include "data_inc/D_L10_002AE5C8.inc"
};

/* Noise of a charge that others can hear. */
AudioEventParams henchbot_charge_noise[1] = {
#include "data_inc/D_L10_002AE5E0.inc"
};

BasicMeleeConfig henchbot_carnival_bite[1] = {
#include "data_inc/D_L10_002AE5F8.inc"
};

/* Animation in a vine trap. */
TangleVineTrapConfig henchbot_carnival_vine_trap[1] = {0}; /* D_L10_002AE630 */

BasicGetHitConfig henchbot_carnival_small_hit[1] = {
#include "data_inc/D_L10_002AE638.inc"
};

BasicGetHitConfig henchbot_carnival_big_hit[1] = {
#include "data_inc/D_L10_002AE650.inc"
};

HypnotizedConfig henchbot_carnival_hypnotized[1] = {
#include "data_inc/D_L10_002AE668.inc"
};

KnucklesKnockbackConfig henchbot_carnival_knuckles_knockback[1] = {
#include "data_inc/D_L10_002AE680.inc"
};

RewardInfo henchbot_carnival_reward_info[1] = {
#include "data_inc/D_L10_002AE6A8.inc"
};

SpringParamsSlot henchbot_carnival_bite_turn_spring[1] = {
#include "data_inc/D_L10_002B1180.inc"
};

/* Speed by the strength of the hit. */
f32 henchbot_carnival_knuckles_knockback_speeds[4] = {
#include "data_inc/D_L10_002B1190.inc"
};

/* Upward speed by the strength of the hit. */
f32 henchbot_carnival_knuckles_knockback_heights[4] = {
#include "data_inc/D_L10_002B11A0.inc"
};

MobyTypeInfo HenchbotCarnival_typeInfo[1] = {
#include "data_inc/HenchbotCarnival_typeInfo.inc"
};

VirtualEntry _vt$21HenchbotCarnival_Bite[18] = {
#include "data_inc/_vt$21HenchbotCarnival_Bite.inc"
};

VirtualEntry _vt$21HenchbotCarnival_Idle[16] = {
#include "data_inc/_vt$21HenchbotCarnival_Idle.inc"
};

VirtualEntry _vt$21HenchbotCarnival_Turn[16] = {
#include "data_inc/_vt$21HenchbotCarnival_Turn.inc"
};

VirtualEntry _vt$21HenchbotCarnival_Wait[16] = {
#include "data_inc/_vt$21HenchbotCarnival_Wait.inc"
};

VirtualEntry _vt$22HenchbotCarnival_Death[16] = {
#include "data_inc/_vt$22HenchbotCarnival_Death.inc"
};

VirtualEntry _vt$25HenchbotCarnival_JumpDown[16] = {
#include "data_inc/_vt$25HenchbotCarnival_JumpDown.inc"
};

VirtualEntry _vt$27HenchbotCarnival_GoToTarget[16] = {
#include "data_inc/_vt$27HenchbotCarnival_GoToTarget.inc"
};

VirtualEntry _vt$29HenchbotCarnival_ChargeAttack[16] = {
#include "data_inc/_vt$29HenchbotCarnival_ChargeAttack.inc"
};

VirtualEntry _vt$34HenchbotCarnival_KnucklesKnockback[17] = {
#include "data_inc/_vt$34HenchbotCarnival_KnucklesKnockback.inc"
};
