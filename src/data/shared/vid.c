s32 movies_enabled[1] = {
#include "data_inc/D_L01_0025321C.inc"
};

DataAddress current_movie[1] = {0}; /* D_L01_00253220 */

/* Called when the movie ends. */
CallbackAddress movie_done_callback[1] = {0}; /* D_L01_00253224 */

/* Given to the callback of the movie. */
u32 movie_done_argument[2] = {
#include "data_inc/D_L01_00253228.inc"
};

/* Movie asked for; its bit is set when it was seen. */
s32 movie_number[1] = {
#include "data_inc/D_L01_00253230.inc"
};

/* Set that the movie belongs to. */
s32 movie_set[1] = {
#include "data_inc/D_L01_00253234.inc"
};

u8 movie_skippable[8] = {0}; /* D_L01_00253238 */

/* File names of the movies, one row for each set. */
MovieNameRow movie_names[14] = {
#include "data_inc/D_L01_00253240.inc"
};

u8 simple_movie_skippable[4] = {0}; /* D_L01_00253588 */

/* Limits how often the text is moved to fit its box. */
u32 subtitle_fit_tries[1] = {
#include "data_inc/D_L01_002535A8.inc"
};

/* Empty part of the path of a movie. */
char movie_empty_name[8] = {0}; /* D_L01_0028FFA0 */

char movie_name_0_0[8] = {
#include "data_inc/D_L01_00293050.inc"
};

char movie_name_0_1[8] = {
#include "data_inc/D_L01_00293058.inc"
};

char movie_name_0_2[16] = {
#include "data_inc/D_L01_00293060.inc"
};

char movie_name_1_0[8] = {
#include "data_inc/D_L01_00293070.inc"
};

char movie_name_1_2[8] = {
#include "data_inc/D_L01_00293078.inc"
};

char movie_name_1_3[8] = {
#include "data_inc/D_L01_00293080.inc"
};

char movie_name_2_0[8] = {
#include "data_inc/D_L01_00293088.inc"
};

char movie_name_2_1[8] = {
#include "data_inc/D_L01_00293090.inc"
};

char movie_name_2_2[8] = {
#include "data_inc/D_L01_00293098.inc"
};

char movie_name_2_3[8] = {
#include "data_inc/D_L01_002930A0.inc"
};

char movie_name_2_4[8] = {
#include "data_inc/D_L01_002930A8.inc"
};

char movie_name_2_5[8] = {
#include "data_inc/D_L01_002930B0.inc"
};

char movie_name_3_0[8] = {
#include "data_inc/D_L01_002930B8.inc"
};

char movie_name_3_1[8] = {
#include "data_inc/D_L01_002930C0.inc"
};

char movie_name_3_2[8] = {
#include "data_inc/D_L01_002930C8.inc"
};

char movie_name_4_0[8] = {
#include "data_inc/D_L01_002930D0.inc"
};

char movie_name_4_1[8] = {
#include "data_inc/D_L01_002930D8.inc"
};

char movie_name_4_2[8] = {
#include "data_inc/D_L01_002930E0.inc"
};

char movie_name_4_3[8] = {
#include "data_inc/D_L01_002930E8.inc"
};

char movie_name_4_4[8] = {
#include "data_inc/D_L01_002930F0.inc"
};

char movie_name_5_0[8] = {
#include "data_inc/D_L01_002930F8.inc"
};

char movie_name_5_1[8] = {
#include "data_inc/D_L01_00293100.inc"
};

char movie_name_5_2[8] = {
#include "data_inc/D_L01_00293108.inc"
};

char movie_name_5_3[8] = {
#include "data_inc/D_L01_00293110.inc"
};

char movie_name_6_0[8] = {
#include "data_inc/D_L01_00293118.inc"
};

char movie_name_6_1[8] = {
#include "data_inc/D_L01_00293120.inc"
};

char movie_name_6_2[8] = {
#include "data_inc/D_L01_00293128.inc"
};

char movie_name_6_3[8] = {
#include "data_inc/D_L01_00293130.inc"
};

char movie_name_6_4[8] = {
#include "data_inc/D_L01_00293138.inc"
};

char movie_name_6_5[8] = {
#include "data_inc/D_L01_00293140.inc"
};

char movie_name_7_0[8] = {
#include "data_inc/D_L01_00293148.inc"
};

char movie_name_7_1[8] = {
#include "data_inc/D_L01_00293150.inc"
};

char movie_name_7_2[8] = {
#include "data_inc/D_L01_00293158.inc"
};

char movie_name_7_3[8] = {
#include "data_inc/D_L01_00293160.inc"
};

char movie_name_8_0[8] = {
#include "data_inc/D_L01_00293168.inc"
};

char movie_name_8_1[8] = {
#include "data_inc/D_L01_00293170.inc"
};

char movie_name_8_2[8] = {
#include "data_inc/D_L01_00293178.inc"
};

char movie_name_8_3[8] = {
#include "data_inc/D_L01_00293180.inc"
};

char movie_name_9_0[8] = {
#include "data_inc/D_L01_00293188.inc"
};

