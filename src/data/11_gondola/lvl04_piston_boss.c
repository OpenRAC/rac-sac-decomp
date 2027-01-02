u32 piston_boss_cylinder_vertex_count[1] = {0}; /* D_L11_0028531C */

DataAddress piston_boss_cylinder_vertices[1] = {0}; /* D_L11_00285320 */

MobyAddress piston_boss_first_blossom[1] = {0}; /* D_L11_00285324 */

MobyAddress piston_boss_blossom_end[1] = {0}; /* D_L11_00285328 */

s32 piston_boss_spark_system[1] = {
#include "data_inc/D_L11_0028532C.inc"
};

TangleGrowthConfig piston_boss_tangle_growth[1] = {
#include "data_inc/D_L11_00285360.inc"
};

char lvl04_piston_boss_class_name[16] = {
#include "data_inc/D_L11_002C2120.inc"
};

/* Jump table of a switch. */
u32 switch_lvl04_piston_boss_update[12] = {
#include "data_inc/D_L11_002C21A0.inc"
};

/* Jump table of a switch. */
u32 switch_lvl04_piston_boss_go_to_next_state[8] = {
#include "data_inc/D_L11_002C21D0.inc"
};

char lvl04_piston_boss_pvars_name[24] = {
#include "data_inc/D_L11_002C61A0.inc"
};

Vec2 piston_boss_first_layer_uv_scale[1] = {
#include "data_inc/D_L11_002C61B8.inc"
};

Vec2 piston_boss_second_layer_uv_scale[1] = {
#include "data_inc/D_L11_002C61C0.inc"
};

/* Electricity around a player that touches the boss. */
MobyShockedConfig piston_boss_shock[1] = {
#include "data_inc/D_L11_002C61C8.inc"
};

/* Name hashes of the sounds. */
u32 piston_boss_sounds[4] = {
#include "data_inc/D_L11_002C61E8.inc"
};

MobyTypeInfoSlot Lvl04PistonBoss_typeInfo[1] = {
#include "data_inc/Lvl04PistonBoss_typeInfo.inc"
};
