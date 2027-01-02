s32 explosive_bee_wing_texture[1] = {0}; /* D_L03_002955E8 */

RIBBON_LinearSettings explosive_bee_trail[1] = {
#include "data_inc/D_L03_002955F8.inc"
};

RIBBON_LinearSettings explosive_bee_poison_trail[1] = {
#include "data_inc/D_L03_00295620.inc"
};

/* For a bee that fetches a pickup or a bolt. */
RIBBON_LinearSettings explosive_bee_fetch_trail[1] = {
#include "data_inc/D_L03_00295648.inc"
};

RIBBON_LinearSettings explosive_bee_second_kind_trail[1] = {
#include "data_inc/D_L03_00295670.inc"
};

RIBBON_LinearSettings explosive_bee_attack_trail[1] = {
#include "data_inc/D_L03_00295698.inc"
};

RIBBON_LinearSettings explosive_bee_poison_attack_trail[1] = {
#include "data_inc/D_L03_002956C0.inc"
};

/* For a bee that flies to its victim, and for one kind in an attack. */
RIBBON_LinearSettings explosive_bee_sting_trail[1] = {
#include "data_inc/D_L03_002956E8.inc"
};

RIBBON_LinearSettings explosive_bee_fourth_kind_trail[1] = {
#include "data_inc/D_L03_00295710.inc"
};

RIBBON_LinearSettings explosive_bee_rocket_second_trail[1] = {
#include "data_inc/D_L03_00295738.inc"
};

RIBBON_LinearSettings explosive_bee_rocket_first_trail[1] = {
#include "data_inc/D_L03_00295760.inc"
};

char explosive_bee_class_name[16] = {
#include "data_inc/D_L03_002D1740.inc"
};

u32 D_L03_002D17B8[2] = {0}; /* D_L03_002D17B8 */

/* Jump table of a switch. */
u32 switch_explosive_bee_spawn[6] = {
#include "data_inc/D_L03_002D17C0.inc"
};

char explosive_bee_update_profile_name[40] = {
#include "data_inc/D_L03_002D17D8.inc"
};

/* Jump table of a switch. */
u32 switch_explosive_bee_update[16] = {
#include "data_inc/D_L03_002D1800.inc"
};

char explosive_bee_fly_profile_name[32] = {
#include "data_inc/D_L03_002D1840.inc"
};

/* Jump table of a switch. */
u32 switch_explosive_bee_auto_update_stinger_color[8] = {
#include "data_inc/D_L03_002D1860.inc"
};

char explosive_bee_tail_profile_name[32] = {
#include "data_inc/D_L03_002D1880.inc"
};

/* How near a point counts as reached, by level. */
f32 explosive_bee_reaches[8] = {
#include "data_inc/D_L03_002D6F00.inc"
};

/* Full size by level. */
f32 explosive_bee_scales[8] = {
#include "data_inc/D_L03_002D6F20.inc"
};

/* How it turns when it hardly moves. */
SpringParamsSlot explosive_bee_hover_turn_spring[1] = {
#include "data_inc/D_L03_002D6F40.inc"
};

/* How it turns in flight. */
SpringParamsSlot explosive_bee_flight_turn_spring[1] = {
#include "data_inc/D_L03_002D6F50.inc"
};

/* How the bee of the last kind turns. */
SpringParamsSlot explosive_bee_special_turn_spring[1] = {
#include "data_inc/D_L03_002D6F60.inc"
};

MobyTypeInfo ExplosiveBee_typeInfo[1] = {
#include "data_inc/ExplosiveBee_typeInfo.inc"
};

s32 g_explosiveBee_RibbonSys[1] = {
#include "data_inc/g_explosiveBee_RibbonSys.inc"
};

s32 g_explosiveBee_RocketRibbonSys[2] = {
#include "data_inc/g_explosiveBee_RocketRibbonSys.inc"
};
