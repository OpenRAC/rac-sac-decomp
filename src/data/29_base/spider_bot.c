/* Memory of the state machine of a spider bot. */
s32 spider_bot_states_size[2] = {0}; /* D_L29_0027F6E8 */

char spider_bot_class_name[16] = {
#include "data_inc/D_L29_002BD7B8.inc"
};

char spider_bot_pvars_name[16] = {
#include "data_inc/D_L29_002BEB20.inc"
};

Alert_Config spider_bot_alert[1] = {
#include "data_inc/D_L29_002C1E40.inc"
};

ReallyBasicGetHitConfig spider_bot_get_hit[1] = {
#include "data_inc/D_L29_002C1E70.inc"
};

StateAnimation spider_bot_idle[1] = {0}; /* D_L29_002C1E80 */

StateAnimation spider_bot_death[1] = {
#include "data_inc/D_L29_002C1E88.inc"
};

FireProjectileWithTurnConfig spider_bot_fire[1] = {
#include "data_inc/D_L29_002C1E90.inc"
};

FireProjectileWithTurnParams spider_bot_fire_limits[1] = {
#include "data_inc/D_L29_002C1EE0.inc"
};

HypnotizedConfig spider_bot_hypnotized[1] = {
#include "data_inc/D_L29_002C1F00.inc"
};

/* Name hashes of the sounds. */
u32 spider_bot_sounds[4] = {
#include "data_inc/D_L29_002C1F18.inc"
};

f32 spider_bot_shot_times[2] = {
#include "data_inc/D_L29_002C3510.inc"
};

MobyTypeInfo SpiderBot_typeInfo[1] = {
#include "data_inc/SpiderBot_typeInfo.inc"
};

VirtualEntry _vt$14SpiderBot_Idle[16] = {
#include "data_inc/_vt$14SpiderBot_Idle.inc"
};

VirtualEntry _vt$15SpiderBot_Death[16] = {
#include "data_inc/_vt$15SpiderBot_Death.inc"
};

VirtualEntry _vt$18SpiderBot_FireShot[20] = {
#include "data_inc/_vt$18SpiderBot_FireShot.inc"
};

ForceRopeConfig g_spiderBotForceRopeConfig[1] = {
#include "data_inc/g_spiderBotForceRopeConfig.inc"
};
