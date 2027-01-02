/* Size of the transient data of the states of giant Clank. */
s32 gcp_transient_size[1] = {0}; /* D_L05_002032D8 */

u8 gcp_health_regen_enabled[4] = {
#include "data_inc/D_L05_002032DC.inc"
};

/* Flames of the rockets of giant Clank. */
GENPAR_QwarkRocketConfigSlot gcp_rocket_config[1] = {
#include "data_inc/D_L05_002032E0.inc"
};

/* Flames of the rockets in the dam level. */
GENPAR_QwarkRocketConfig gcp_dam_rocket_config[1] = {
#include "data_inc/D_L05_00203338.inc"
};

/* Particle system of the rocket flames. */
s32 gcp_rocket_system[1] = {
#include "data_inc/D_L05_0020338C.inc"
};

/* Point of giant Clank that the camera follows. */
VectorSlot gcp_camera_target_offset[1] = {
#include "data_inc/D_L05_00238140.inc"
};

/* Animation times of the hits of the spin attack. */
f32 gcp_spin_attack_hit_times[2] = {
#include "data_inc/D_L05_00238150.inc"
};

GiantMotionSlot gcp_walk_motion[1] = {
#include "data_inc/D_L05_00238158.inc"
};

GiantMotionSlot gcp_cover_walk_motion[1] = {
#include "data_inc/D_L05_00238178.inc"
};

GiantMotionSlot gcp_knockback_motion[1] = {
#include "data_inc/D_L05_00238198.inc"
};

GiantMotionSlot gcp_dash_motion[1] = {
#include "data_inc/D_L05_002381B8.inc"
};

/* Motion of the states in which the player cannot turn. */
GiantMotionSlot gcp_locked_motion[1] = {
#include "data_inc/D_L05_002381D8.inc"
};

GiantMotionSlot gcp_idle_motion[1] = {
#include "data_inc/D_L05_002381F8.inc"
};

GiantMotionSlot gcp_cover_idle_motion[1] = {
#include "data_inc/D_L05_00238218.inc"
};

GiantMeleeAttacks gcp_melee_attacks[1] = {
#include "data_inc/D_L05_00238238.inc"
};

GiantComboStep gcp_melee_combo[3] = {
#include "data_inc/D_L05_002382D8.inc"
};

GiantMotionSlot gcp_melee_motion[1] = {
#include "data_inc/D_L05_00238320.inc"
};

/* Motion of the states of pain and death. */
GiantMotionSlot gcp_hurt_motion[1] = {0}; /* D_L05_00238340 */

/* Signatures of the sounds of giant Clank. */
u32 gcp_sounds[2] = {
#include "data_inc/D_L05_00238360.inc"
};

/* Signatures of the sounds of the punches. */
u32 gcp_melee_sounds[2] = {
#include "data_inc/D_L05_00238368.inc"
};

GiantAnimation gcp_animations[32] = {
#include "data_inc/D_L05_00238370.inc"
};

/* Place of each rocket on its own bone. */
VectorSlot gcp_rocket_offset[1] = {
#include "data_inc/D_L05_00238600.inc"
};

/* Place of a rocket on the body; the other one is its mirror. */
VectorSlot gcp_mirrored_rocket_offset[1] = {
#include "data_inc/D_L05_00238610.inc"
};

VectorSlot gcp_torso_turn_axis[1] = {
#include "data_inc/D_L05_00238620.inc"
};

VirtualEntry _vt$13GCP_DashState[9] = {
#include "data_inc/_vt$13GCP_DashState.inc"
};

VirtualEntry _vt$13GCP_HurtState[9] = {
#include "data_inc/_vt$13GCP_HurtState.inc"
};

VirtualEntry _vt$13GCP_IdleState[9] = {
#include "data_inc/_vt$13GCP_IdleState.inc"
};

VirtualEntry _vt$13GCP_WalkState[9] = {
#include "data_inc/_vt$13GCP_WalkState.inc"
};

VirtualEntry _vt$14GCP_DeathState[9] = {
#include "data_inc/_vt$14GCP_DeathState.inc"
};

VirtualEntry _vt$14GCP_MeleeState[9] = {
#include "data_inc/_vt$14GCP_MeleeState.inc"
};

VirtualEntry _vt$16GCP_StunnedState[9] = {
#include "data_inc/_vt$16GCP_StunnedState.inc"
};

VirtualEntry _vt$18GCP_CodeControlled[9] = {
#include "data_inc/_vt$18GCP_CodeControlled.inc"
};

VirtualEntry _vt$18GCP_KnockbackState[9] = {
#include "data_inc/_vt$18GCP_KnockbackState.inc"
};

VirtualEntry _vt$19GCP_SpinAttackState[9] = {
#include "data_inc/_vt$19GCP_SpinAttackState.inc"
};

VirtualEntry _vt$24GCP_MegaBlasterFireState[9] = {
#include "data_inc/_vt$24GCP_MegaBlasterFireState.inc"
};

VirtualEntry _vt$26GCP_MegaBlasterExpandState[9] = {
#include "data_inc/_vt$26GCP_MegaBlasterExpandState.inc"
};

VirtualEntry _vt$27GCP_MegaBlasterPullOutState[9] = {
#include "data_inc/_vt$27GCP_MegaBlasterPullOutState.inc"
};

VirtualEntry _vt$27GCP_MegaBlasterPutAwayState[9] = {
#include "data_inc/_vt$27GCP_MegaBlasterPutAwayState.inc"
};
