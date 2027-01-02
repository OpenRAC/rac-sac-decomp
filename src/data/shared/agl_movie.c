char movie_sound_module_name[16] = {
#include "data_inc/D_L01_0028DD70.inc"
};

/* Jump table of a switch. */
u32 switch_agl_movie_ps2_bink_buffer_blit[59] = {
#include "data_inc/D_L01_0028DD80.inc"
};

u32 D_L01_0028DE6C[1] = {0}; /* D_L01_0028DE6C */

/* Path of the source file and the name of a function. */
char movie_source_path[144] = {
#include "data_inc/D_L01_0028DE70.inc"
};

char movie_open_buffer_error[56] = {
#include "data_inc/D_L01_0028DF00.inc"
};

/* Counts the users of the movie decoder; the last one shuts it down. */
u8 _8AglMovie$s_binkActive[8] = {0}; /* _8AglMovie$s_binkActive */

/* Memory of the other processor that the movie decoder uses. */
DataAddress _8AglMovie$s_iop_addr[1] = {0}; /* _8AglMovie$s_iop_addr */

VirtualEntry _vt$8AglMovie[3] = {
#include "data_inc/_vt$8AglMovie.inc"
};
