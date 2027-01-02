/* Particle system of the energy field. */
s32 lock_shield_field_system[1] = {
#include "data_inc/D_L28_0020509C.inc"
};

char lock_challenge_class_name[16] = {
#include "data_inc/D_L28_0023B510.inc"
};

char lock_challenge_pvars_name[24] = {
#include "data_inc/D_L28_0023C800.inc"
};

char lock_shield_pvars_name[16] = {
#include "data_inc/D_L28_0023C818.inc"
};

EnergyFieldConfig lock_shield_field_config[1] = {
#include "data_inc/D_L28_0023C828.inc"
};

/* Height and depth of the points of the shield's outline. */
ShieldPoint lock_shield_outline[6] = {
#include "data_inc/D_L28_0023C848.inc"
};

MobyTypeInfo LockChallenge_typeInfo[1] = {
#include "data_inc/LockChallenge_typeInfo.inc"
};

MobyTypeInfo LockShield_typeInfo[1] = {
#include "data_inc/LockShield_typeInfo.inc"
};
