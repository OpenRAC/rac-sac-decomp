/* Memory of the state machine of Klunk. */
s32 klunk_states_size[1] = {0}; /* D_L30_0025D8AC */

MobyAddress klunk_moby[1] = {0}; /* D_L30_0025D8B4 */

s32 klunk_hit_spark_system[2] = {
#include "data_inc/D_L30_0025D8B8.inc"
};

SPARK_Config klunk_hit_spark_config[1] = {
#include "data_inc/D_L30_0025D8C0.inc"
};

SPARK_SphereSectionEmitter klunk_hit_spark_emitter[1] = {
#include "data_inc/D_L30_0025D8E8.inc"
};

GENPAR_ClankRocketBootConfigSlot klunk_rocket_flame_config[1] = {
#include "data_inc/D_L30_0025D910.inc"
};

GENPAR_ClankRocketBootConfig klunk_shadow_rocket_flame_config[1] = {
#include "data_inc/D_L30_0025D960.inc"
};

MobyTypeAddress klunk_gadgetbot_moby_type[1] = {0}; /* D_L30_0025D9B0 */

char klunk_class_name[8] = {
#include "data_inc/D_L30_00295A98.inc"
};

char klunk_victory_line[16] = {
#include "data_inc/D_L30_00295B08.inc"
};

char klunk_death_line[16] = {
#include "data_inc/D_L30_00295B18.inc"
};

char klunk_minor_damage_line[16] = {
#include "data_inc/D_L30_00295B28.inc"
};

char klunk_third_taunt_line[16] = {
#include "data_inc/D_L30_00295B38.inc"
};

char klunk_more_damage_line[16] = {
#include "data_inc/D_L30_00295B48.inc"
};

char klunk_fourth_taunt_line[16] = {
#include "data_inc/D_L30_00295B58.inc"
};

char klunk_near_death_line[16] = {
#include "data_inc/D_L30_00295B68.inc"
};

char klunk_gadgetbot_class_name[16] = {
#include "data_inc/D_L30_00295BA8.inc"
};

char klunk_gadgetbot_attack_class_name[24] = {
#include "data_inc/D_L30_00295C20.inc"
};

char klunk_pvars_name[16] = {
#include "data_inc/D_L30_002984F0.inc"
};

char klunk_gadgetbot_pvars_name[24] = {
#include "data_inc/D_L30_00298518.inc"
};

/* Shift of the flames along the axis of the jet. */
f32 klunk_gadgetbot_flame_offset[2] = {
#include "data_inc/D_L30_00298C50.inc"
};

VectorSlot klunk_gadgetbot_flame_direction[1] = {
#include "data_inc/D_L30_00298C58.inc"
};

FireCardConfigSlot klunk_gadgetbot_fire_card[1] = {
#include "data_inc/D_L30_00298C68.inc"
};

Vec3 klunk_gadgetbot_places[4] = {
#include "data_inc/D_L30_00298CA0.inc"
};

/* Name hashes of the sounds. */
u32 klunk_gadgetbot_attack_sounds[4] = {
#include "data_inc/D_L30_00298CD0.inc"
};

ClankRocketConfig klunk_rockets[1] = {
#include "data_inc/D_L30_0029CE38.inc"
};

ClankRocketConfig klunk_shadow_rockets[1] = {
#include "data_inc/D_L30_0029CE58.inc"
};

DUST_Config klunk_rocket_dust_config[1] = {
#include "data_inc/D_L30_0029CFE8.inc"
};

SmokeConfig klunk_rocket_smoke_config[1] = {
#include "data_inc/D_L30_0029D020.inc"
};

MobyTypeInfo KlunkGadgetbotAttack_typeInfo[1] = {
#include "data_inc/KlunkGadgetbotAttack_typeInfo.inc"
};

MobyTypeInfo KlunkGadgetbot_typeInfo[1] = {
#include "data_inc/KlunkGadgetbot_typeInfo.inc"
};

MobyTypeInfo Klunk_typeInfo[1] = {
#include "data_inc/Klunk_typeInfo.inc"
};

VirtualEntry _vt$19KlunkKingpinContent[7] = {
#include "data_inc/_vt$19KlunkKingpinContent.inc"
};

VirtualEntry _vt$24KlunkShodowAttackRockets[6] = {
#include "data_inc/_vt$24KlunkShodowAttackRockets.inc"
};
