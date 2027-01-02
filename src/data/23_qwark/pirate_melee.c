s32 pirate_melee_extra_content_size[1] = {0}; /* D_L23_0020C808 */

MobyTypeAddress pirate_melee_moby_type[1] = {0}; /* D_L23_0020C80C */

char pirate_melee_class_name[16] = {
#include "data_inc/D_L23_00242FF8.inc"
};

char pirate_melee_pvars_name[24] = {
#include "data_inc/D_L23_00243C98.inc"
};

/* How far a melee pirate comes forward when it appears. */
f32 pirate_melee_spawn_distance[2] = {
#include "data_inc/D_L23_002443D0.inc"
};

BasicNavigateToPointConfig pirate_melee_navigate[1] = {
#include "data_inc/D_L23_002443D8.inc"
};

ConditionalMeleeConfig pirate_melee_attack[1] = {
#include "data_inc/D_L23_002443E8.inc"
};

ReallyBasicGetHitConfig pirate_melee_get_hit[1] = {
#include "data_inc/D_L23_00244410.inc"
};

NavigateParams pirate_melee_navigation[1] = {
#include "data_inc/D_L23_00244BD0.inc"
};

MobyTypeInfo PirateMelee_typeInfo[1] = {
#include "data_inc/PirateMelee_typeInfo.inc"
};
