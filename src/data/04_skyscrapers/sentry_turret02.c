/* The largest data of a state. */
s32 sentry_turret02_state_data_size[1] = {0}; /* D_L04_0028AC3C */

char sentry_turret02_class_name[16] = {
#include "data_inc/D_L04_002C9C08.inc"
};

char sentry_turret02_pvars_name[24] = {
#include "data_inc/D_L04_002CD048.inc"
};

/* Place of the turret from which the first shot starts. */
VectorSlot sentry_turret02_first_muzzle[1] = {
#include "data_inc/D_L04_002CE650.inc"
};

/* Place of the turret from which the second shot starts. */
VectorSlot sentry_turret02_second_muzzle[1] = {
#include "data_inc/D_L04_002CE660.inc"
};

BasicFireProjectileConfig sentry_turret02_fire[1] = {
#include "data_inc/D_L04_002CE670.inc"
};

BasicPlayAnimConfig sentry_turret02_wait[1] = {
#include "data_inc/D_L04_002CE688.inc"
};

BasicPlayAnimConfig sentry_turret02_open[1] = {
#include "data_inc/D_L04_002CE6A0.inc"
};

/* Spring of the angle at which the turret tilts. */
SpringParamsSlot sentry_turret02_tilt_spring[1] = {
#include "data_inc/D_L04_002CE6B8.inc"
};

RewardInfo sentry_turret02_reward_info[1] = {
#include "data_inc/D_L04_002CE6C8.inc"
};

/* Animation times of the shots. */
f32 sentry_turret02_shot_times[2] = {
#include "data_inc/D_L04_002CFC10.inc"
};

MobyTypeInfo SentryTurret02_typeInfo[1] = {
#include "data_inc/SentryTurret02_typeInfo.inc"
};
