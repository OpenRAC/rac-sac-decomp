MobyTypeAddress dance_guest_moby_type[1] = {0}; /* D_L07_0025B0DC */

s32 dance_light_shard_first_system[1] = {
#include "data_inc/D_L07_0025B0E0.inc"
};

s32 dance_light_shard_second_system[1] = {
#include "data_inc/D_L07_0025B0E4.inc"
};

GENPAR_UVColorRotVelGravConfig dance_light_shard_config[1] = {
#include "data_inc/D_L07_0025B0E8.inc"
};

s32 dance_sniper_laser_system[1] = {
#include "data_inc/D_L07_0025B158.inc"
};

f32 dance_sniper_aim_height[1] = {
#include "data_inc/D_L07_0025B15C.inc"
};

s32 dance_sniper_laser_flash_system[2] = {
#include "data_inc/D_L07_0025B160.inc"
};

FLASH_EmitterConfig dance_sniper_laser_flash_config[1] = {
#include "data_inc/D_L07_0025B168.inc"
};

char dance_acid_event_class_name[16] = {
#include "data_inc/D_L07_002951B8.inc"
};

char dance_cupid_event_class_name[16] = {
#include "data_inc/D_L07_00295340.inc"
};

char dance_electric_event_class_name[24] = {
#include "data_inc/D_L07_002953B8.inc"
};

char dance_guest_class_name[16] = {
#include "data_inc/D_L07_002954B0.inc"
};

char dance_light_shard_class_name[16] = {
#include "data_inc/D_L07_002955A0.inc"
};

char dance_piano_event_class_name[16] = {
#include "data_inc/D_L07_00295618.inc"
};

char dance_picture_event_class_name[24] = {
#include "data_inc/D_L07_00295690.inc"
};

char dance_sniper_class_name[16] = {
#include "data_inc/D_L07_00295878.inc"
};

char dance_sniper_event_class_name[24] = {
#include "data_inc/D_L07_002958F0.inc"
};

char dance_sniper_laser_class_name[24] = {
#include "data_inc/D_L07_00295970.inc"
};

/* The acid event takes it too. */
SectionInput dance_plant_event_input[1] = {
#include "data_inc/D_L07_00297B90.inc"
};

SectionInput dance_picture_event_input[1] = {
#include "data_inc/D_L07_00297BA0.inc"
};

SectionInput dance_cupid_event_input[1] = {
#include "data_inc/D_L07_00297BB8.inc"
};

SectionInput dance_piano_event_input[1] = {
#include "data_inc/D_L07_00297BC0.inc"
};

SectionInput dance_electric_event_input[1] = {
#include "data_inc/D_L07_00297BC8.inc"
};

SectionInput dance_sniper_event_input[1] = {
#include "data_inc/D_L07_00297BD8.inc"
};

char dance_acid_event_pvars_name[24] = {
#include "data_inc/D_L07_00298C60.inc"
};

char dance_guest_pvars_name[16] = {
#include "data_inc/D_L07_00298CB8.inc"
};

TimedButtonControllerSectionSlot dance_acid_event_section[1] = {
#include "data_inc/D_L07_00298CC8.inc"
};

char dance_cupid_event_pvars_name[24] = {
#include "data_inc/D_L07_00298D80.inc"
};

TimedButtonControllerSectionSlot dance_cupid_event_section[1] = {
#include "data_inc/D_L07_00298D98.inc"
};

char dance_electric_event_pvars_name[24] = {
#include "data_inc/D_L07_00298DB8.inc"
};

TimedButtonControllerSectionSlot dance_electric_event_section[1] = {
#include "data_inc/D_L07_00298DD0.inc"
};

MobyShockedConfig dance_electric_event_shocked_config[1] = {
#include "data_inc/D_L07_00298DF0.inc"
};

/* Draw flags of each variant of a guest. */
u32 dance_guest_draw_flags[4] = {
#include "data_inc/D_L07_00298EB8.inc"
};

char dance_piano_event_pvars_name[24] = {
#include "data_inc/D_L07_00298F20.inc"
};

TimedButtonControllerSectionSlot dance_piano_event_section[1] = {
#include "data_inc/D_L07_00298F48.inc"
};

char dance_picture_event_pvars_name[24] = {
#include "data_inc/D_L07_00298F68.inc"
};

TimedButtonControllerSectionSlot dance_picture_event_section[1] = {
#include "data_inc/D_L07_00298F98.inc"
};

char dance_sniper_pvars_name[24] = {
#include "data_inc/D_L07_00299170.inc"
};

char dance_sniper_laser_pvars_name[24] = {
#include "data_inc/D_L07_00299188.inc"
};

/* Time between two shots. */
FloatRange dance_sniper_shot_time_range[1] = {
#include "data_inc/D_L07_002991A0.inc"
};

DustyLaserConfig dance_sniper_laser_config[1] = {
#include "data_inc/D_L07_002991A8.inc"
};

char dance_sniper_event_pvars_name[24] = {
#include "data_inc/D_L07_002991D0.inc"
};

TimedButtonControllerSectionSlot dance_sniper_event_section[1] = {
#include "data_inc/D_L07_002991E8.inc"
};

/* Coefficients of the cubic that gives the size along the laser. */
Vec4 dance_sniper_laser_size_curve[1] = {
#include "data_inc/D_L07_00299208.inc"
};

u32 dance_acid_event_animations[2] = {
#include "data_inc/D_L07_0029BAF8.inc"
};

u32 dance_cupid_event_animations[2] = {
#include "data_inc/D_L07_0029BB10.inc"
};

u32 dance_electric_event_animations[2] = {
#include "data_inc/D_L07_0029BB18.inc"
};

u32 dance_piano_event_animations[2] = {
#include "data_inc/D_L07_0029BB30.inc"
};

u32 dance_picture_event_animations[2] = {
#include "data_inc/D_L07_0029BB38.inc"
};

u32 dance_sniper_event_animations[2] = {
#include "data_inc/D_L07_0029BB50.inc"
};

MobyTypeInfo DanceAcidEvent_typeInfo[1] = {
#include "data_inc/DanceAcidEvent_typeInfo.inc"
};

MobyTypeInfo DanceCupidEvent_typeInfo[1] = {
#include "data_inc/DanceCupidEvent_typeInfo.inc"
};

MobyTypeInfo DanceElectricEvent_typeInfo[1] = {
#include "data_inc/DanceElectricEvent_typeInfo.inc"
};

MobyTypeInfo DanceGuest_typeInfo[1] = {
#include "data_inc/DanceGuest_typeInfo.inc"
};

MobyTypeInfo DanceLightShard_typeInfo[1] = {
#include "data_inc/DanceLightShard_typeInfo.inc"
};

MobyTypeInfo DancePianoEvent_typeInfo[1] = {
#include "data_inc/DancePianoEvent_typeInfo.inc"
};

MobyTypeInfo DancePictureEvent_typeInfo[1] = {
#include "data_inc/DancePictureEvent_typeInfo.inc"
};

MobyTypeInfo DanceSniperEvent_typeInfo[1] = {
#include "data_inc/DanceSniperEvent_typeInfo.inc"
};

MobyTypeInfo DanceSniperLaser_typeInfo[1] = {
#include "data_inc/DanceSniperLaser_typeInfo.inc"
};

MobyTypeInfo DanceSniper_typeInfo[1] = {
#include "data_inc/DanceSniper_typeInfo.inc"
};
