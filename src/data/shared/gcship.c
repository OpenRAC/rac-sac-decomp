u8 gcship_ignores_damage[4] = {0}; /* D_L24_00227504 */

/* One entry for each pair of guns. */
GcsGunAngles gcship_gun_angles[7] = {
#include "data_inc/D_L24_00227508.inc"
};

GCSPAR_PlayerBulletTrailConfig gcship_bullet_config[1] = {
#include "data_inc/D_L24_00227540.inc"
};

/* The axes of this bone are drawn unless it is negative. */
s32 gcship_debug_bone[1] = {
#include "data_inc/D_L24_00227578.inc"
};

char gcship_collect_missiles_help_name[24] = {
#include "data_inc/D_L24_00259D18.inc"
};

GcsShipAnimation gcship_animations[4] = {
#include "data_inc/D_L24_0025C850.inc"
};

/* Taken away from the matrix of the ship. */
VectorSlot gcship_model_offset[1] = {
#include "data_inc/D_L24_0025C880.inc"
};

VectorSlot gcship_center_min[1] = {
#include "data_inc/D_L24_0025C890.inc"
};

VectorSlot gcship_center_max[1] = {
#include "data_inc/D_L24_0025C8A0.inc"
};

VectorSlot gcship_deceleration[1] = {
#include "data_inc/D_L24_0025C8B0.inc"
};

VectorSlot gcship_acceleration[1] = {
#include "data_inc/D_L24_0025C8C0.inc"
};

VectorSlot gcship_max_speed[1] = {
#include "data_inc/D_L24_0025C8D0.inc"
};

VectorSlot gcship_gun_offset[1] = {
#include "data_inc/D_L24_0025C8E0.inc"
};

GcsRocketMount gcship_rocket_mounts[2] = {
#include "data_inc/D_L24_0025C8F0.inc"
};

GcsJetMount gcship_jet_mounts[2] = {
#include "data_inc/D_L24_0025C918.inc"
};

Vec3 gcship_jet_offsets[2] = {
#include "data_inc/D_L24_0025C948.inc"
};

GcsShipRocket gcship_rocket[1] = {
#include "data_inc/D_L24_0025C960.inc"
};

GcsShipState gcship_default_state[1] = {
#include "data_inc/D_L24_0025C9C8.inc"
};

VirtualEntry _vt$16GCSHIP_IdleState[9] = {
#include "data_inc/_vt$16GCSHIP_IdleState.inc"
};

VirtualEntry _vt$16GCSHIP_StunState[9] = {
#include "data_inc/_vt$16GCSHIP_StunState.inc"
};

VirtualEntry _vt$17GCSHIP_DeathState[9] = {
#include "data_inc/_vt$17GCSHIP_DeathState.inc"
};

VirtualEntry _vt$17GCSHIP_ShootState[9] = {
#include "data_inc/_vt$17GCSHIP_ShootState.inc"
};
