/* Sound configurations loaded so far. */
s32 sound_config_count[1] = {0}; /* D_L01_0025515C */

/* Sound banks loaded so far. */
s32 sound_bank_count[SIZE_sound_bank_count] = {0}; /* D_L01_00255160 */

/* By level number. */
u32 level_sound_bank_signatures[31] = {
#include "data_inc/D_L01_00255168.inc"
};

char sound_config_root_tag[16] = {
#include "data_inc/D_L01_00298E30.inc"
};

char sound_config_bank_file_tag[16] = {
#include "data_inc/D_L01_00298E40.inc"
};

char sound_name_attribute[8] = {
#include "data_inc/D_L01_00298E50.inc"
};

char sound_id_attribute[8] = {
#include "data_inc/D_L01_00298E58.inc"
};

char sound_file_id_attribute[8] = {
#include "data_inc/D_L01_00298E60.inc"
};

char sound_data_root_tag[16] = {
#include "data_inc/D_L01_00298E68.inc"
};

char sound_data_bank_tag[8] = {
#include "data_inc/D_L01_00298E78.inc"
};

char sound_data_sound_tag[8] = {
#include "data_inc/D_L01_00298E80.inc"
};

char sound_script_path_format[8] = {
#include "data_inc/D_L01_00298E88.inc"
};

char sound_script_folder[16] = {
#include "data_inc/D_L01_00298E90.inc"
};

char sound_config_path_format[16] = {
#include "data_inc/D_L01_00298EA0.inc"
};
