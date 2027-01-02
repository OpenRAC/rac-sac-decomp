MobyTypeAddress opera_controller_moby_type[1] = {0}; /* D_L18_00214200 */

s32 opera_current_verse[1] = {
#include "data_inc/D_L18_00214204.inc"
};

/* Address of the playing stream of the first music of a verse. */
DataAddress opera_intro_stream[1] = {0}; /* D_L18_00214208 */

/* Address of the playing stream of the second music of a verse. */
DataAddress opera_loop_stream[1] = {0}; /* D_L18_0021420C */

char opera_controller_class_name[16] = {
#include "data_inc/D_L18_0024AB50.inc"
};

/* Function signature that names the list of geometry instances. */
char opera_geometry_list_signature[96] = {
#include "data_inc/D_L18_0024ABC8.inc"
};

/* Jump table of a switch. */
u32 switch_opera_controller_update_music[8] = {
#include "data_inc/D_L18_0024AC30.inc"
};

char opera_controller_pvars_name[24] = {
#include "data_inc/D_L18_0024C5C8.inc"
};

f32 opera_light_turn_speeds[4] = {
#include "data_inc/D_L18_0024CB20.inc"
};

f32 opera_light_sizes[4] = {
#include "data_inc/D_L18_0024CB30.inc"
};

/* Swing of each of the two beams of a light. */
f32 opera_light_beam_swings[2] = {
#include "data_inc/D_L18_0024CB40.inc"
};

ThreeVectors opera_light_positions[1] = {
#include "data_inc/D_L18_0024CB48.inc"
};

char opera_first_verse_music[32] = {
#include "data_inc/D_L18_0024CB70.inc"
};

char opera_outro_music[24] = {
#include "data_inc/D_L18_0024CB90.inc"
};

char opera_second_verse_music[16] = {
#include "data_inc/D_L18_0024CBA8.inc"
};

char opera_third_verse_music[16] = {
#include "data_inc/D_L18_0024CBB8.inc"
};

char opera_fourth_verse_music[16] = {
#include "data_inc/D_L18_0024CBC8.inc"
};

char opera_fifth_verse_music[16] = {
#include "data_inc/D_L18_0024CBD8.inc"
};

/* Stage group, music and functions of each verse of the opera. */
OperaVerse opera_verses[5] = {
#include "data_inc/D_L18_0024CBE8.inc"
};

MobyTypeInfo OperaController_typeInfo[1] = {
#include "data_inc/OperaController_typeInfo.inc"
};
