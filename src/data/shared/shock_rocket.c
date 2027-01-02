DECAL_RampKey shock_rocket_footprint_ramp[2] = {
#include "data_inc/D_L03_00296588.inc"
};

DECAL_CSRampConfig shock_rocket_footprint[1] = {
#include "data_inc/D_L03_002965D0.inc"
};

DECAL_CircleVolume shock_rocket_footprint_area[1] = {
#include "data_inc/D_L03_002965F0.inc"
};

s32 shock_rocket_footprint_system[1] = {
#include "data_inc/D_L03_00296600.inc"
};

s32 shock_rocket_flash_system[1] = {
#include "data_inc/D_L03_00296604.inc"
};

FLASH_EmitterConfig shock_rocket_flash[1] = {
#include "data_inc/D_L03_00296608.inc"
};

char shock_rocket_intro_help[24] = {
#include "data_inc/D_L03_002D3018.inc"
};

char shock_rocket_mod_lock_help[32] = {
#include "data_inc/D_L03_002D3030.inc"
};

char shock_rocket_mod_lockon_help[32] = {
#include "data_inc/D_L03_002D3050.inc"
};

VectorSlot shock_rocket_muzzle_offset[1] = {
#include "data_inc/D_L03_002D8348.inc"
};

/* The directions of shots without a target. */
Vec3 shock_rocket_spread_directions[4] = {
#include "data_inc/D_L03_002D8358.inc"
};

/* For each count of shots, the direction that each of them takes. */
u8 shock_rocket_spread_orders[16] = {
#include "data_inc/D_L03_002D8388.inc"
};

/* How strong a shot is, by weapon level. */
f32 shock_rocket_powers[8] = {
#include "data_inc/D_L03_002D8398.inc"
};

/* Frames to a full static charge by weapon level. */
f32 shock_rocket_static_charge_frames[8] = {
#include "data_inc/D_L03_002D83B8.inc"
};

/* The ranges of the aim help. */
PLAYER_AutoAimConfigSlot shock_rocket_auto_aim[1] = {
#include "data_inc/D_L03_002D83D8.inc"
};

VectorSlot shock_rocket_first_person_offset[1] = {
#include "data_inc/D_L03_002D83F8.inc"
};

/* The feet that the static mod draws its sparks from. */
u32 shock_rocket_foot_bones[2] = {
#include "data_inc/D_L03_002D8408.inc"
};

/* Name hashes of the sounds. */
u32 shock_rocket_sounds[2] = {
#include "data_inc/D_L03_002D8410.inc"
};

MobyTypeInfo ShockRocket_typeInfo[1] = {
#include "data_inc/ShockRocket_typeInfo.inc"
};
