BALLPHYSICS_Config shardgun_shell_ball[1] = {
#include "data_inc/D_L03_002963A0.inc"
};

s32 shardgun_shell_dust_system[1] = {
#include "data_inc/D_L03_002963F4.inc"
};

DUST_SphereEmitter shardgun_shell_dust_emitter[1] = {
#include "data_inc/D_L03_002963F8.inc"
};

s32 shardgun_shot_ribbon_system[2] = {
#include "data_inc/D_L03_00296418.inc"
};

/* By level of the weapon. */
RIBBON_Linear2DSettings shardgun_shot_trails[8] = {
#include "data_inc/D_L03_00296420.inc"
};

RIBBON_Linear2DSettings shardgun_shot_special_trail[1] = {
#include "data_inc/D_L03_00296560.inc"
};

char shard_gun_shell_class_name[16] = {
#include "data_inc/D_L03_002D2EB0.inc"
};

char shard_gun_shot_class_name[16] = {
#include "data_inc/D_L03_002D2F28.inc"
};

DUST_Config shardgun_shell_dust[1] = {
#include "data_inc/D_L03_002D8310.inc"
};

MobyTypeInfo ShardGunShell_typeInfo[1] = {
#include "data_inc/ShardGunShell_typeInfo.inc"
};

MobyTypeInfo ShardGunShot_typeInfo[1] = {
#include "data_inc/ShardGunShot_typeInfo.inc"
};

VirtualEntry _vt$19ShardGunShotContent[4] = {
#include "data_inc/_vt$19ShardGunShotContent.inc"
};
