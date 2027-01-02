s32 pirate_gun_extra_content_size[1] = {0}; /* D_L23_0020C758 */

MobyTypeAddress pirate_gun_moby_type[1] = {0}; /* D_L23_0020C75C */

char pirate_gun_class_name[16] = {
#include "data_inc/D_L23_00242F08.inc"
};

char pirate_gun_pvars_name[16] = {
#include "data_inc/D_L23_00243C70.inc"
};

/* How far a gunner comes forward when it appears. */
f32 pirate_gun_spawn_distance[2] = {
#include "data_inc/D_L23_00244390.inc"
};

BasicNavigateToPointConfig pirate_gun_navigate[1] = {
#include "data_inc/D_L23_00244398.inc"
};

ReallyBasicGetHitConfig pirate_gun_get_hit[1] = {
#include "data_inc/D_L23_002443A8.inc"
};

BasicFireProjectileConfig pirate_gun_fire[1] = {
#include "data_inc/D_L23_002443B8.inc"
};

f32 pirate_gun_shot_times[2] = {
#include "data_inc/D_L23_00244BC8.inc"
};

MobyTypeInfo PirateGun_typeInfo[1] = {
#include "data_inc/PirateGun_typeInfo.inc"
};
