/* Seconds for which the camera still turns to the target while the car is driven. */
f32 mine_car_camera_timer[1] = {
#include "data_inc/D_L20_00206D68.inc"
};

char lvl07_head_manager_class_name[24] = {
#include "data_inc/D_L20_0023CF58.inc"
};

char lvl07_head_manager_pvars_name[24] = {
#include "data_inc/D_L20_0023E518.inc"
};

char mine_car_pvars_name[16] = {
#include "data_inc/D_L20_0023EBA8.inc"
};

/* Place of the wheel on the car. */
VectorSlot mine_car_wheel_offset[1] = {
#include "data_inc/D_L20_0023EBB8.inc"
};

/* Places of the front and the back switch on the car. */
Vec3 mine_car_switch_offsets[2] = {
#include "data_inc/D_L20_0023EBC8.inc"
};

/* Places of the front and the back lever on the car. */
Vec3 mine_car_lever_offsets[2] = {
#include "data_inc/D_L20_0023EBE0.inc"
};

/* Turn of the car towards the next point of its path. */
SpringParamsSlot mine_car_turn_spring[1] = {
#include "data_inc/D_L20_0023EBF8.inc"
};

MobyTypeInfo Lvl07HeadManager_typeInfo[1] = {
#include "data_inc/Lvl07HeadManager_typeInfo.inc"
};

MobyTypeInfo MineCar_typeInfo[1] = {
#include "data_inc/MineCar_typeInfo.inc"
};
