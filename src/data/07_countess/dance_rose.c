CallbackAddress dance_rose_extra_clank_callback[2] = {0}; /* D_L07_0025B140 */

/* Callback of the dancer for each type of rose. */
CallbackAddress dance_rose_post_anim_callbacks[2] = {
#include "data_inc/D_L07_0025B148.inc"
};

/* The rose of each type. */
MobyAddress dance_rose_mobys[2] = {0}; /* D_L07_0025B150 */

char dance_rose_class_name[16] = {
#include "data_inc/D_L07_00295788.inc"
};

char dance_rose_pvars_name[16] = {
#include "data_inc/D_L07_00298FE0.inc"
};

/* Place of the rose of the countess on Clank. */
VectorSlot dance_rose_clank_offset[1] = {
#include "data_inc/D_L07_00299088.inc"
};

/* Place of a rose on the countess. */
Matrix dance_rose_countess_matrix[1] = {
#include "data_inc/D_L07_00299098.inc"
};

/* Place of a rose on Clank. */
Matrix dance_rose_clank_matrix[1] = {
#include "data_inc/D_L07_002990D8.inc"
};

MobyTypeInfo DanceRose_typeInfo[1] = {
#include "data_inc/DanceRose_typeInfo.inc"
};
