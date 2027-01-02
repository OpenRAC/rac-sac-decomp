char tim2_broken_file_id_format[56] = {
#include "data_inc/D_L01_002C2158.inc"
};

char tim2_broken_version_text[40] = {
#include "data_inc/D_L01_002C2190.inc"
};

char tim2_illegal_picture_format[56] = {
#include "data_inc/D_L01_002C21B8.inc"
};

/* Jump table of a switch. */
u32 switch_tim2_get_mip_map_picture_size[6] = {
#include "data_inc/D_L01_002C21F0.inc"
};

/* Size of the mipmap header by number of levels. */
s8 tim2_mipmap_header_sizes[8] = {
#include "data_inc/D_L01_002C2208.inc"
};

/* Distance from the picture header to the user data by number of levels. */
s8 tim2_user_space_offsets[16] = {
#include "data_inc/D_L01_002C2210.inc"
};

/* Jump table of a switch. */
u32 switch_tim2_get_texel[8] = {
#include "data_inc/D_L01_002C2220.inc"
};

/* Jump table of a switch. */
u32 switch_tim2_set_texel[8] = {
#include "data_inc/D_L01_002C2240.inc"
};

/* Jump table of a switch. */
u32 switch_tim2_get_texture_color[6] = {
#include "data_inc/D_L01_002C2260.inc"
};

/* Pixel format of the graphics chip by image type. */
s32 tim2_pixel_formats[6] = {
#include "data_inc/D_L01_002C2278.inc"
};

char tim2_illegal_clut_format[56] = {
#include "data_inc/D_L01_002C2290.inc"
};

char tim2_illegal_pixel_format_text[24] = {
#include "data_inc/D_L01_002C22C8.inc"
};

char tim2_file_create_failure_text[32] = {
#include "data_inc/D_L01_002C22E0.inc"
};
