/* Pause between attacks by difficulty. */
f32 sensor_dog_attack_delays[4] = {
#include "data_inc/D_L01_002ADC38.inc"
};

JumpDownConfig sensor_dog_jump_down[1] = {
#include "data_inc/D_L01_002ADC48.inc"
};

VirtualEntry _vt$19SensorDogState_Idle[16] = {
#include "data_inc/_vt$19SensorDogState_Idle.inc"
};

VirtualEntry _vt$20SensorDogState_Chase[16] = {
#include "data_inc/_vt$20SensorDogState_Chase.inc"
};

VirtualEntry _vt$20SensorDogState_Death[16] = {
#include "data_inc/_vt$20SensorDogState_Death.inc"
};

VirtualEntry _vt$20SensorDogState_Intro[16] = {
#include "data_inc/_vt$20SensorDogState_Intro.inc"
};

VirtualEntry _vt$20SensorDogState_Lunge[16] = {
#include "data_inc/_vt$20SensorDogState_Lunge.inc"
};

VirtualEntry _vt$21SensorDogState_Attack[16] = {
#include "data_inc/_vt$21SensorDogState_Attack.inc"
};

VirtualEntry _vt$21SensorDogState_GetHit[16] = {
#include "data_inc/_vt$21SensorDogState_GetHit.inc"
};

VirtualEntry _vt$22SensorDogState_Correct[16] = {
#include "data_inc/_vt$22SensorDogState_Correct.inc"
};

VirtualEntry _vt$23SensorDogState_JumpDown[16] = {
#include "data_inc/_vt$23SensorDogState_JumpDown.inc"
};
