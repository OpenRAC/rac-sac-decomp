/* Field name of the splines and of the platform chunk. */
char core_flags_field[8] = {
#include "data_inc/D_L01_002C69A8.inc"
};

char spline_name_field[8] = {
#include "data_inc/D_L01_002C6BB8.inc"
};

char spline_num_points_field[16] = {
#include "data_inc/D_L01_002C6BC0.inc"
};

char spline_position_field[16] = {
#include "data_inc/D_L01_002C6BD0.inc"
};

char spline_first_control_field[16] = {
#include "data_inc/D_L01_002C6BE0.inc"
};

char spline_second_control_field[12] = {
#include "data_inc/D_L01_002C6BF0.inc"
};

/* Largest float: the search starts with this distance. */
f32 spline_find_start_distance[1] = {
#include "data_inc/D_L01_002C6BFC.inc"
};

/* Source path and function texts that no code names. */
char ape_spline_source_texts[128] = {
#include "data_inc/D_L01_002C6C00.inc"
};

char spline_point_size_mismatch_text[80] = {
#include "data_inc/D_L01_002C6C80.inc"
};
