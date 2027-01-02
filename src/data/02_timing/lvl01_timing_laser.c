/* Every laser starts again when its own count differs. */
u8 lvl01_laser_reset_count[1] = {0}; /* D_L02_0021212C */

u8 lvl01_lasers_paused[1] = {0}; /* D_L02_0021212D */

/* Whether the camera is in the half of the room with the lasers. */
u8 lvl01_camera_in_laser_half[2] = {
#include "data_inc/D_L02_0021212E.inc"
};

char lvl01_timing_laser_class_name[24] = {
#include "data_inc/D_L02_00248110.inc"
};

char lvl01_timing_laser_pvars_name[24] = {
#include "data_inc/D_L02_00249D20.inc"
};

SpringParamsSlot lvl01_laser_sweep_spring[1] = {
#include "data_inc/D_L02_00249E38.inc"
};

DustyLaserConfig lvl01_timing_laser[1] = {
#include "data_inc/D_L02_00249E48.inc"
};

MobyTypeInfo Lvl01TimingLaser_typeInfo[1] = {
#include "data_inc/Lvl01TimingLaser_typeInfo.inc"
};
