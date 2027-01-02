MobyTypeInfo CactusPirate_typeInfo[1] = {
#include "data_inc/CactusPirate_typeInfo.inc"
};

MobyTypeAddress cactus_pirate_moby_type[1] = {0}; /* D_L27_0020B4AC */

s32 cactus_pirate_content_size[1] = {
#include "data_inc/D_L27_0020B4B0.inc"
};

s32 cactus_pirate_dust_system[1] = {
#include "data_inc/D_L27_0020B4B4.inc"
};

s32 cactus_pirate_footprint_system[1] = {
#include "data_inc/D_L27_0020B4B8.inc"
};

s32 cactus_pirate_splash_system[1] = {
#include "data_inc/D_L27_0020B4BC.inc"
};

GENPAR_UVColorRotVelGravConfigSlot cactus_pirate_enter_dust[1] = {
#include "data_inc/D_L27_0020B4C0.inc"
};

GENPAR_UVColorRotVelGravConfigSlot cactus_pirate_charge_dust[1] = {
#include "data_inc/D_L27_0020B518.inc"
};

GENPAR_UVColorRotVelGravConfigSlot cactus_pirate_step_dust[1] = {
#include "data_inc/D_L27_0020B570.inc"
};

DECAL_ThreeKeyRamp cactus_pirate_footprint_keys[1] = {
#include "data_inc/D_L27_0020B5C8.inc"
};

DECAL_CSRampConfig cactus_pirate_footprint_config[1] = {
#include "data_inc/D_L27_0020B638.inc"
};

DECAL_CircleVolume cactus_pirate_footprint_circle[1] = {
#include "data_inc/D_L27_0020B658.inc"
};

f32 cactus_pirate_shoot_time_limit[1] = {
#include "data_inc/D_L27_0020B668.inc"
};

char cactus_pirate_class_name[16] = {
#include "data_inc/D_L27_00240C10.inc"
};

/* Velocity of the puff under a foot. */
VectorSlot cactus_pirate_footstep_velocity[1] = {
#include "data_inc/D_L27_00240C88.inc"
};

char cactus_pirate_pvars_name[24] = {
#include "data_inc/D_L27_00242510.inc"
};

/* Time to the next charge. */
FloatRange cactus_pirate_charge_delay[1] = {
#include "data_inc/D_L27_00242590.inc"
};

VectorSlot cactus_pirate_muzzle_offset[1] = {
#include "data_inc/D_L27_00242598.inc"
};

/* Time from one shot to the next, by kind of pirate. */
f32 cactus_pirate_shot_times[4] = {
#include "data_inc/D_L27_002425A8.inc"
};

NavigateParams cactus_pirate_navigation[1] = {
#include "data_inc/D_L27_002425B8.inc"
};

/* Spring that turns the pirate to its target. */
SpringParamsSlot cactus_pirate_aim_spring[1] = {
#include "data_inc/D_L27_002425E8.inc"
};

/* Navigation of the last kind of pirate. */
NavigateParams cactus_captain_navigation[1] = {
#include "data_inc/D_L27_002425F8.inc"
};

/* How a pirate charges. */
NavigateParams cactus_pirate_charge_navigation[1] = {
#include "data_inc/D_L27_00242628.inc"
};

/* Settings by kind of pirate. */
CactusPirateForm cactus_pirate_forms[4] = {
#include "data_inc/D_L27_00242658.inc"
};

ReallyBasicGetHitConfig cactus_pirate_get_hit[1] = {
#include "data_inc/D_L27_00242688.inc"
};

BasicKnockbackConfig cactus_pirate_knockback[1] = {
#include "data_inc/D_L27_00242698.inc"
};

SpriteFlatEmitParams cactus_pirate_footstep_splash[1] = {
#include "data_inc/D_L27_002426D0.inc"
};

VectorSlot cactus_pirate_right_foot_offset[1] = {
#include "data_inc/D_L27_00242718.inc"
};

VectorSlot cactus_pirate_left_foot_offset[1] = {
#include "data_inc/D_L27_00242728.inc"
};

DirtTrailConfig cactus_pirate_dirt_trail[1] = {
#include "data_inc/D_L27_00242738.inc"
};

/* Launch speed by strength of the hit. */
f32 cactus_pirate_knockback_speeds[4] = {
#include "data_inc/D_L27_00243A60.inc"
};

/* Launch height by strength of the hit. */
f32 cactus_pirate_knockback_heights[4] = {
#include "data_inc/D_L27_00243A70.inc"
};

VirtualEntry _vt$11CPKnockback[16] = {
#include "data_inc/_vt$11CPKnockback.inc"
};

VirtualEntry _vt$11CPShootWall[16] = {
#include "data_inc/_vt$11CPShootWall.inc"
};

VirtualEntry _vt$13CPShootTarget[16] = {
#include "data_inc/_vt$13CPShootTarget.inc"
};

VirtualEntry _vt$6CPDial[16] = {
#include "data_inc/_vt$6CPDial.inc"
};

VirtualEntry _vt$6CPGrow[16] = {
#include "data_inc/_vt$6CPGrow.inc"
};

VirtualEntry _vt$7CPChase[16] = {
#include "data_inc/_vt$7CPChase.inc"
};

VirtualEntry _vt$7CPEnter[16] = {
#include "data_inc/_vt$7CPEnter.inc"
};

VirtualEntry _vt$8CPCharge[16] = {
#include "data_inc/_vt$8CPCharge.inc"
};
