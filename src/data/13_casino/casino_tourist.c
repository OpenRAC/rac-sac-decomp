MobyTypeInfo CasinoTourist_typeInfo[1] = {
#include "data_inc/CasinoTourist_typeInfo.inc"
};

/* Bytes that the states of a tourist keep between two frames. */
s32 casino_tourist_state_data_size[1] = {0}; /* D_L13_0025E330 */

char casino_tourist_class_name[16] = {
#include "data_inc/D_L13_00299130.inc"
};

char casino_tourist_pvars_name[24] = {
#include "data_inc/D_L13_0029CA00.inc"
};

BasicNavigateToPointConfig casino_tourist_panic_run[1] = {
#include "data_inc/D_L13_0029CC30.inc"
};

BasicNavigateToPointConfig casino_tourist_walk_back[1] = {
#include "data_inc/D_L13_0029CC40.inc"
};

StateAnimation casino_tourist_turn_animation[1] = {
#include "data_inc/D_L13_0029CC50.inc"
};

StateAnimation casino_tourist_first_animation[1] = {0}; /* D_L13_0029CC58 */

/* Animation that often follows the first one. */
StateAnimation casino_tourist_likely_animation[1] = {
#include "data_inc/D_L13_0029CC60.inc"
};

StateAnimation casino_tourist_second_animation[1] = {
#include "data_inc/D_L13_0029CC68.inc"
};

/* Animation that rarely follows. */
StateAnimation casino_tourist_rare_animation[1] = {
#include "data_inc/D_L13_0029CC70.inc"
};

StateAnimation casino_tourist_card_animation[1] = {
#include "data_inc/D_L13_0029CC78.inc"
};

StateAnimation casino_tourist_surprise_animation[1] = {
#include "data_inc/D_L13_0029CC80.inc"
};

NavigateParams casino_tourist_walk_navigation[1] = {
#include "data_inc/D_L13_002A0198.inc"
};

NavigateParams casino_tourist_run_navigation[1] = {
#include "data_inc/D_L13_002A01C8.inc"
};
