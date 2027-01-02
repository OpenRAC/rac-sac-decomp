/* Shows the spheres of the collision test. */
u8 draw_collision_spheres[4] = {0}; /* D_L01_0024EBAC */

char draw_not_coded_format[32] = {
#include "data_inc/D_L01_002961A8.inc"
};

char draw_material_source_path[40] = {
#include "data_inc/D_L01_002981F0.inc"
};

char align_vertex_format_source_text[48] = {
#include "data_inc/D_L01_00298218.inc"
};

char align_vertex_size_source_text[40] = {
#include "data_inc/D_L01_00298248.inc"
};

char align_vertex_end_source_text[40] = {
#include "data_inc/D_L01_00298270.inc"
};

char draw_vertices_source_text[128] = {
#include "data_inc/D_L01_00298298.inc"
};

Vec2 quarter_card_uv_scale[1] = {
#include "data_inc/D_L01_00298318.inc"
};

/* Bytes of a vertex by vertex format. */
u32 vertex_format_sizes[10] = {
#include "data_inc/D_L01_0029C918.inc"
};

/* Alignment of a vertex by vertex format. */
u32 vertex_format_alignments[10] = {
#include "data_inc/D_L01_0029C940.inc"
};

u8 g_draw_testNoVertMemAvailable[1] = {
#include "data_inc/g_draw_testNoVertMemAvailable.inc"
};
