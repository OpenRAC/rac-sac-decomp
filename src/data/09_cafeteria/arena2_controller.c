MobyTypeInfo Arena2Controller_typeInfo[1] = {
#include "data_inc/Arena2Controller_typeInfo.inc"
};

u8 arena2_mega_sludge_round[1] = {0}; /* D_L09_00292BB0 */

u8 arena2_eat_meat_round[7] = {0}; /* D_L09_00292BB1 */

/* Siphon for each color of the liquid. */
ArenaCartSiphonConfigs arena2_cart_siphons[1] = {
#include "data_inc/D_L09_00292BB8.inc"
};

/* Siphon of a cart with knives. */
ArenaCartSiphonConfig arena2_knife_cart_siphon[1] = {
#include "data_inc/D_L09_00292BE0.inc"
};

char arena2_controller_class_name[24] = {
#include "data_inc/D_L09_002CDA00.inc"
};

/* Jump table of a switch. */
u32 switch_arena2_controller_update[10] = {
#include "data_inc/D_L09_002CDA80.inc"
};

char arena2_controller_pvars_name[24] = {
#include "data_inc/D_L09_002D2138.inc"
};

/* Color of the liquid by the number of the cart. */
s32 arena2_cart_colors[8] = {
#include "data_inc/D_L09_002D21E0.inc"
};