char movie_name_9_1[8] = {
#include "data_inc/D_L01_00293190.inc"
};

char movie_name_9_2[8] = {
#include "data_inc/D_L01_00293198.inc"
};

char movie_name_9_3[8] = {
#include "data_inc/D_L01_002931A0.inc"
};

char movie_name_9_4[8] = {
#include "data_inc/D_L01_002931A8.inc"
};

char movie_name_10_0[8] = {
#include "data_inc/D_L01_002931B0.inc"
};

char movie_name_10_1[8] = {
#include "data_inc/D_L01_002931B8.inc"
};

char movie_name_10_2[8] = {
#include "data_inc/D_L01_002931C0.inc"
};

char movie_name_10_3[8] = {
#include "data_inc/D_L01_002931C8.inc"
};

char movie_name_10_4[8] = {
#include "data_inc/D_L01_002931D0.inc"
};

char movie_name_10_5[8] = {
#include "data_inc/D_L01_002931D8.inc"
};

char movie_name_11_2[8] = {
#include "data_inc/D_L01_002931E0.inc"
};

char movie_name_11_3[8] = {
#include "data_inc/D_L01_002931E8.inc"
};

char movie_name_12_0[8] = {
#include "data_inc/D_L01_002931F0.inc"
};

char movie_name_12_1[8] = {
#include "data_inc/D_L01_002931F8.inc"
};

char movie_name_12_2[8] = {
#include "data_inc/D_L01_00293200.inc"
};

char movie_name_12_3[8] = {
#include "data_inc/D_L01_00293208.inc"
};

char movie_name_12_4[8] = {
#include "data_inc/D_L01_00293210.inc"
};

char movie_name_12_5[8] = {
#include "data_inc/D_L01_00293218.inc"
};

char movie_name_12_6[8] = {
#include "data_inc/D_L01_00293220.inc"
};

char movie_name_12_7[8] = {
#include "data_inc/D_L01_00293228.inc"
};

char movie_name_13_0[8] = {
#include "data_inc/D_L01_00293230.inc"
};

char movie_name_13_1[8] = {
#include "data_inc/D_L01_00293238.inc"
};

char movie_name_13_2[8] = {
#include "data_inc/D_L01_00293240.inc"
};

char movie_name_13_3[8] = {
#include "data_inc/D_L01_00293248.inc"
};

char movie_name_13_4[8] = {
#include "data_inc/D_L01_00293250.inc"
};

char movie_name_13_5[8] = {
#include "data_inc/D_L01_00293258.inc"
};

char movie_name_13_6[8] = {
#include "data_inc/D_L01_00293260.inc"
};

char movie_name_13_7[8] = {
#include "data_inc/D_L01_00293268.inc"
};

char movie_name_13_8[8] = {
#include "data_inc/D_L01_00293270.inc"
};

char movie_name_13_9[8] = {
#include "data_inc/D_L01_00293278.inc"
};

char movie_name_13_10[8] = {
#include "data_inc/D_L01_00293280.inc"
};

char movie_name_13_11[8] = {
#include "data_inc/D_L01_00293288.inc"
};

char movie_name_13_12[8] = {
#include "data_inc/D_L01_00293290.inc"
};

char movie_name_13_13[8] = {
#include "data_inc/D_L01_00293298.inc"
};

char movie_name_13_14[8] = {
#include "data_inc/D_L01_002932A0.inc"
};

char movie_frontend_folder[16] = {
#include "data_inc/D_L01_002932A8.inc"
};

char movie_level_folder_01[8] = {
#include "data_inc/D_L01_002932B8.inc"
};

char movie_level_folder_02[8] = {
#include "data_inc/D_L01_002932C0.inc"
};

char movie_level_folder_03[8] = {
#include "data_inc/D_L01_002932C8.inc"
};

char movie_level_folder_04[8] = {
#include "data_inc/D_L01_002932D0.inc"
};

char movie_level_folder_05[8] = {
#include "data_inc/D_L01_002932D8.inc"
};

char movie_level_folder_06[8] = {
#include "data_inc/D_L01_002932E0.inc"
};

char movie_level_folder_07[8] = {
#include "data_inc/D_L01_002932E8.inc"
};

char movie_level_folder_08[8] = {
#include "data_inc/D_L01_002932F0.inc"
};

char movie_level_folder_09[8] = {
#include "data_inc/D_L01_002932F8.inc"
};

char movie_level_folder_10[8] = {
#include "data_inc/D_L01_00293300.inc"
};

char movie_credits_folder[8] = {
#include "data_inc/D_L01_00293308.inc"
};

char movie_treehouse_folder[8] = {
#include "data_inc/D_L01_00293310.inc"
};

char movie_level_folder_12[8] = {
#include "data_inc/D_L01_00293318.inc"
};

char movie_path_format[24] = {
#include "data_inc/D_L01_00293320.inc"
};

char movie_wide_suffix[8] = {
#include "data_inc/D_L01_00293338.inc"
};

/* Jump table of a switch. */
u32 switch_vid_get_movie_name[] = {
#include "data_inc/D_L01_00293340.inc"
};
