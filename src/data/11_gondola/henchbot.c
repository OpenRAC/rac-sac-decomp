s32 henchbot_dynamite_spark_system[2] = {
#include "data_inc/D_L11_00284928.inc"
};

/* Sparks at the end of the fuse. */
STREAK_SphereEmitter henchbot_dynamite_spark_emitter[1] = {
#include "data_inc/D_L11_00284930.inc"
};

/* Largest memory that a state of the state machine needs. */
s32 henchbot_jack_state_memory_size[1] = {0}; /* D_L11_0028494C */

MobyTypeAddress henchbot_jack_moby_type[1] = {0}; /* D_L11_00284950 */

/* Jack, around whom the henchbots land. */
u32 henchbot_jack_boss[1] = {0}; /* D_L11_00284954 */

char henchbot_dynamite_class_name[24] = {
#include "data_inc/D_L11_002C10F8.inc"
};

char henchbot_jack_class_name[16] = {
#include "data_inc/D_L11_002C1228.inc"
};

STREAK_ConfigSlot henchbot_dynamite_sparks[1] = {
#include "data_inc/D_L11_002C5648.inc"
};

/* Name hashes of the sounds. */
u32 henchbot_dynamite_sounds[2] = {
#include "data_inc/D_L11_002C5678.inc"
};

BasicMeleeConfig henchbot_jack_bite[1] = {
#include "data_inc/D_L11_002C5798.inc"
};

SpringParamsSlot henchbot_jack_bite_turn_spring[1] = {
#include "data_inc/D_L11_002C84B0.inc"
};

MobyTypeInfo HenchbotDynamite_typeInfo[1] = {
#include "data_inc/HenchbotDynamite_typeInfo.inc"
};

MobyTypeInfo HenchbotJack_typeInfo[1] = {
#include "data_inc/HenchbotJack_typeInfo.inc"
};

VirtualEntry _vt$14HenchbotLaunch[16] = {
#include "data_inc/_vt$14HenchbotLaunch.inc"
};

VirtualEntry _vt$17HenchbotJackDeath[16] = {
#include "data_inc/_vt$17HenchbotJackDeath.inc"
};

VirtualEntry _vt$19HenchbotJackContent[7] = {
#include "data_inc/_vt$19HenchbotJackContent.inc"
};

VirtualEntry _vt$22HenchbotGondolaContent[7] = {
#include "data_inc/_vt$22HenchbotGondolaContent.inc"
};
