char pork_bomb_help[16] = {
#include "data_inc/D_L03_002D21F8.inc"
};

char pork_bomb_mod_tasty_help[24] = {
#include "data_inc/D_L03_002D2208.inc"
};

char pork_bomb_mod_war_help[24] = {
#include "data_inc/D_L03_002D2220.inc"
};

VectorSlot pork_bomb_gun_muzzle_offset[1] = {0}; /* D_L03_002D7C28 */

VectorSlot pork_bomb_gun_first_person_offset[1] = {
#include "data_inc/D_L03_002D7C38.inc"
};

/* The ranges of the aim help. */
PLAYER_AutoAimConfigSlot pork_bomb_gun_auto_aim[1] = {
#include "data_inc/D_L03_002D7C48.inc"
};

MobyTypeInfo PorkBombGun_typeInfo[1] = {
#include "data_inc/PorkBombGun_typeInfo.inc"
};

f32 g_porkBombGun_bombGrav[2] = {
#include "data_inc/g_porkBombGun_bombGrav.inc"
};
