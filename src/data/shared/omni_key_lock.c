/* A lock can be used although enemies follow the player. */
u8 omni_key_lock_allowed_in_alert[SIZE_omni_key_lock_allowed_in_alert] = {0}; /* D_L04_0028AAC8 */

u32 D_L04_002C96F8[2] = {0}; /* D_L04_002C96F8 */

/* Jump table of a switch. */
u32 switch_omni_key_lock_update[8] = {
#include "data_inc/D_L04_002C9700.inc"
};

/* Jump table of a switch. */
u32 switch_omni_key_lock_change_state[6] = {
#include "data_inc/D_L04_002C9720.inc"
};

char omni_key_lock_pvars_name[24] = {
#include "data_inc/D_L04_002CDF88.inc"
};

/* Where the player stands to use a lock. */
Vec4 omni_key_lock_player_offset[1] = {
#include "data_inc/D_L04_002CDFA0.inc"
};

/* Name hashes of the sounds. */
u32 omni_key_lock_sounds[2] = {
#include "data_inc/D_L04_002CDFB0.inc"
};

MobyTypeInfo OmniKeyLock_typeInfo[1] = {
#include "data_inc/OmniKeyLock_typeInfo.inc"
};
