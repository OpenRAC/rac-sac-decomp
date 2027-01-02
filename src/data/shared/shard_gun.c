s32 shardgun_charge_system[2] = {
#include "data_inc/D_L03_00296190.inc"
};

DUST_ConeEmitter shardgun_charge_emitter[1] = {
#include "data_inc/D_L03_00296198.inc"
};

s32 shardgun_release_system[1] = {
#include "data_inc/D_L03_002961E8.inc"
};

s32 shardgun_second_release_system[1] = {
#include "data_inc/D_L03_002961EC.inc"
};

DUST_SphereEmitter shardgun_release_sphere_emitters[2] = {
#include "data_inc/D_L03_002961F0.inc"
};

DUST_ConeEmitter shardgun_release_cone_emitters[2] = {
#include "data_inc/D_L03_00296230.inc"
};

s32 shardgun_decal_system[2] = {
#include "data_inc/D_L03_002962D0.inc"
};

DECAL_ThreeKeyRamp shardgun_decal_ramp[1] = {
#include "data_inc/D_L03_002962D8.inc"
};

DECAL_CSRampConfig shardgun_decal[1] = {
#include "data_inc/D_L03_00296348.inc"
};

DECAL_CircleVolume shardgun_decal_area[1] = {
#include "data_inc/D_L03_00296368.inc"
};

DECAL_CSRampEmitter shardgun_decal_emitter[1] = {
#include "data_inc/D_L03_00296378.inc"
};

/* Part of a particle that is left from the last frame. */
f32 shardgun_release_sphere_count[1] = {0}; /* D_L03_00296390 */

/* Part of a particle that is left from the last frame. */
f32 shardgun_release_cone_count[1] = {0}; /* D_L03_00296394 */

/* Part of a particle that is left from the last frame. */
f32 shardgun_charge_count[2] = {0}; /* D_L03_00296398 */

char shard_gun_intro_help[24] = {
#include "data_inc/D_L03_002D2E68.inc"
};

char shard_gun_mod_freeze_help[24] = {
#include "data_inc/D_L03_002D2E80.inc"
};

char shard_gun_mod_charge_help[24] = {
#include "data_inc/D_L03_002D2E98.inc"
};

Vec3 shard_gun_muzzle_offset[1] = {
#include "data_inc/D_L03_002D8140.inc"
};

f32 D_L03_002D814C[1] = {
#include "data_inc/D_L03_002D814C.inc"
};

VectorSlot shard_gun_first_person_offset[1] = {
#include "data_inc/D_L03_002D8150.inc"
};

/* Where the empty shells leave the gun. */
VectorSlot shard_gun_shell_offset[1] = {
#include "data_inc/D_L03_002D8160.inc"
};

/* Half the time between shots by weapon level. */
f32 shard_gun_cooldowns[8] = {
#include "data_inc/D_L03_002D8170.inc"
};

/* The strength of a shot by its charge. */
f32 shard_gun_charge_scales[10] = {
#include "data_inc/D_L03_002D8190.inc"
};

/* The charge gained in a second by weapon level. */
f32 shard_gun_charge_rates[8] = {
#include "data_inc/D_L03_002D81B8.inc"
};

DUST_Config shardgun_charge_dust[1] = {
#include "data_inc/D_L03_002D81D8.inc"
};

VectorSlot shard_gun_charge_effect_offset[1] = {
#include "data_inc/D_L03_002D8210.inc"
};

DUST_Config shardgun_release_sphere_dust_0[1] = {
#include "data_inc/D_L03_002D8220.inc"
};

DUST_Config shardgun_release_sphere_dust_1[1] = {
#include "data_inc/D_L03_002D8258.inc"
};

/* Lifts the center of the blast off the floor. */
VectorSlot shard_gun_ground_offset[1] = {
#include "data_inc/D_L03_002D8290.inc"
};

DUST_Config shardgun_release_cone_dust_0[1] = {
#include "data_inc/D_L03_002D82A0.inc"
};

DUST_Config shardgun_release_cone_dust_1[1] = {
#include "data_inc/D_L03_002D82D8.inc"
};

MobyTypeInfo ShardGun_typeInfo[1] = {
#include "data_inc/ShardGun_typeInfo.inc"
};
