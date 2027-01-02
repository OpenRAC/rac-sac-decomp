/* When set, the flag of the current suit does not end the ride. */
u8 klunk_ignore_suit_flag[4] = {0}; /* D_L30_0025D8B0 */

/* Near depth of the camera during the intro. */
f32 final_intro_near_depth[1] = {
#include "data_inc/D_L30_0025D9AC.inc"
};

/* Line system of the edges between the bombs. */
s32 nefarious_bomb_line_system[1] = {
#include "data_inc/D_L30_0025DE84.inc"
};

/* Line system of the glowing edges between the bombs. */
s32 nefarious_bomb_glow_line_system[1] = {
#include "data_inc/D_L30_0025DE88.inc"
};

/* Shift of the second bomb of a triangle when its direction is not known. */
VectorSlot nefarious_second_bomb_offset[1] = {
#include "data_inc/D_L30_002961B8.inc"
};

VectorSlot final_intro_boss_camera_offset[1] = {
#include "data_inc/D_L30_00298C08.inc"
};

VectorSlot final_intro_player_camera_offset[1] = {
#include "data_inc/D_L30_00298C18.inc"
};

Line_ParamsSlot nefarious_bomb_line_params[1] = {
#include "data_inc/D_L30_002995F0.inc"
};

Line_ParamsSlot nefarious_bomb_glow_line_params[1] = {
#include "data_inc/D_L30_00299608.inc"
};

/* Bones that the lasers leave from. */
u32 laser_sweep_origin_bones[2] = {
#include "data_inc/D_L30_00299620.inc"
};

/* Bones that give the direction of the lasers. */
u32 laser_sweep_direction_bones[2] = {
#include "data_inc/D_L30_00299628.inc"
};

/* Forward and upward speed of both bolts. */
Vec2 laser_sweep_speeds[2] = {
#include "data_inc/D_L30_00299630.inc"
};

VectorSlot robo_ratchet_muzzle_offset[1] = {
#include "data_inc/D_L30_00299890.inc"
};

VirtualEntry _vt$10BombAttack[16] = {
#include "data_inc/_vt$10BombAttack.inc"
};

VirtualEntry _vt$10FightIntro[16] = {
#include "data_inc/_vt$10FightIntro.inc"
};

VirtualEntry _vt$10JumpToSuit[16] = {
#include "data_inc/_vt$10JumpToSuit.inc"
};

VirtualEntry _vt$10LaserSweep[16] = {
#include "data_inc/_vt$10LaserSweep.inc"
};

VirtualEntry _vt$12AnimatedFire[7] = {
#include "data_inc/_vt$12AnimatedFire.inc"
};

VirtualEntry _vt$14CrossbowAttack[17] = {
#include "data_inc/_vt$14CrossbowAttack.inc"
};

VirtualEntry _vt$14PimpCaneAttack[16] = {
#include "data_inc/_vt$14PimpCaneAttack.inc"
};

VirtualEntry _vt$15GadgetbotAttack[16] = {
#include "data_inc/_vt$15GadgetbotAttack_c42ee121.inc"
};

VirtualEntry _vt$15JumpFromChamber[16] = {
#include "data_inc/_vt$15JumpFromChamber.inc"
};

VirtualEntry _vt$15RoboRatchetWait[16] = {
#include "data_inc/_vt$15RoboRatchetWait.inc"
};

VirtualEntry _vt$18NefJumpFromChamber[16] = {
#include "data_inc/_vt$18NefJumpFromChamber.inc"
};

VirtualEntry _vt$18RoboRatchetContent[7] = {
#include "data_inc/_vt$18RoboRatchetContent.inc"
};

VirtualEntry _vt$19RoboJumpFromChamber[16] = {
#include "data_inc/_vt$19RoboJumpFromChamber.inc"
};

VirtualEntry _vt$19RoboRatchetSuitWait[16] = {
#include "data_inc/_vt$19RoboRatchetSuitWait.inc"
};

VirtualEntry _vt$19SuitDeactivateScene[16] = {
#include "data_inc/_vt$19SuitDeactivateScene.inc"
};

VirtualEntry _vt$4Wait[16] = {
#include "data_inc/_vt$4Wait.inc"
};

VirtualEntry _vt$7Mounted[16] = {
#include "data_inc/_vt$7Mounted.inc"
};

VirtualEntry _vt$8SuitWait[16] = {
#include "data_inc/_vt$8SuitWait.inc"
};
