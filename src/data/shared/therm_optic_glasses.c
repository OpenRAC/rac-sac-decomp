s32 therm_optic_first_texture[1] = {0}; /* D_L01_0026CAD8 */

s32 therm_optic_second_texture[1] = {0}; /* D_L01_0026CADC */

u32 therm_optic_description_text[1] = {0}; /* D_L01_0026CAE0 */

u32 therm_optic_title_text[1] = {0}; /* D_L01_0026CAE4 */

/* Color that covers the screen. */
u32 therm_optic_tint_color[1] = {
#include "data_inc/D_L01_0026CAE8.inc"
};

MobyAddress therm_optic_first_target[1] = {0}; /* D_L01_0026CAEC */

MobyAddress therm_optic_targets_end[SIZE_therm_optic_targets_end] = {0}; /* D_L01_0026CAF0 */

char therm_optic_glasses_class_name[24] = {
#include "data_inc/D_L01_002A9C50.inc"
};

char thermoptic_captured_all_hint[16] = {
#include "data_inc/D_L01_002A9CD0.inc"
};

char thermoptic_captured_level_hint[24] = {
#include "data_inc/D_L01_002A9CE0.inc"
};

char thermoptic_hidden_world_hint[16] = {
#include "data_inc/D_L01_002A9CF8.inc"
};

char thermoptic_read_hint[24] = {
#include "data_inc/D_L01_002A9D08.inc"
};

char thermoptic_number_format[8] = {
#include "data_inc/D_L01_002A9D20.inc"
};

char object_number_format[8] = {
#include "data_inc/D_L01_002A9D28.inc"
};

char thermoptic_minutes_format[8] = {
#include "data_inc/D_L01_002A9D30.inc"
};

char thermoptic_seconds_format[8] = {
#include "data_inc/D_L01_002A9D38.inc"
};

/* Origin of the glance in the frame of the glasses. */
Vec4 therm_optic_glasses_eye_offset[1] = {
#include "data_inc/D_L01_002ADEB0.inc"
};

/* Place of the gadget in the first person view. */
VectorSlot therm_optic_glasses_first_person_offset[1] = {0}; /* D_L01_002ADEC0 */

/* Colors of the copies of a tile that slide together. */
u32 therm_optic_glasses_decoding_tints[4] = {
#include "data_inc/D_L01_002ADED0.inc"
};

u32 therm_optic_glasses_sounds[8] = {
#include "data_inc/D_L01_002ADEE0.inc"
};

/* Text numbers of the blinking message. */
s32 therm_optic_glasses_messages[8] = {
#include "data_inc/D_L01_002ADF00.inc"
};

MobyTypeInfo ThermOpticGlasses_typeInfo[1] = {
#include "data_inc/ThermOpticGlasses_typeInfo.inc"
};
