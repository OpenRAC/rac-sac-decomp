/* Step of the end of the fight: save restored, question asked. */
s32 final_boss_won_step[1] = {0}; /* D_L30_0025D10C */

char final_boss_fight_controller_class_name[32] = {
#include "data_inc/D_L30_00295120.inc"
};

char kingpin_intro_line[24] = {
#include "data_inc/D_L30_002951A8.inc"
};

char nefarious_intro_line[32] = {
#include "data_inc/D_L30_002951C0.inc"
};

char robo_ratchet_intro_line[24] = {
#include "data_inc/D_L30_002951E0.inc"
};

char klunk_first_taunt_line[16] = {
#include "data_inc/D_L30_002951F8.inc"
};

char klunk_second_taunt_line[16] = {
#include "data_inc/D_L30_00295208.inc"
};

char klunk_second_hit_line[16] = {
#include "data_inc/D_L30_00295218.inc"
};

char klunk_first_hit_line[16] = {
#include "data_inc/D_L30_00295228.inc"
};

char final_boss_fight_controller_pvars_name[32] = {
#include "data_inc/D_L30_002972C8.inc"
};

/* Seat of Clank by suit. */
Vec4 clank_suit_offsets[3] = {
#include "data_inc/D_L30_00298558.inc"
};

/* Name hashes of the sounds. */
u32 final_boss_fight_sounds[2] = {
#include "data_inc/D_L30_00298588.inc"
};

MobyTypeInfo FinalBossFightController_typeInfo[1] = {
#include "data_inc/FinalBossFightController_typeInfo.inc"
};
