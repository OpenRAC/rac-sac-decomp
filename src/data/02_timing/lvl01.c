/* The stream that the introduction plays. */
DataAddress lvl01_intro_song[1] = {0}; /* D_L02_002120B8 */

DataAddress lvl01_intro_song_argument[1] = {0}; /* D_L02_002120BC */

char lvl01_intro_class_name[16] = {
#include "data_inc/D_L02_00247B30.inc"
};

/* Jump table of a switch. */
u32 switch_lvl01_intro_update[8] = {
#include "data_inc/D_L02_00247BB0.inc"
};

char lvl01_timing04_class_name[16] = {
#include "data_inc/D_L02_00247D38.inc"
};

char lvl01_intro_pvars_name[16] = {
#include "data_inc/D_L02_002498F8.inc"
};

char lvl01_intro_song_name[8] = {
#include "data_inc/D_L02_00249948.inc"
};

char lvl01_timing04_pvars_name[24] = {
#include "data_inc/D_L02_00249AB8.inc"
};

/* Where the camera stands by section. */
f32 lvl01_timing_04_camera_depth[2] = {
#include "data_inc/D_L02_00249AD0.inc"
};

TimedButtonControllerSectionInfo lvl01_timing_04_sections[2] = {
#include "data_inc/D_L02_00249AD8.inc"
};

/* Which input sequence each section starts with. */
s32 lvl01_timing_04_first_sequence[2] = {
#include "data_inc/D_L02_00249B10.inc"
};

SpringParamsSlot lvl01_look_ahead_spring[1] = {
#include "data_inc/D_L02_00249CB0.inc"
};

u32 lvl01_timing_04_animations[2] = {
#include "data_inc/D_L02_0024B690.inc"
};

MobyTypeInfoSlot Lvl01Intro_typeInfo[1] = {
#include "data_inc/Lvl01Intro_typeInfo.inc"
};

MobyTypeInfo Lvl01Timing04_typeInfo[1] = {
#include "data_inc/Lvl01Timing04_typeInfo.inc"
};
