s32 security_laser_scorch_system[1] = {
#include "data_inc/D_L01_0026CEF8.inc"
};

s32 security_laser_first_line_system[1] = {
#include "data_inc/D_L01_0026CEFC.inc"
};

s32 security_laser_second_line_system[1] = {
#include "data_inc/D_L01_0026CF00.inc"
};

s32 security_laser_dust_system[1] = {
#include "data_inc/D_L01_0026CF04.inc"
};

char security_laser_controller_class_name[24] = {
#include "data_inc/D_L01_002A92E8.inc"
};

char security_laser_static_class_name[24] = {
#include "data_inc/D_L01_002A9468.inc"
};

char security_laser_swinging_class_name[24] = {
#include "data_inc/D_L01_002A94E8.inc"
};

char security_laser_static_pvars_name[32] = {
#include "data_inc/D_L01_002ABF28.inc"
};

char security_laser_omni_pvars_name[24] = {
#include "data_inc/D_L01_002ABF48.inc"
};

char security_laser_swinging_pvars_name[32] = {
#include "data_inc/D_L01_002ABF60.inc"
};

char security_laser_controller_pvars_name[32] = {
#include "data_inc/D_L01_002AD9D0.inc"
};

/* Looks of the lasers by setting of the controller, each for its two modes. */
SecurityLaserParams security_laser_params[4] = {
#include "data_inc/D_L01_002AD9F0.inc"
};

u32 security_laser_sounds[2] = {
#include "data_inc/D_L01_002ADB80.inc"
};

RIBBON_LinearSettings security_laser_scorch_ribbon[1] = {
#include "data_inc/D_L01_002AEBD0.inc"
};

SecurityLaserEndBurstConfig G_securityLaserBeamDefaultBurstConfig[1] = {
#include "data_inc/G_securityLaserBeamDefaultBurstConfig.inc"
};

SecurityLaserBeamConfig G_securityLaserBeamDefaultConfig[1] = {
#include "data_inc/G_securityLaserBeamDefaultConfig.inc"
};

DustyLaserConfig G_securityLaserBeamDefaultDustyConfig[1] = {
#include "data_inc/G_securityLaserBeamDefaultDustyConfig.inc"
};

MobyTypeInfo SecurityLaserController_typeInfo[1] = {
#include "data_inc/SecurityLaserController_typeInfo.inc"
};

MobyTypeInfo SecurityLaserOmni_typeInfo[1] = {
#include "data_inc/SecurityLaserOmni_typeInfo.inc"
};

MobyTypeInfo SecurityLaserStatic_typeInfo[1] = {
#include "data_inc/SecurityLaserStatic_typeInfo.inc"
};

MobyTypeInfo SecurityLaserSwinging_typeInfo[1] = {
#include "data_inc/SecurityLaserSwinging_typeInfo.inc"
};
