/* Retries of the fight, at most three, which make Jack weaker. */
s32 jack_boss_retry_count[1] = {0}; /* D_L11_00284EAC */

/* Counter whose lowest bit chooses the hand of the next bomb. */
s32 jack_boss_bomb_hand[1] = {0}; /* D_L11_00284EBC */

/* Jump table of a switch. */
u32 switch_joat_reposition_set_move_state[6] = {
#include "data_inc/D_L11_002C1AE0.inc"
};

/* Start of the line that must be clear before a throw. */
VectorSlot jack_boss_throw_offset[1] = {
#include "data_inc/D_L11_002C5B98.inc"
};

/* How far a thrown hat leads the player, by the number of retries. */
s32 jack_boss_hat_lead_times[4] = {
#include "data_inc/D_L11_002C5BB8.inc"
};

/* Movement to the range of the next attack. */
NavigateParams jack_boss_run_navigation[1] = {
#include "data_inc/D_L11_002C5BE0.inc"
};

/* Movement around the player. */
NavigateParams jack_boss_strafe_navigation[1] = {
#include "data_inc/D_L11_002C5C10.inc"
};

AttackRange jack_boss_missile_range[1] = {
#include "data_inc/D_L11_002C5C40.inc"
};

/* Pauses after each attack, in the story and in a replay. */
JackAttackPauses jack_boss_attack_pauses[2] = {
#include "data_inc/D_L11_002C5C70.inc"
};

/* Times in the animation at which the two hands throw. */
f32 jack_boss_throw_times[2] = {
#include "data_inc/D_L11_002C5D60.inc"
};

/* Bones of the two hands that throw. */
u32 jack_boss_throw_bones[2] = {
#include "data_inc/D_L11_002C5D68.inc"
};

/* Frames of a bomb launch in the story and in a replay. */
f32 jack_boss_bomb_delays[2] = {
#include "data_inc/D_L11_002C5D70.inc"
};

VirtualEntry _vt$10BombLaunch[16] = {
#include "data_inc/_vt$10BombLaunch.inc"
};

VirtualEntry _vt$13MissileLaunch[16] = {
#include "data_inc/_vt$13MissileLaunch.inc"
};

VirtualEntry _vt$15JOAT_Reposition[16] = {
#include "data_inc/_vt$15JOAT_Reposition.inc"
};

VirtualEntry _vt$19ExpatGondolaContent[7] = {
#include "data_inc/_vt$19ExpatGondolaContent.inc"
};

VirtualEntry _vt$8HatThrow[16] = {
#include "data_inc/_vt$8HatThrow.inc"
};

VirtualEntry _vt$8Inactive[16] = {
#include "data_inc/_vt$8Inactive.inc"
};
