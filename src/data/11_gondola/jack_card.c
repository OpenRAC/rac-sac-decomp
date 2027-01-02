/* Frame of six in which the next card tests for hits. */
s32 jack_card_next_frame[1] = {0}; /* D_L11_00284D7C */

/* Whether the cards are still to be moved in this frame. */
u8 jack_card_update_pending[4] = {
#include "data_inc/D_L11_00284D80.inc"
};

/* Particle system of the cards that stick where they hit. */
s32 jack_card_static_system[1] = {
#include "data_inc/D_L11_00284D84.inc"
};

/* Jack, whom the cards pass through. */
MobyAddress jack_card_boss[1] = {0}; /* D_L11_00284D88 */

f32 jack_card_damage[1] = {
#include "data_inc/D_L11_00284D8C.inc"
};

MobyFormSlot jack_card_form[1] = {
#include "data_inc/D_L11_00284DC0.inc"
};

char jack_card_class_name[16] = {
#include "data_inc/D_L11_002C17E8.inc"
};

char jack_hit_player_line[24] = {
#include "data_inc/D_L11_002C1860.inc"
};

MobyTypeInfo JackCard_typeInfo[1] = {
#include "data_inc/JackCard_typeInfo.inc"
};
