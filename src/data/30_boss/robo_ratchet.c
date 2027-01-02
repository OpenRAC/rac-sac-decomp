/* Memory of the state machine of the robot Ratchet. */
s32 robo_ratchet_states_size[1] = {0}; /* D_L30_0025DF3C */

FinalBossMovementConfig robo_ratchet_movement[1] = {
#include "data_inc/D_L30_0025DF40.inc"
};

char robo_ratchet_class_name[16] = {
#include "data_inc/D_L30_00296458.inc"
};

/* Time for which the health bar stays. */
f32 robo_ratchet_health_bar_time[2] = {
#include "data_inc/D_L30_002964D0.inc"
};

char robo_ratchet_pvars_name[24] = {
#include "data_inc/D_L30_002972B0.inc"
};

FinalBossCircleStrafeConfig robo_ratchet_circle_strafe[1] = {
#include "data_inc/D_L30_00299860.inc"
};

/* Name hashes of the sounds. */
u32 robo_ratchet_sounds[6] = {
#include "data_inc/D_L30_00299878.inc"
};

MobyTypeInfo RoboRatchet_typeInfo[1] = {
#include "data_inc/RoboRatchet_typeInfo.inc"
};
