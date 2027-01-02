/* Memory of the state machine of a sensor dog. */
s32 sensor_dog_states_size[1] = {0}; /* D_L01_0026C7CC */

char sensor_dog_class_name[16] = {
#include "data_inc/D_L01_002A9568.inc"
};

char sensor_dog_hint[16] = {
#include "data_inc/D_L01_002A95E0.inc"
};

char sensor_dog_pvars_name[16] = {
#include "data_inc/D_L01_002AC420.inc"
};

Vec4 sensor_dog_left_glow_offset[1] = {
#include "data_inc/D_L01_002ADB88.inc"
};

Vec4 sensor_dog_middle_glow_offset[1] = {
#include "data_inc/D_L01_002ADB98.inc"
};

Vec4 sensor_dog_right_glow_offset[1] = {
#include "data_inc/D_L01_002ADBA8.inc"
};

HypnotizedConfig sensor_dog_hypnotized[1] = {
#include "data_inc/D_L01_002ADBB8.inc"
};

KnucklesKnockbackConfig sensor_dog_knuckles_knockback[1] = {
#include "data_inc/D_L01_002ADBD0.inc"
};

RewardInfo sensor_dog_reward_info[1] = {
#include "data_inc/D_L01_002ADBF8.inc"
};

TangleVineTrapConfig sensor_dog_vine_trap[1] = {
#include "data_inc/D_L01_002ADC08.inc"
};

/* Where a cuff link bomb sticks to the dog. */
CuffLinkBombConfig sensor_dog_cuff_link_bomb[1] = {
#include "data_inc/D_L01_002ADC10.inc"
};

u32 sensor_dog_sounds[2] = {
#include "data_inc/D_L01_002ADC30.inc"
};

/* Speed by strength of the hit. */
f32 sensor_dog_knockback_speeds[4] = {
#include "data_inc/D_L01_002AF1F0.inc"
};

/* Height by strength of the hit. */
f32 sensor_dog_knockback_heights[4] = {
#include "data_inc/D_L01_002AF200.inc"
};

MobyTypeInfo SensorDog_typeInfo[1] = {
#include "data_inc/SensorDog_typeInfo.inc"
};
