s32 mace_gladiator_shock_ribbon_system[1] = {
#include "data_inc/D_L03_00294CD0.inc"
};

STREAK_ConfigSlot mace_gladiator_slam_streaks[1] = {
#include "data_inc/D_L03_00294CE0.inc"
};

STREAK_SphereEmitter mace_gladiator_slam_emitter[1] = {
#include "data_inc/D_L03_00294D10.inc"
};

/* Jump table of a switch. */
u32 switch_mace_gladiator_charge_slam_update[6] = {
#include "data_inc/D_L03_002D0380.inc"
};

/* By variant, the normal one first. */
NavigateParams arena_mace_gladiator_navigation[2] = {
#include "data_inc/D_L03_002D4DD8.inc"
};

/* After the charge, while the mace comes down; by variant. */
NavigateParams arena_mace_gladiator_slam_follow_navigation[2] = {
#include "data_inc/D_L03_002D4E38.inc"
};

/* While it falls after the jump; by variant. */
NavigateParams arena_mace_gladiator_jump_slam_fall_navigation[2] = {
#include "data_inc/D_L03_002D4EF8.inc"
};

AnimDataSlot arena_mace_gladiator_charge_slam_ready_animation[1] = {
#include "data_inc/D_L03_002D4F68.inc"
};

AnimDataSlot arena_mace_gladiator_charge_slam_hold_animation[1] = {
#include "data_inc/D_L03_002D4F78.inc"
};

AnimDataSlot arena_mace_gladiator_charge_slam_release_animation[1] = {
#include "data_inc/D_L03_002D4F88.inc"
};

AnimDataSlot arena_mace_gladiator_idle_animation[1] = {
#include "data_inc/D_L03_002D4FD8.inc"
};

AnimDataSlot arena_mace_gladiator_jump_slam_fall_animation[1] = {
#include "data_inc/D_L03_002D4FE8.inc"
};

AnimDataSlot arena_mace_gladiator_jump_slam_land_animation[1] = {
#include "data_inc/D_L03_002D4FF8.inc"
};

ShockwaveParams arena_mace_gladiator_super_slam_shock_wave[1] = {
#include "data_inc/D_L03_002D5040.inc"
};

VirtualEntry _vt$18MaceGladiator_Slam[14] = {
#include "data_inc/_vt$18MaceGladiator_Slam.inc"
};

VirtualEntry _vt$19MaceGladiator_Death[15] = {
#include "data_inc/_vt$19MaceGladiator_Death.inc"
};

VirtualEntry _vt$20MaceGladiator_Porked[14] = {
#include "data_inc/_vt$20MaceGladiator_Porked.inc"
};

VirtualEntry _vt$22MaceGladiator_JumpSlam[13] = {
#include "data_inc/_vt$22MaceGladiator_JumpSlam.inc"
};

VirtualEntry _vt$22MaceGladiator_PlayAnim[13] = {
#include "data_inc/_vt$22MaceGladiator_PlayAnim.inc"
};

VirtualEntry _vt$23MaceGladiator_SuperSlam[14] = {
#include "data_inc/_vt$23MaceGladiator_SuperSlam.inc"
};

VirtualEntry _vt$24MaceGladiator_ChargeSlam[13] = {
#include "data_inc/_vt$24MaceGladiator_ChargeSlam.inc"
};
