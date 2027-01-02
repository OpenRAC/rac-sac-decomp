MobyTypeInfo ChuuninFireball_typeInfo[1] = {
#include "data_inc/ChuuninFireball_typeInfo.inc"
};

MobyTypeInfo Chuunin_typeInfo[1] = {
#include "data_inc/Chuunin_typeInfo.inc"
};

/* Particle system of the fire breath. */
s32 chuunin_fire_smoke_system[1] = {
#include "data_inc/D_L04_00288EAC.inc"
};

/* Particle system of the smoke that hides him. */
s32 chuunin_smoke_spiral_system[1] = {
#include "data_inc/D_L04_00288EB0.inc"
};

/* The largest data of a state. */
s32 chuunin_state_data_size[1] = {0}; /* D_L04_00288EB4 */

/* How he moves to another place. */
NavigateParams chuunin_reposition_navigation[1] = {
#include "data_inc/D_L04_00288EC0.inc"
};

/* The fire that he breathes. */
FireSmokeConfig chuunin_fire_breath[1] = {
#include "data_inc/D_L04_00288EF0.inc"
};

FireSmokeMotionSlot chuunin_fire_breath_rise[1] = {
#include "data_inc/D_L04_00288F28.inc"
};

DECAL_FiveKeyRamp chuunin_footprint_keys[1] = {
#include "data_inc/D_L04_00288F58.inc"
};

DECAL_CSRampConfig chuunin_footprint_config[1] = {
#include "data_inc/D_L04_00289010.inc"
};

DECAL_CircleVolume chuunin_footprint_circle[1] = {
#include "data_inc/D_L04_00289030.inc"
};

s32 chuunin_fireball_spin_whip_system[2] = {0}; /* D_L04_00289040 */

char chuunin_class_name[8] = {
#include "data_inc/D_L04_002C6978.inc"
};

char chuunin_fireball_class_name[16] = {
#include "data_inc/D_L04_002C69E8.inc"
};

char chuunin_pvars_name[16] = {
#include "data_inc/D_L04_002CB560.inc"
};

/* Where he throws a fireball from. */
VectorSlot chuunin_muzzle_offset[1] = {
#include "data_inc/D_L04_002CB598.inc"
};

/* How fast a hit throws him, by its strength. */
f32 chuunin_hit_speeds[4] = {
#include "data_inc/D_L04_002CB5A8.inc"
};

NinjaSmokeSpiralConfig chuunin_smoke_spiral[1] = {
#include "data_inc/D_L04_002CB5B8.inc"
};

/* The animations of a fall to his death. */
LaunchAnimsSlot chuunin_launch_animations[1] = {
#include "data_inc/D_L04_002CB5F0.inc"
};

BasicPlayAnimConfig chuunin_idle[1] = {
#include "data_inc/D_L04_002CB5F8.inc"
};

/* The start of an attack. */
BasicPlayAnimConfig chuunin_attack[1] = {
#include "data_inc/D_L04_002CB610.inc"
};

BasicFireProjectileConfig chuunin_shoot[1] = {
#include "data_inc/D_L04_002CB628.inc"
};

BasicTurnToTargetConfig chuunin_turn_to_target[1] = {
#include "data_inc/D_L04_002CB640.inc"
};

/* For the summoning and the cloning. */
BasicPlayAnimConfig chuunin_summon[1] = {
#include "data_inc/D_L04_002CB650.inc"
};

BasicGetHitConfig chuunin_get_hit[1] = {
#include "data_inc/D_L04_002CB668.inc"
};

BasicGetHitConfig chuunin_death[1] = {
#include "data_inc/D_L04_002CB680.inc"
};

VectorSlot chuunin_right_foot_offset[1] = {
#include "data_inc/D_L04_002CB6A0.inc"
};

VectorSlot chuunin_left_foot_offset[1] = {
#include "data_inc/D_L04_002CB6B0.inc"
};

TangleVineTrapConfig chuunin_vine_trap[1] = {
#include "data_inc/D_L04_002CB6C0.inc"
};

BasicKnockbackConfig chuunin_knockback[1] = {
#include "data_inc/D_L04_002CB6C8.inc"
};

/* How a fireball turns to its target. */
SpringParamsSlot chuunin_fireball_turn_spring[1] = {
#include "data_inc/D_L04_002CB700.inc"
};

/* The times of the animation that he throws at. */
f32 chuunin_shot_times[2] = {
#include "data_inc/D_L04_002CF7D8.inc"
};

/* By the strength of the damage. */
f32 chuunin_knockback_speeds[4] = {
#include "data_inc/D_L04_002CF7E0.inc"
};

/* By the strength of the damage. */
f32 chuunin_knockback_heights[4] = {
#include "data_inc/D_L04_002CF7F0.inc"
};

/* Where a cuff link bomb sticks to the chuunin. */
CuffLinkBombConfig chuunin_cuff_link_bomb[1] = {
#include "data_inc/D_L04_002CFC58.inc"
};

VirtualEntry _vt$11ChuuninIdle[16] = {
#include "data_inc/_vt$11ChuuninIdle.inc"
};

VirtualEntry _vt$12ChuuninClone[16] = {
#include "data_inc/_vt$12ChuuninClone.inc"
};

VirtualEntry _vt$12ChuuninDeath[17] = {
#include "data_inc/_vt$12ChuuninDeath.inc"
};

VirtualEntry _vt$12ChuuninEnter[16] = {
#include "data_inc/_vt$12ChuuninEnter.inc"
};

VirtualEntry _vt$12ChuuninReset[16] = {
#include "data_inc/_vt$12ChuuninReset.inc"
};

VirtualEntry _vt$12ChuuninShoot[17] = {
#include "data_inc/_vt$12ChuuninShoot.inc"
};

VirtualEntry _vt$14ChuuninContent[7] = {
#include "data_inc/_vt$14ChuuninContent.inc"
};

VirtualEntry _vt$17ChuuninFireBreath[16] = {
#include "data_inc/_vt$17ChuuninFireBreath.inc"
};

VirtualEntry _vt$17ChuuninReposition[16] = {
#include "data_inc/_vt$17ChuuninReposition.inc"
};

VirtualEntry _vt$20ChuuninStealthAppear[16] = {
#include "data_inc/_vt$20ChuuninStealthAppear.inc"
};

VirtualEntry _vt$22ChuuninFireballContent[4] = {
#include "data_inc/_vt$22ChuuninFireballContent.inc"
};
