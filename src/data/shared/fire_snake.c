/* Jump table of a switch. */
u32 switch_fire_projectile_with_turn_change_substate[8] = {
#include "data_inc/D_L01_002AA490.inc"
};

/* Jump table of a switch. */
u32 switch_fire_projectile_with_turn_update[] = {
#include "data_inc/D_L01_002AA4B0.inc"
};

s32 fire_snake_line_system[1] = {
#include "data_inc/D_L03_00295A80.inc"
};

MobyTypeAddress fire_snake_moby_type[1] = {0}; /* D_L03_00295A84 */

char fire_snake_class_name[16] = {
#include "data_inc/D_L03_002D1938.inc"
};

/* The fire on a body that it hits. */
MobyFlameConfigSlot fire_snake_flame[1] = {
#include "data_inc/D_L03_002D6FD8.inc"
};

BendyLineParams fire_snake_line[1] = {
#include "data_inc/D_L03_002D6FF0.inc"
};

MobyTypeInfo FireSnake_typeInfo[1] = {
#include "data_inc/FireSnake_typeInfo.inc"
};

VirtualEntry _vt$17FireProjectileLOS[17] = {
#include "data_inc/_vt$17FireProjectileLOS.inc"
};

VirtualEntry _vt$22FireProjectileWithTurn[20] = {
#include "data_inc/_vt$22FireProjectileWithTurn.inc"
};
