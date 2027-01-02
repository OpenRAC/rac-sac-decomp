s32 smoke_bomb_flash_system[1] = {
#include "data_inc/D_L01_0026C9D8.inc"
};

s32 smoke_bomb_smoke_system[1] = {
#include "data_inc/D_L01_0026C9DC.inc"
};

s32 smoke_bomb_streak_system[1] = {
#include "data_inc/D_L01_0026C9E0.inc"
};

/* Enemies that the current smoke has hurt. */
u32 smoke_bomb_damaged_count[1] = {0}; /* D_L01_0026C9E4 */

GENPAR_ClankSmokeGrenadeConfig smoke_bomb_smoke[1] = {
#include "data_inc/D_L01_0026C9E8.inc"
};

FLASH_EmitterConfig smoke_bomb_flash[1] = {
#include "data_inc/D_L01_0026CA38.inc"
};

char smoke_bomb_class_name[16] = {
#include "data_inc/D_L01_002A9760.inc"
};

STREAK_ConfigSlot smoke_bomb_streaks[1] = {
#include "data_inc/D_L01_002ADCD0.inc"
};

MobyTypeInfo SmokeBomb_typeInfo[1] = {
#include "data_inc/SmokeBomb_typeInfo.inc"
};
