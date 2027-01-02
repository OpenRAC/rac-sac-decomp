MobyTypeInfo BlasterShot_typeInfo[1] = {
#include "data_inc/BlasterShot_typeInfo.inc"
};

s32 blaster_shot_streak_system[1] = {
#include "data_inc/D_L03_00295268.inc"
};

s32 blaster_shot_spark_system[1] = {
#include "data_inc/D_L03_0029526C.inc"
};

s32 blaster_shot_flash_system[1] = {
#include "data_inc/D_L03_00295270.inc"
};

u32 D_L03_00295274[1] = {0}; /* D_L03_00295274 */

SPARK_Config blaster_shot_sparks[1] = {
#include "data_inc/D_L03_002952A8.inc"
};

SPARK_Config blaster_shot_ring_sparks[1] = {
#include "data_inc/D_L03_002952D0.inc"
};

char blaster_shot_class_name[16] = {
#include "data_inc/D_L03_002D0DA0.inc"
};

/* Name hashes of the sounds. */
u32 blaster_shot_sounds[2] = {
#include "data_inc/D_L03_002D6610.inc"
};

/* The ranges that a shot uses to follow a target. */
PLAYER_AutoAimConfigSlot blaster_shot_auto_aim[1] = {
#include "data_inc/D_L03_002D6618.inc"
};

/* One for each weapon level. */
BlasterShotLook blaster_shot_looks[8] = {
#include "data_inc/D_L03_002D6638.inc"
};

/* How much shorter than the range the aim looks for a target. */
f32 g_blasterShot_lockOnFudge[1] = {
#include "data_inc/g_blasterShot_lockOnFudge.inc"
};

f32 g_blasterShot_range[1] = {
#include "data_inc/g_blasterShot_range.inc"
};

STREAK_ConfigSlot g_blasterShot_streak_conf[1] = {
#include "data_inc/g_blasterShot_streak_conf.inc"
};
