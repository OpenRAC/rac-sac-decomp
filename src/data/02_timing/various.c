/* Number of the level whose world the module loads. */
s32 level01_timing_start_level[2] = {
#include "data_inc/D_L02_001F3E8C.inc"
};

/* Depth of everything that is drawn flat on the screen. */
f32 timing_draw_2d_depth[1] = {
#include "data_inc/D_L02_001FCF88.inc"
};

/* Vertex count that a request without the shared pool may reach. */
u32 level01_timing_draw_vertex_limit[1] = {
#include "data_inc/D_L02_001FCF8C.inc"
};

/* Time at which the module was built, for the memory report. */
char level01_timing_build_time[16] = {
#include "data_inc/D_L02_00232CB8.inc"
};

char timing_wad_path_format[4] = {
#include "data_inc/D_L02_00248A50.inc"
};

MobyTableEntry LEVEL01_TIMING_s_mobyTable[34] = {
#include "data_inc/LEVEL01_TIMING_s_mobyTable.inc"
};

s32 LEVEL01_TIMING_s_nMobyTableEntries[1] = {
#include "data_inc/LEVEL01_TIMING_s_nMobyTableEntries.inc"
};

char LEVEL01_TIMING_s_wadFilename[48] = {
#include "data_inc/LEVEL01_TIMING_s_wadFilename.inc"
};
