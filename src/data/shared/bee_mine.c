MobyTypeInfo BeeMine_typeInfo[1] = {
#include "data_inc/BeeMine_typeInfo.inc"
};

/* Id of a particle system. */
s32 bee_mine_poison_front_system[1] = {
#include "data_inc/D_L03_00295258.inc"
};

/* Id of a particle system. */
s32 bee_mine_poison_back_system[1] = {
#include "data_inc/D_L03_0029525C.inc"
};

char bee_mine_class_name[8] = {
#include "data_inc/D_L03_002D0A88.inc"
};

u32 D_L03_002D0AF8[2] = {0}; /* D_L03_002D0AF8 */

/* Jump table of a switch. */
u32 switch_bee_mine_update[10] = {
#include "data_inc/D_L03_002D0B00.inc"
};

/* The flame of the jet. */
FireCardConfig bee_mine_jet_config[1] = {
#include "data_inc/D_L03_002D6408.inc"
};

u32 D_L03_002D6438[2] = {
#include "data_inc/D_L03_002D6438.inc"
};

/* How far it swings up and down, by size. */
f32 bee_mine_hover_heights[2] = {
#include "data_inc/D_L03_002D6440.inc"
};

/* The smallest step of the swing in a frame, by size. */
f32 bee_mine_hover_steps_min[2] = {
#include "data_inc/D_L03_002D6448.inc"
};

/* The largest step of the swing in a frame, by size. */
f32 bee_mine_hover_steps_max[2] = {
#include "data_inc/D_L03_002D6450.inc"
};

/* Poison in a wide cone. */
SmokeConfig bee_mine_wide_cone_poison[1] = {
#include "data_inc/D_L03_002D6458.inc"
};

/* Poison in a narrow cone. */
SmokeConfig bee_mine_narrow_cone_poison[1] = {
#include "data_inc/D_L03_002D6498.inc"
};

/* The first poison on a ring. */
SmokeConfig bee_mine_first_ring_poison[1] = {
#include "data_inc/D_L03_002D64D8.inc"
};

/* The second poison on a ring. */
SmokeConfig bee_mine_second_ring_poison[1] = {
#include "data_inc/D_L03_002D6518.inc"
};

/* Name hashes of the sounds. */
u32 bee_mine_sounds[12] = {
#include "data_inc/D_L03_002D6558.inc"
};

f32 g_beeMine_gravity[2] = {
#include "data_inc/g_beeMine_gravity.inc"
};
