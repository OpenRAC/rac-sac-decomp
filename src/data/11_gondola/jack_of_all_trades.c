/* Largest memory that a state of the state machine needs. */
s32 jack_boss_state_memory_size[1] = {0}; /* D_L11_00284EB0 */

MobyAddress jack_boss_moby[1] = {0}; /* D_L11_00284EB8 */

char jack_of_all_trades_class_name[16] = {
#include "data_inc/D_L11_002C1A00.inc"
};

char jack_boss_grow_line[24] = {
#include "data_inc/D_L11_002C1A78.inc"
};

char jack_boss_laser_start_line[24] = {
#include "data_inc/D_L11_002C1A90.inc"
};

char jack_boss_laser_end_line[24] = {
#include "data_inc/D_L11_002C1AA8.inc"
};

/* Jump table of a switch. */
u32 switch_jack_of_all_trades_update_move_anim[8] = {
#include "data_inc/D_L11_002C1AC0.inc"
};

char jack_boss_damage_line_1[16] = {
#include "data_inc/D_L11_002C1B08.inc"
};

char jack_boss_damage_line_2[16] = {
#include "data_inc/D_L11_002C1B18.inc"
};

char jack_boss_damage_line_3[16] = {
#include "data_inc/D_L11_002C1B28.inc"
};

char jack_boss_damage_line_4[16] = {
#include "data_inc/D_L11_002C1B38.inc"
};

char jack_of_all_trades_pvars_name[24] = {
#include "data_inc/D_L11_002C5778.inc"
};

/* Share of the damage of his weapons by the number of retries. */
f32 jack_boss_damage_scales[4] = {
#include "data_inc/D_L11_002C5BA8.inc"
};

/* Bones of the two hands that fire the laser. */
s32 jack_boss_laser_bones[2] = {
#include "data_inc/D_L11_002C5BD8.inc"
};

BasicGetHitConfig jack_boss_death[1] = {
#include "data_inc/D_L11_002C5C50.inc"
};

/* Name hashes of the sounds. */
u32 jack_boss_sounds[2] = {
#include "data_inc/D_L11_002C5C68.inc"
};

MobyTypeInfo JackOfAllTrades_typeInfo[1] = {
#include "data_inc/JackOfAllTrades_typeInfo.inc"
};
