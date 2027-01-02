/* The largest data of a state. */
s32 henchbot_a_state_data_size[1] = {0}; /* D_L04_00289DB0 */

u8 henchbot_a_has_died[4] = {0}; /* D_L04_00289DB4 */

char henchbot_a_class_name[16] = {
#include "data_inc/D_L04_002C82D0.inc"
};

char henchbot_a_pvars_name[16] = {
#include "data_inc/D_L04_002CD0E8.inc"
};

BasicIdleConfig henchbot_a_idle[1] = {
#include "data_inc/D_L04_002CD0F8.inc"
};

NavigateParams henchbot_a_run_navigation[1] = {
#include "data_inc/D_L04_002CD108.inc"
};

BasicMeleeConfig henchbot_a_attack[1] = {
#include "data_inc/D_L04_002CD138.inc"
};

HenchbotGoToTargetConfig henchbot_a_go_to_target[1] = {
#include "data_inc/D_L04_002CD170.inc"
};

HenchbotGoToTargetConfig henchbot_a_enter_forward[1] = {
#include "data_inc/D_L04_002CD180.inc"
};

ReallyBasicGetHitConfig henchbot_a_get_hit[1] = {
#include "data_inc/D_L04_002CD190.inc"
};

StateAnimation henchbot_a_death_config[1] = {
#include "data_inc/D_L04_002CD1A0.inc"
};

TEntryVTableSlot henchbot_a_target_callbacks[1] = {
#include "data_inc/D_L04_002CD1A8.inc"
};

CollisionVTable henchbot_a_collision_callbacks[1] = {
#include "data_inc/D_L04_002CD1B8.inc"
};

BasicNavigateToPointConfig henchbot_a_walk[1] = {
#include "data_inc/D_L04_002CFB28.inc"
};

BasicNavigateToPointConfig henchbot_a_run[1] = {
#include "data_inc/D_L04_002CFB38.inc"
};

NavigateParams henchbot_a_walk_navigation[1] = {
#include "data_inc/D_L04_002CFC28.inc"
};

MobyTypeInfo HenchbotA_typeInfo[1] = {
#include "data_inc/HenchbotA_typeInfo.inc"
};
