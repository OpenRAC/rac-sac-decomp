/* One of the two fires of a burning turret. */
GENPAR_FireConfig level08_turret_first_fire[1] = {
#include "data_inc/D_L22_0027D098.inc"
};

/* One of the two fires of a burning turret. */
GENPAR_FireConfig level08_turret_second_fire[1] = {
#include "data_inc/D_L22_0027D0D8.inc"
};

/* Point from which the turret looks and around which it aims. */
Vec4 level08_turret_eye[1] = {
#include "data_inc/D_L22_002BB1F0.inc"
};

/* One of the two muzzles that fire in turn. */
Vec4 level08_turret_first_muzzle[1] = {
#include "data_inc/D_L22_002BB200.inc"
};

/* One of the two muzzles that fire in turn. */
Vec4 level08_turret_second_muzzle[1] = {
#include "data_inc/D_L22_002BB210.inc"
};

VectorSlot level08_turret_first_fire_velocity[1] = {
#include "data_inc/D_L22_002BB220.inc"
};

VectorSlot level08_turret_second_fire_velocity[1] = {
#include "data_inc/D_L22_002BB230.inc"
};

u32 level08_turret_sounds[4] = {
#include "data_inc/D_L22_002BB240.inc"
};

RewardInfo level08_turret_reward_info[2] = {
#include "data_inc/D_L22_002BB250.inc"
};

MobyTypeInfo Level08Turret_typeInfo[1] = {
#include "data_inc/Level08Turret_typeInfo.inc"
};

/* Flames on what the burning turret touches. */
MobyFlameConfig g_Level08Turret_mobyFlameConfig[1] = {
#include "data_inc/g_Level08Turret_mobyFlameConfig.inc"
};
