NavigateParams henchbot_shared_hop_navigation[1] = {
#include "data_inc/D_L04_0028B580.inc"
};

NavigateParams henchbot_shared_charge_run_navigation[1] = {
#include "data_inc/D_L04_0028B5B0.inc"
};

/* Signatures of the sounds of the henchbots. */
u32 henchbot_sounds[2] = {
#include "data_inc/D_L04_002CF698.inc"
};

BasicMeleeConfig henchbot_bite_attack[1] = {
#include "data_inc/D_L04_002CF6A0.inc"
};

HenchbotTurnConfig henchbot_turn[1] = {
#include "data_inc/D_L04_002CF6D8.inc"
};

BasicGetHitConfig henchbot_get_hit[1] = {
#include "data_inc/D_L04_002CF6E8.inc"
};

BasicGetHitConfig henchbot_get_hit_big[1] = {
#include "data_inc/D_L04_002CF700.inc"
};

BasicGetHitConfig henchbot_death[1] = {
#include "data_inc/D_L04_002CF718.inc"
};

NavigateParams henchbot_walk_navigation[1] = {
#include "data_inc/D_L04_002CF730.inc"
};

HenchbotGoToTargetConfig henchbot_go_to[1] = {
#include "data_inc/D_L04_002CF760.inc"
};

/* Noise that the explosion of a henchbot makes for the enemies. */
AudioEventParams henchbot_explode_noise[1] = {
#include "data_inc/D_L04_002CF770.inc"
};

/* Spring with which a henchbot turns to its target. */
SpringParamsSlot henchbot_turn_spring[1] = {
#include "data_inc/D_L04_002CFC18.inc"
};

CuffLinkBombConfig G_HenchbotShared_CuffLinkBombConfig[1] = {
#include "data_inc/G_HenchbotShared_CuffLinkBombConfig.inc"
};
