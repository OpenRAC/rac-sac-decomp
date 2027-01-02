/* Bytes that the states of a henchbot keep between two frames. */
s32 henchbot_highstakes_state_data_size[1] = {0}; /* D_L15_00259724 */

BasicIdleConfig henchbot_highstakes_idle[1] = {
#include "data_inc/D_L15_00259770.inc"
};

char henchbot_high_stakes_class_name[24] = {
#include "data_inc/D_L15_00294E18.inc"
};

/* Jump table of a switch. */
u32 switch_henchbot_high_stakes_run_card_update[6] = {
#include "data_inc/D_L15_00294EC0.inc"
};

char henchbot_high_stakes_pvars_name[24] = {
#include "data_inc/D_L15_00298268.inc"
};

/* Forward speed by the strength of the hit. */
f32 henchbot_highstakes_knockback_speeds[4] = {
#include "data_inc/D_L15_002982C0.inc"
};

/* Upward speed by the strength of the hit. */
f32 henchbot_highstakes_knockback_lifts[4] = {
#include "data_inc/D_L15_002982D0.inc"
};

LaunchAnims henchbot_highstakes_knockback_animations[2] = {
#include "data_inc/D_L15_002982E0.inc"
};

LaunchAnims henchbot_highstakes_launch_animations[2] = {
#include "data_inc/D_L15_002982E8.inc"
};

HenchbotGoToTargetConfig henchbot_highstakes_go_to_target[1] = {
#include "data_inc/D_L15_00298300.inc"
};

MobyShockedConfig henchbot_highstakes_shocked[1] = {
#include "data_inc/D_L15_00298328.inc"
};

/* What the enemies hear of the blast. */
AudioEventParams henchbot_highstakes_blast_noise[1] = {
#include "data_inc/D_L15_00298348.inc"
};

AudioEventParams henchbot_highstakes_hit_noise[1] = {
#include "data_inc/D_L15_00298360.inc"
};

MobyTypeInfoSlot HenchbotHighStakes_typeInfo[1] = {
#include "data_inc/HenchbotHighStakes_typeInfo.inc"
};

VirtualEntry _vt$23HenchbotHighStakes_Bite[18] = {
#include "data_inc/_vt$23HenchbotHighStakes_Bite.inc"
};

VirtualEntry _vt$23HenchbotHighStakes_Turn[16] = {
#include "data_inc/_vt$23HenchbotHighStakes_Turn.inc"
};

VirtualEntry _vt$24HenchbotHighStakes_Death[16] = {
#include "data_inc/_vt$24HenchbotHighStakes_Death.inc"
};

VirtualEntry _vt$25HenchbotHighStakes_Plaque[17] = {
#include "data_inc/_vt$25HenchbotHighStakes_Plaque.inc"
};

VirtualEntry _vt$26HenchbotHighStakes_RunCard[17] = {
#include "data_inc/_vt$26HenchbotHighStakes_RunCard.inc"
};

VirtualEntry _vt$28HenchbotHighStakes_BiteClank[16] = {
#include "data_inc/_vt$28HenchbotHighStakes_BiteClank.inc"
};

VirtualEntry _vt$29HenchbotHighStakes_GoToTarget[16] = {
#include "data_inc/_vt$29HenchbotHighStakes_GoToTarget.inc"
};
