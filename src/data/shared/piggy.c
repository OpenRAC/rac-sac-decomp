MobyTypeAddress piggy_meat_moby_type[1] = {0}; /* D_L03_00295EB0 */

char piggy_meat_class_name[16] = {
#include "data_inc/D_L03_002D1EC8.inc"
};

/* The form of each kind of meat. */
u32 piggy_meat_forms[2] = {
#include "data_inc/D_L03_002D7818.inc"
};

/* The health that each kind of meat gives. */
u32 piggy_meat_health[2] = {
#include "data_inc/D_L03_002D7820.inc"
};

/* A slow and a fast one. */
PiggyGait piggy_wander_gaits[2] = {
#include "data_inc/D_L03_002D7828.inc"
};

PiggyGait piggy_chase_gait[1] = {
#include "data_inc/D_L03_002D78A8.inc"
};

/* By size. A target this near sets it off. */
f32 piggy_blast_radii[8] = {
#include "data_inc/D_L03_002D7930.inc"
};

/* How near a body sets it off when it has no target, by size. */
f32 piggy_search_radii[8] = {
#include "data_inc/D_L03_002D7950.inc"
};

AnimDataSlot piggy_slow_wander_animation[1] = {
#include "data_inc/D_L03_002D9610.inc"
};

AnimDataSlot piggy_fast_wander_animation[1] = {
#include "data_inc/D_L03_002D9620.inc"
};

AnimDataSlot piggy_chase_animation[1] = {
#include "data_inc/D_L03_002D9630.inc"
};

MobyTypeInfo PiggyMeat_typeInfo[1] = {
#include "data_inc/PiggyMeat_typeInfo.inc"
};

VirtualEntry _vt$10Piggy_Bite[13] = {
#include "data_inc/_vt$10Piggy_Bite.inc"
};

VirtualEntry _vt$11Piggy_Chase[13] = {
#include "data_inc/_vt$11Piggy_Chase.inc"
};

VirtualEntry _vt$12Piggy_Revert[13] = {
#include "data_inc/_vt$12Piggy_Revert.inc"
};

VirtualEntry _vt$12Piggy_Wander[13] = {
#include "data_inc/_vt$12Piggy_Wander.inc"
};

VirtualEntry _vt$13Piggy_Explode[13] = {
#include "data_inc/_vt$13Piggy_Explode.inc"
};

VirtualEntry _vt$14Piggy_PlayAnim[13] = {
#include "data_inc/_vt$14Piggy_PlayAnim.inc"
};

VirtualEntry _vt$18PiggyNormalContent[9] = {
#include "data_inc/_vt$18PiggyNormalContent.inc"
};
