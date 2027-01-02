/* Whether Clank is in the arena. */
u8 high_stakes_clank_in_arena[8] = {0}; /* D_L15_00259810 */

/* Electric arcs around Clank. */
Electric_Config high_stakes_clank_electric[1] = {
#include "data_inc/D_L15_00259820.inc"
};

char high_stakes_gb_clank_class_name[24] = {
#include "data_inc/D_L15_00294F78.inc"
};

/* Jump table of a switch. */
u32 switch_high_stakes_gb_clank_damage[12] = {
#include "data_inc/D_L15_00295000.inc"
};

/* Jump table of a switch. */
u32 switch_high_stakes_gb_clank_damage_2[6] = {
#include "data_inc/D_L15_00295030.inc"
};

char high_stakes_gb_clank_pvars_name[24] = {
#include "data_inc/D_L15_002982A0.inc"
};

u32 high_stakes_clank_sounds[2] = {
#include "data_inc/D_L15_002984B0.inc"
};

/* Where the electric arcs start, by arc. */
Vec3 high_stakes_clank_arc_starts[10] = {
#include "data_inc/D_L15_002984B8.inc"
};

/* Where the electric arcs end at first, by arc. */
Vec3 high_stakes_clank_arc_low_ends[10] = {
#include "data_inc/D_L15_00298530.inc"
};

/* Where the electric arcs end at the height of the shock, by arc. */
Vec3 high_stakes_clank_arc_high_ends[10] = {
#include "data_inc/D_L15_002985A8.inc"
};

MobyShockedConfig high_stakes_clank_shocked[1] = {
#include "data_inc/D_L15_00298620.inc"
};

MobyFlameConfigSlot high_stakes_clank_flame[1] = {
#include "data_inc/D_L15_00298640.inc"
};

u32 high_stakes_clank_idle_animations[4] = {
#include "data_inc/D_L15_00298658.inc"
};

u32 high_stakes_clank_hit_animations[4] = {
#include "data_inc/D_L15_00298668.inc"
};

MobyTypeInfoSlot HighStakesGBClank_typeInfo[1] = {
#include "data_inc/HighStakesGBClank_typeInfo.inc"
};
