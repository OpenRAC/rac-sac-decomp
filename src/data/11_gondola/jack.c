f32 jack_bomb_damage[1] = {
#include "data_inc/D_L11_00284D74.inc"
};

/* Jack, in whose arena the bombs land. */
MobyAddress jack_bomb_boss[1] = {0}; /* D_L11_00284D78 */

MobyCollPrim jack_card_collision_shape[1] = {
#include "data_inc/D_L11_00284D90.inc"
};

MobyCollPrims jack_card_collision[1] = {
#include "data_inc/D_L11_00284DB8.inc"
};

s32 jack_boss_spark_system[1] = {
#include "data_inc/D_L11_00284EA8.inc"
};

char jack_bomb_class_name[16] = {
#include "data_inc/D_L11_002C1750.inc"
};

/* Jump table of a switch. */
u32 switch_jack_bomb_update[5] = {
#include "data_inc/D_L11_002C17D0.inc"
};

char jack_boss_death_line[16] = {
#include "data_inc/D_L11_002C1AF8.inc"
};

/* Name hashes of the sounds. */
u32 jack_bomb_sounds[4] = {
#include "data_inc/D_L11_002C5A08.inc"
};

/* Places of the two lights of a lit bomb. */
Vec3 jack_bomb_light_offsets[2] = {
#include "data_inc/D_L11_002C5A18.inc"
};

SPARK_Config jack_boss_death_sparks[1] = {
#include "data_inc/D_L11_002C5D08.inc"
};

MobyTypeInfoSlot JackBomb_typeInfo[1] = {
#include "data_inc/JackBomb_typeInfo.inc"
};

VirtualEntry _vt$10JackGetHit[17] = {
#include "data_inc/_vt$10JackGetHit.inc"
};

VirtualEntry _vt$16JackHenchbotIdle[16] = {
#include "data_inc/_vt$16JackHenchbotIdle.inc"
};

VirtualEntry _vt$18JackHenchbotLaunch[16] = {
#include "data_inc/_vt$18JackHenchbotLaunch.inc"
};

VirtualEntry _vt$22JackOfAllTradesContent[7] = {
#include "data_inc/_vt$22JackOfAllTradesContent.inc"
};

VirtualEntry _vt$8JackIdle[16] = {
#include "data_inc/_vt$8JackIdle.inc"
};

VirtualEntry _vt$9JackDeath[17] = {
#include "data_inc/_vt$9JackDeath.inc"
};
